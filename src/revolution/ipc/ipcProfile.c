#include <cstring>

#include <rvl/ipc.h>

#define IPC_REQ_MAX 0x60
#define IPC_PATH_MAX 0x30

static IPCRequest IpcReqArray[IPC_REQ_MAX] = {0};
static IPCRequest* IpcReqPtrArray[IPC_REQ_MAX] = {0};
static OSTime IpcStartTimeArray[IPC_REQ_MAX];
static char IpcHandlePathBuf[0x80][0x30];
static char IpcOpenPathBuf[IPC_REQ_MAX][0x30];

static u32 IpcNumPendingReqs = 0;
static u32 IpcNumUnIssuedReqs = 0;

static void AddReqInfo(IPCRequest* req);
static void DelReqInfo(IPCRequest* req);

void IPCiProfInit(void) {
    u32 i;

    IpcNumPendingReqs = 0;
    IpcNumUnIssuedReqs = 0;

    for (i = 0; i < IPC_REQ_MAX; ++i) {
        IpcReqPtrArray[i] = 0;
        IpcStartTimeArray[i] = 0;
    }

    memset(IpcHandlePathBuf, 0, sizeof(IpcHandlePathBuf));
    memset(IpcOpenPathBuf, 0, sizeof(IpcOpenPathBuf));
    memset(IpcReqArray, 0, sizeof(IpcReqArray));
}

void IPCiProfQueueReq(IPCRequest* req, s32 handle) {
    ++IpcNumPendingReqs;
    ++IpcNumUnIssuedReqs;
    AddReqInfo(req);
}

void IPCiProfAck(void) {
    --IpcNumUnIssuedReqs;
}

void IPCiProfReply(IPCRequest* req, s32 handle) {
    --IpcNumPendingReqs;
    DelReqInfo(req);
}

static void AddReqInfo(IPCRequest* req) {
    u32 i;

    for (i = 0; i < IPC_REQ_MAX; i++) {
        if (!IpcReqPtrArray[i]) {
            BOOL irqEnabled = OSDisableInterrupts();

            IpcReqPtrArray[i] = req;
            IpcReqArray[i] = *req;
            IpcStartTimeArray[i] = OSGetTime();
            if (IpcReqArray[i].type == IPC_REQ_OPEN) {
                const char* path_p_virt = (const char*)OSPhysicalToCached((u32)IpcReqArray[i].open.path);
                strncpy(IpcOpenPathBuf[i], path_p_virt,
                        IPC_PATH_MAX - 1);
                IpcOpenPathBuf[i][IPC_PATH_MAX - 1] = '\0';
                IpcReqArray[i].open.path = IpcOpenPathBuf[i];
            }

            OSRestoreInterrupts(irqEnabled);
            break;
        }
    }
}

static void DelReqInfo(IPCRequest* req) {
    u32 i;

    for (i = 0; i < IPC_REQ_MAX; i++) {
        if (req == IpcReqPtrArray[i] && req->fd == (s32)IpcReqArray[i].type) {
            BOOL irqEnabled = OSDisableInterrupts();

            if (IpcReqArray[i].type == IPC_REQ_OPEN) {
                if (req->ret >= 0) {
                    strncpy(IpcHandlePathBuf[req->ret],
                            (const char*)IpcReqArray[i].open.path, IPC_PATH_MAX - 1);
                    IpcHandlePathBuf[req->ret][IPC_PATH_MAX - 1] = '\0';
                    memset(&IpcOpenPathBuf[i], 0, IPC_PATH_MAX);
                }
            }

            if (IpcReqArray[i].type == IPC_REQ_CLOSE) {
                memset(&IpcHandlePathBuf[IpcReqArray[i].fd], 0, IPC_PATH_MAX);
            }

            IpcReqPtrArray[i] = NULL;
            memset(&IpcReqArray[i], 0, sizeof(IPCRequest));
            IpcStartTimeArray[i] = 0;

            OSRestoreInterrupts(irqEnabled);
            break;
        }
    }
}
