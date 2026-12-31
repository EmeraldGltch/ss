#include <rvl/os.h>
#include <rvl/ipc.h>

#include <cstring>

#define RESPONSE_REQ_BUF_LEN 0x30
#define IPC_BUF_CNT 0x40

/* macro for matching __ipcQueueRequest */
#define diff(a, b)                                                           \
    ((a) < (b)) ? ((u32)0xffffffff - (b) + (a) + 1) : ((a) - (b))

static s32 __mailboxAck = 1;
static u32 __relnchFl = 0;

#define OSVirtualToPhysical(addr)    OSCachedToPhysical(addr)
#define OSPhysicalToVirtual(addr)    OSPhysicalToCached(addr)

static IPCRequestEx* __relnchRpc = 0;
static IPCRequestEx* __relnchRpcSave = 0;

#define ROUNDUP(sz)     (((u32)(sz) + (IPC_BUF_CNT / 2 - 1)) & ~(u32)(IPC_BUF_CNT / 2 - 1))

static u8 __rpcBuf[ROUNDUP(sizeof(IPCRequestEx))] ALIGN_DECL(32);

static struct {
    u32 rcount;
    u32 wcount;
    u32 rptr;
    u32 wptr;
    IPCRequest* buf[RESPONSE_REQ_BUF_LEN];
} __responses;

static OSAlarm __timeout_alarm;

static IOSHeapId hid = -1;

/* the MSL_C version of strnlen doesn't match when inlined, cool */
u32 strnlen(const u8 *str, u32 n) {
    const u8 *s = str;
    while (*s && n-- > 0)
        ++s;
    return (s - str);
}

static IPCRequestEx* ipcAllocReq(void) {
    IPCRequestEx* req = NULL;
    req = iosAllocAligned(hid, 0x40, 0x20);
    return req;
}

static IOSError ipcFree(IPCRequestEx *rpc) {
    IOSError ret = 0;
    iosFree(hid, rpc);
    return ret;
}

static IOSError __ipcQueueRequest(IPCRequest *req) {
    IOSError ret = 0;

    if (diff(__responses.wcount, __responses.rcount) >= sizeof(__responses.buf) / sizeof(__responses.buf[0])) {
        ret = -8;
    } else {
        __responses.buf[__responses.wptr] = req;
        __responses.wptr = (__responses.wptr + 1) % (sizeof(__responses.buf) / sizeof(__responses.buf[0]));
        __responses.wcount++;
        IPCiProfQueueReq(req, req->fd);
    }

    return ret;
}

static void __ipcSendRequest(void) {
    IPCRequestEx *rpc;

    if (diff(__responses.wcount, __responses.rcount) <= 0) {
        return;
    }

    rpc = (IPCRequestEx*)__responses.buf[__responses.rptr];

    if (rpc == 0) {
        return;
    }

    if (rpc->reboot) {
        __mailboxAck--;
    }

    IPCWriteReg(0, (u32)OSVirtualToPhysical(rpc));
    __responses.rptr = (__responses.rptr + 1) % (sizeof(__responses.buf) / sizeof(__responses.buf[0]));
    __responses.rcount++;
    __mailboxAck--;

    IPCWriteReg(1, (IPCReadReg(1) & (1 << 5 | 1 << 4)) | 1 << 0);
}

#pragma push
#pragma opt_optimizecontrolflow off
#pragma opt_strength_reduction off

void IpcReplyHandler(s16 interrupt, OSContext* context) {
    OSContext exceptionContext;
    IPCRequest* req;
    IPCRequestEx* rep;
    u32 addr;

    addr = IPCReadReg(2);

    if (!addr) {
        goto err;
    }

    rep = (IPCRequestEx*)OSPhysicalToVirtual(addr);
    IPCWriteReg(1, (IPCReadReg(1) & (1 << 5 | 1 << 4) | 1 << 2));
    ACRWriteReg(0x30, 0x40000000);
    req = &rep->base;

    DCInvalidateRange(req, sizeof(*req));

    switch (req->fd) {
    case 3:
        req->rw.data = (req->rw.data) ? OSPhysicalToVirtual((u32)req->rw.data) : 0;

        if (req->ret > 0) {
            DCInvalidateRange(req->rw.data, (u32)req->ret);
        }

        break;
    case 6:
        req->ioctl.out = (req->ioctl.out) ? OSPhysicalToVirtual((u32)req->ioctl.out) : 0;
        DCInvalidateRange(req->ioctl.in, (u32)req->ioctl.inSize);
        DCInvalidateRange(req->ioctl.out, (u32)req->ioctl.outSize);
        break;
    case 7:
    {
        int i;
        IPCIoctlvArgs* v = &req->ioctlv;
        req->ioctlv.vectors =
            (req->ioctlv.vectors) ? (IPCIOVector*)OSPhysicalToVirtual((u32)req->ioctlv.vectors) : 0;
        DCInvalidateRange(
            &v->vectors[0], (req->ioctlv.inCount + req->ioctlv.outCount) * sizeof(IPCIOVector)
        );

        for (i = 0; i < (req->ioctlv.inCount + req->ioctlv.outCount); ++i) {
            req->ioctlv.vectors[i].base =
                (v->vectors[i].base) ? (u8*)OSPhysicalToVirtual((u32)v->vectors[i].base) : 0;
            DCInvalidateRange(v->vectors[i].base, req->ioctlv.vectors[i].length);
        }

        if (__relnchFl && __relnchRpcSave == rep) {
            __relnchFl = 0;

            if (__mailboxAck < 1) {
                __mailboxAck++;
            }
        }

        break;
    }
    default:
        break;
    }

    if (rep->callback) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        rep->callback(req->ret, (void*)rep->callbackArg);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
        ipcFree(rep);
    } else {
        OSWakeupThread(&rep->queue);
    }

    IPCWriteReg(1, (IPCReadReg(1) & (1 << 5 | 1 << 4)) | 1 << 3);
    IPCiProfReply(req, req->fd);

err:
    return;
}

#pragma pop

static void IpcAckHandler(s16 interrupt, OSContext* context) {
    IPCWriteReg(1, (IPCReadReg(1) & (1 << 5 | 1 << 4)) | 1 << 1);
    ACRWriteReg(0x30, 0x40000000);

    if (__mailboxAck < 1) {
        __mailboxAck++;
        IPCiProfAck();
    }

    if (__mailboxAck > 0) {
        if (__relnchFl) {
            IPCRequest* req = &__relnchRpc->base;
            req->ret = 0;
            __relnchFl = 0;

            OSWakeupThread(&__relnchRpc->queue);
            IPCWriteReg(1, (IPCReadReg(1) & (1 << 5 | 1 << 4)) | 1 << 3);
        }

        __ipcSendRequest();
    }
}


void IPCInterruptHandler(s16 interrupt, OSContext* context) {
    if ((IPCReadReg(1) & (1 << 4 | 1 << 2)) == (1 << 4 | 1 << 2)) {
        IpcReplyHandler(interrupt, context);
    }

    if ((IPCReadReg(1) & (1 << 5 | 1 << 1)) == (1 << 5 | 1 << 1)) {
        IpcAckHandler(interrupt, context);
    }
}

IOSError IPCCltInit(void) {
    static u32 initialized = 0;
    u32 i;
    IOSError ret = 0;
    void* bufferLo;

    if (initialized) {
        goto out;
    }

    initialized = 1;

    IPCInit();

    i = ROUNDUP(IPC_BUF_CNT * (ROUNDUP(sizeof(IPCRequestEx)) + 64));
    bufferLo = IPCGetBufferLo();

    if ((void*)((u8*)bufferLo + i) > IPCGetBufferHi()) {
        ret = -22;
        goto out;
    }

    hid = iosCreateHeap(bufferLo, i);
    IPCSetBufferLo((void*)((u8*)bufferLo + i));

    __OSSetInterruptHandler(27, IPCInterruptHandler);
    __OSUnmaskInterrupts(16);

    IPCWriteReg(1, (1 << 5 | 1<< 4 | 1 << 3));
    IPCiProfInit();
    OSCreateAlarm(&__timeout_alarm);

out:
    return ret;
}

IOSError IPCCltReInit(void) {
    u32 i;
    IOSError ret = 0;
    void* bufferLo;

    i = ROUNDUP(IPC_BUF_CNT * ROUNDUP(sizeof(IPCRequestEx)));
    bufferLo = IPCGetBufferLo();

    if ((void*)((u8*)bufferLo + i) > IPCGetBufferHi()) {
        ret = -22;
        goto out;
    }

    hid = iosCreateHeap(bufferLo, i);
    IPCSetBufferLo((void*)((u8*)bufferLo + i));

out:
    return ret;
}

static IOSError __ios_Ipc1(IOSFd fd, u32 cmd, IPCAsyncCallback cb, void* cbArg, IPCRequestEx** rpc) {
    IOSError ret = 0;
    IPCRequest *req;

    if (rpc == 0) {
        ret = -4;
        goto error;
    }
    
    *rpc = (IPCRequestEx*)ipcAllocReq();
    
    if (*rpc == 0) {
        ret = -22;
        goto error;
    }

    req = &(*rpc)->base;
    (*rpc)->callback = cb;
    (*rpc)->callbackArg = cbArg;
    (*rpc)->reboot = FALSE;
    req->type = (IPCRequestType)cmd;
    req->fd = fd;

error:
    return ret;
}

static IOSError __ios_Ipc2(IPCRequestEx* rpc, IPCAsyncCallback cb) {
    IOSError ret = 0;
    u32 inten;
    IPCRequest* req;

    if (rpc == 0) {
        ret = -4;
    } else {
        req = &rpc->base;

        if (!cb) {
            OSInitThreadQueue(&rpc->queue);
        }

        DCFlushRange(req, sizeof(*req));
        inten = OSDisableInterrupts();
        ret = __ipcQueueRequest(req);

        if (ret != 0) {
            OSRestoreInterrupts(inten);

            if (cb) {
                ipcFree(rpc);
            }
        } else {
            if (__mailboxAck > 0) {
                __ipcSendRequest();
            }

            if (!cb) {
                OSSleepThread(&rpc->queue);
            }

            OSRestoreInterrupts(inten);

            if (!cb) {
                ret = req->ret;
            }
        }
    }

    if (rpc && !cb) {
        ipcFree(rpc);
    }

    return ret;
}

static IOSError __ios_Open(IPCRequestEx* rpc, const char* path, u32 flags) {
    IOSError ret = 0;
    IPCRequest* req;

    if (!rpc) {
        ret = -4;
        goto error;
    }

    req = &rpc->base;
    DCFlushRange((void*)path, strnlen((const u8*)path, 64) + 1);
    req->open.path = (const char*)OSVirtualToPhysical((void*)path);
    req->open.mode = (IPCOpenMode)flags;

error:
    return ret;
}

IOSError IOS_OpenAsync(const char* pPath, u32 flags, IPCAsyncCallback cb, void* callback_arg) {
    IPCRequestEx* rpc;
    IOSError ret = 0;

    ret = __ios_Ipc1(0, 1, cb, callback_arg, &rpc);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Open(rpc, pPath, flags);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Ipc2(rpc, cb);
error:
    return ret;
}

IOSError IOS_Open(const char* path, u32 flags) {
    IPCRequestEx* rpc;
    IOSError ret = 0;

    ret = __ios_Ipc1(0, 1, 0, 0, &rpc);
    
    if (ret != 0) {
        goto error;
    }

    ret = __ios_Open(rpc, path, flags);
    
    if (ret != 0) {
        goto error;
    }
    
    ret = __ios_Ipc2(rpc, 0);

error:
    return ret;
}

IOSError IOS_CloseAsync(IOSFd fd, IPCAsyncCallback cb, void* cbArg) {
    IPCRequestEx* rpc;
    IOSError ret = 0;

    ret = __ios_Ipc1(fd, 2, cb, cbArg, &rpc);

    if (ret == 0) {
        ret = __ios_Ipc2(rpc, cb);
    }

    return ret;
}

IOSError IOS_Close(IOSFd fd) {
    IPCRequestEx* rpc;
    IOSError ret = 0;

    ret = __ios_Ipc1(fd, 2, 0, 0, &rpc);

    if (ret == 0) {
        ret = __ios_Ipc2(rpc, 0);
    }

    return ret;
}

static IOSError __ios_Read(IPCRequestEx* rpc, void* buf, u32 len) {
    IOSError ret = 0;
    IPCRequest* req;

    if (!rpc) {
        ret = -4;
        goto error;
    }

    req = &rpc->base;

    DCInvalidateRange(buf, len);
    req->rw.data = (buf) ? OSVirtualToPhysical(buf) : 0;
    req->rw.length = len;

error:
    return ret;
}

IOSError IOS_ReadAsync(IOSFd fd, void* buf, u32 len, IPCAsyncCallback cb, void* cbArg) {
    IPCRequestEx* rpc;
    IOSError ret = 0;

    ret = __ios_Ipc1(fd, 3, cb, cbArg, &rpc);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Read(rpc, buf, len);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Ipc2(rpc, cb);

error:
    return ret;
}

IOSError IOS_Read(IOSFd fd, void* buf, u32 len) {
    IPCRequestEx* rpc;
    IOSError ret = 0;

    ret = __ios_Ipc1(fd, 3, 0, 0, &rpc);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Read(rpc, buf, len);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Ipc2(rpc, 0);

error:
    return ret;
}

static IOSError __ios_Write(IPCRequestEx* rpc, void* buf, u32 len) {
    IOSError ret = 0;
    IPCRequest* req;

    if (!rpc) {
        ret = -4;
        goto error;
    }

    req = &rpc->base;
    req->rw.data = (buf) ? OSVirtualToPhysical(buf) : 0;
    req->rw.length = len;
    DCFlushRange(buf, len);

error:
    return ret;
}

IOSError IOS_WriteAsync(IOSFd fd, void* buf, u32 len, IPCAsyncCallback cb, void* cbArg) {
    IPCRequestEx* rpc;
    IOSError ret = 0;

    ret = __ios_Ipc1(fd, 4, cb, cbArg, &rpc);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Write(rpc, buf, len);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Ipc2(rpc, cb);

error:
    return ret;
}

IOSError IOS_Write(IOSFd fd, void* buf, u32 len) {
    IPCRequestEx* rpc;
    IOSError ret = 0;

    ret = __ios_Ipc1(fd, 4, 0, 0, &rpc);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Write(rpc, buf, len);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Ipc2(rpc, 0);

error:
    return ret;
}

static IOSError __ios_Seek(IPCRequestEx* rpc, s32 offset, u32 whence) {
    IOSError ret = 0;
    IPCRequest* req;

    if (!rpc) {
        ret = -4;
        goto error;
    }

    req = &rpc->base;
    req->seek.offset = offset;
    req->seek.mode = (IPCSeekMode)whence;

error:
    return ret;
}

IOSError IOS_SeekAsync(IOSFd fd, s32 offset, u32 whence, IPCAsyncCallback cb, void* cbArg) {
    IPCRequestEx* rpc;
    IOSError ret = 0;

    ret = __ios_Ipc1(fd, 5, cb, cbArg, &rpc);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Seek(rpc, offset, whence);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Ipc2(rpc, cb);

error:
    return ret;
}

IOSError IOS_Seek(IOSFd fd, s32 offset, u32 whence) {
    IPCRequestEx* rpc;
    IOSError ret = 0;

    ret = __ios_Ipc1(fd, 5, 0, 0, &rpc);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Seek(rpc, offset, whence);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Ipc2(rpc, 0);

error:
    return ret;
}

static IOSError __ios_Ioctl(IPCRequestEx* rpc, s32 cmd, void* input, u32 inputLen, void* output, u32 outputLen) {
    IOSError ret = 0;
    IPCRequest* req;

    if (!rpc) {
        ret = -4;
        goto error;
    }

    req = &rpc->base;

    req->ioctl.type = cmd;
    req->ioctl.out = (output) ? OSVirtualToPhysical(output) : 0;
    req->ioctl.outSize = (s32)outputLen;
    req->ioctl.in = (input) ? OSVirtualToPhysical(input) : 0;
    req->ioctl.inSize = (s32)inputLen;
    
    DCFlushRange(input, inputLen);
    DCFlushRange(output, outputLen);

error:
    return ret;
}

IOSError IOS_IoctlAsync(
    IOSFd fd, s32 cmd, void* input, u32 inputLen, void* output, u32 outputLen, IPCAsyncCallback cb, void* cbArg
) {
    IPCRequestEx* rpc;
    IOSError ret = 0;

    ret = __ios_Ipc1(fd, 6, cb, cbArg, &rpc);

    if (ret != 0) {
        goto err;
    }

    ret = __ios_Ioctl(rpc, cmd, input, inputLen, output, outputLen);

    if (ret != 0) {
        goto err;
    }

    ret = __ios_Ipc2(rpc, cb);

err:
    return ret;
}

IOSError IOS_Ioctl(IOSFd fd, s32 cmd, void* input, u32 inputLen, void* output, u32 outputLen) {
    IPCRequestEx* rpc;
    IOSError ret = 0;

    ret = __ios_Ipc1(fd, 6, 0, 0, &rpc);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Ioctl(rpc, cmd, input, inputLen, output, outputLen);

    if (ret != 0) {
        goto error;
    }

    ret = __ios_Ipc2(rpc, 0);

error:
    return ret;
}

static IOSError __ios_Ioctlv(IPCRequestEx* rpc, s32 cmd, u32 readCount, u32 writeCount, IPCIOVector* vect) {
    IOSError ret = 0;
    IPCRequest* req;
    IPCIoctlvArgs* v;
    u32 i, j;

    if (!rpc) {
        ret = -4;
        goto err;
    }

    req = &rpc->base;
    req->ioctlv.type = cmd;
    req->ioctlv.inCount = readCount;
    req->ioctlv.outCount = writeCount;
    req->ioctlv.vectors = vect;

    v = &req->ioctlv;

    for (i = 0, j = v->inCount; i < req->ioctlv.outCount; ++i) {
        DCFlushRange(v->vectors[j + i].base, v->vectors[j + i].length);
        v->vectors[j + i].base = (v->vectors[j + i].base) ? (u8*)OSVirtualToPhysical(v->vectors[j + i].base) : 0;
    }

    for (i = 0; i < req->ioctlv.inCount; ++i) {
        DCFlushRange(v->vectors[i].base, v->vectors[i].length);
        v->vectors[i].base = (v->vectors[i].base) ? (u8*)OSVirtualToPhysical(v->vectors[i].base) : 0;
    }

    DCFlushRange(&v->vectors[0], (v->inCount + v->outCount) * sizeof(IPCIOVector));
    req->ioctlv.vectors = (vect) ? (IPCIOVector*)OSVirtualToPhysical(vect) : 0;

err:
    return ret;
}

IOSError IOS_IoctlvAsync(
    IOSFd fd, s32 cmd, u32 readCount, u32 writeCount, IPCIOVector* vect, IPCAsyncCallback cb, void* cbArg
) {
    IPCRequestEx* rpc;
    IOSError ret = 0;

    ret = __ios_Ipc1(fd, 7, cb, cbArg, &rpc);

    if (ret != 0) {
        goto err;
    }

    ret = __ios_Ioctlv(rpc, cmd, readCount, writeCount, vect);

    if (ret != 0) {
        goto err;
    }

    ret = __ios_Ipc2(rpc, cb);

err:
    return ret;
}

IOSError IOS_Ioctlv(IOSFd fd, s32 cmd, u32 readCount, u32 writeCount, IPCIOVector* vect) {
    IPCRequestEx* rpc;
    IOSError ret = 0;

    ret = __ios_Ipc1(fd, 7, 0, 0, &rpc);

    if (ret != 0) {
        goto err;
    }

    ret = __ios_Ioctlv(rpc, cmd, readCount, writeCount, vect);

    if (ret != 0) {
        goto err;
    }

    ret = __ios_Ipc2(rpc, 0);

err:
    return ret;
}

IOSError IOS_IoctlvReboot(IOSFd fd, s32 cmd, u32 readCount, u32 writeCount, IPCIOVector* vect) {
    IPCRequestEx* rpc;
    IOSError ret = 0;
    u32 inten;
    IPCRequest* req;

    inten = OSDisableInterrupts();

    if (__relnchFl) {
        OSRestoreInterrupts(inten);
        ret = -10;
        goto finish;
    }

    __relnchFl = 1;
    OSRestoreInterrupts(inten);

    ret = __ios_Ipc1(fd, 7, 0, 0, &rpc);

    if (ret != 0) {
        goto err;
    }

    __relnchRpcSave = rpc;
    rpc->reboot = TRUE;

    ret = __ios_Ioctlv(rpc, cmd, readCount, writeCount, vect);

    if (ret != 0) {
        goto err;
    }

    memcpy(&__rpcBuf, rpc, sizeof(IPCRequestEx));
    __relnchRpc = (IPCRequestEx*)&__rpcBuf;
    req = &rpc->base;

    OSInitThreadQueue(&__relnchRpc->queue);
    DCFlushRange(req, sizeof(*req));

    inten = OSDisableInterrupts();
    ret = __ipcQueueRequest(req);

    if (ret != 0) {
        OSRestoreInterrupts(inten);
        goto err;
    }

    if (__mailboxAck > 0) {
        __ipcSendRequest();
    }

    OSSleepThread(&__relnchRpc->queue);
    OSRestoreInterrupts(inten);
    ret = (&__relnchRpc->base)->ret;

err:
    __relnchFl = 0;
    __relnchRpcSave = NULL;

    if (rpc && (ret != 0)) {
        ipcFree(rpc);
    }

finish:
    return ret;
}
