#include <rvl/os.h>
#include <rvl/sc.h>
#include <rvl/ipc.h>

s32 NWC24iPrepareShutdown(void) DONT_INLINE;
s32 NWC24iRequestShutdown(u32 entity, s32* result) DONT_INLINE;
BOOL NWC24Shutdown_(BOOL final, u32 event) DONT_INLINE;
s32 NWC24SuspendScheduler(void) DONT_INLINE;
s32 NWC24iSynchronizeRtcCounter(BOOL param_0) DONT_INLINE;

#include <rvl/NWC24.h>

static OSShutdownFunctionInfo nwc24TimeCommonBuffer[2];
static u32 nwc24TimeCommonResult[8] ALIGN_DECL(32);
static OSShutdownFunctionInfo ShutdownFuncInfo;
static u32 susResult[8] ALIGN_DECL(32);
static u32 shtBuffer[8];
static u32 shtResult[8];

IOSFd nwc24ShtFd = -1;
int nwc24ShtRetryRest = 0;
   BOOL NWC24iIsRequestPending = FALSE;

BOOL NWC24Shutdown_(BOOL, u32);

static void REXInit(void);
static NWC24Err GetRTC(int* rtc);
static s32 CheckCallingStatus(const char* callerName);
IOSError CallbackAsyncIpc(IOSError, void*);

char failedRegister[] = "Failed to register network shutdown function. %d\n";
char failedSuspend[] = "Failed to suspend the WiiConnect24 scheduler. %d\n";
char failedSync[] = "Failed to synchronize time with network resource managers. %d\n";

void __OSInitNet(void) {
    NWC24Err cur_err;
    s32 res;
    OSIOSRev iosRev;

    REXInit();
    __OSGetIOSRev(&iosRev);

    if (iosRev.idLo <= 4 || iosRev.idLo == 9) {
        return;
    }

    cur_err = NWC24iPrepareShutdown();

    if (cur_err != NWC24_OK) {
        if (cur_err < NWC24_OK) {
            OSReport(failedRegister, cur_err);
        }

        res = NWC24SuspendScheduler();
        if (res < NWC24_OK) {
            OSReport(failedSuspend, res);
        }
    }

    if (!__OSInIPL) {
        cur_err = NWC24iSynchronizeRtcCounter(0);
        
        if (cur_err != NWC24_OK) {
            OSReport(failedSync, cur_err);
        }
    }
}

void REXInit(void) {}

char sNWC24iPrepareShutdown[] = "NWC24iPrepareShutdown";

NWC24Err NWC24iPrepareShutdown(void) {
    NWC24Err rt = NWC24_OK;
    nwc24TimeCommonBuffer[0].func = NWC24Shutdown_;
    nwc24TimeCommonBuffer[0].priority = 110;
    OSRegisterShutdownFunction(&nwc24TimeCommonBuffer[0]);

    if (nwc24ShtFd < 0) {
        rt = NWC24iOpenResourceManager_("NWC24iPrepareShutdown", "/dev/net/kd/request", &nwc24ShtFd, 1);
    }

    nwc24ShtRetryRest = 5;

    if (rt == NWC24_OK) {
        rt = 1;
    }

    return rt;
}

char sNWC24iSuspendScheduler[] = "NWC24SuspendScheduler";
char sNWC24iResumeScheduler[] = "NWC24ResumeScheduler";

NWC24Err NWC24iSynchronizeRtcCounter(BOOL param_0) {
    NWC24Err rt;
    int rtc;

    rt = GetRTC(&rtc);
    if (rt != NWC24_OK) {
        return rt;
    }

    return NWC24iSetRtcCounter_(rtc, param_0 ? TRUE : FALSE);
}

NWC24Err NWC24SuspendScheduler(void) {
    NWC24Err rt = NWC24_OK;
    NWC24Err closeRt = NWC24_OK;
    IOSFd fd;

    rt = CheckCallingStatus("NWC24SuspendScheduler");
    if (rt < NWC24_OK) {
        return rt;
    }

    fd = IOS_Open("/dev/net/kd/request", 0);
    if (fd < IOS_ERROR_OK) {
        if (fd == IOS_ERROR_NOEXISTS) {
            rt = -29;
        } else {
            rt = -42;
        }
    } else {
        rt = NWC24_OK;
    }
    if (rt >= NWC24_OK) {
        rt = NWC24iIoctlResourceManager_("NWC24SuspendScheduler", fd, 1, NULL, 0, nwc24TimeCommonResult, sizeof(nwc24TimeCommonResult));
        if (rt >= NWC24_OK) {
            rt = *(NWC24Err*)nwc24TimeCommonResult;
        }

        closeRt = NWC24iCloseResourceManager_("NWC24SuspendScheduler", fd);
        if (closeRt < NWC24_OK) {
            rt = closeRt;
        }
    }

        return rt;
}

static void dummyStrings() {
    OSReport("NWC24ResumeScheduler");
}

char sNWC24iRequestShutdown[] = "NWC24iRequestShutdown";

NWC24Err NWC24iRequestShutdown(u32 event, s32* result) {
    NWC24Err ret = NWC24_OK;
    NWC24Err var_r30 = NWC24_OK;

    *(u32*)&ShutdownFuncInfo = event;
    ret = NWC24iIoctlResourceManagerAsync_("NWC24iRequestShutdown", nwc24ShtFd, 0x28, (u32*)&ShutdownFuncInfo, 0x20, susResult, 0x20, result);
    return ret;
}

BOOL NWC24Shutdown_(BOOL final, u32 event) {
    static BOOL shuttingdown;
    static s32 result;

    if (final) {
        return TRUE;
    }

    if (shuttingdown) {
        if (NWC24iIsAsyncRequestPending_()) {
            return FALSE;
        }

        if (result >= 0) {
            return TRUE;
        }

        if (nwc24ShtRetryRest > 0) {
            shuttingdown = FALSE;
            nwc24ShtRetryRest--;
        } else {
            OSReport("NWC24Shutdown_: Give up!\n");
            return 1;
        }
    } else {
        if (NWC24iRequestShutdown(event, &result) >= NWC24_OK) {
            shuttingdown = TRUE;
        }
    }

    return FALSE;
}

char sNWC24iSetRtcCounter[] = "NWC24iSetRtcCounter_";

static char kNwc24TimePath[] = "/dev/net/kd/time";

static asm void dummyOrder(void) {
    nofralloc
    lis r0, nwc24TimeCommonBuffer@ha
    lis r0, nwc24TimeCommonResult@ha
    lis r0, ShutdownFuncInfo@ha
    lis r0, susResult@ha
    lis r0, shtBuffer@ha
    lis r0, shtResult@ha
}

asm NWC24Err NWC24iSetRtcCounter_(int rtc, BOOL param_1) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    bl OSGetCurrentThread
    cmpwi r3, 0
    bne L_setrtc_check_ok
    li r3, -1
    b L_setrtc_check_done
L_setrtc_check_ok:
    li r3, 0
L_setrtc_check_done:
    cmpwi r3, 0
    bge L_setrtc_open
    b L_setrtc_epilogue
L_setrtc_open:
    lis r3, kNwc24TimePath@ha
    li r4, 0
    addi r3, r3, kNwc24TimePath@l
    bl IOS_Open
    cmpwi r3, 0
    mr r30, r3
    bge L_setrtc_open_ok
    cmpwi r3, -6
    bne L_setrtc_open_other
    li r31, -29
    b L_setrtc_open_done
L_setrtc_open_other:
    li r31, -42
    b L_setrtc_open_done
L_setrtc_open_ok:
    li r31, 0
L_setrtc_open_done:
    cmpwi r31, 0
    blt L_setrtc_return
    lis r3, shtBuffer@ha
    lis r7, shtResult@ha
    addi r5, r3, shtBuffer@l
    stw r28, shtBuffer@l(r3)
    mr r3, r30
    addi r7, r7, shtResult@l
    stw r29, 4(r5)
    li r4, 0x17
    li r6, 0x20
    li r8, 0x20
    bl IOS_Ioctl
    cmpwi r3, 0
    bge L_setrtc_io_ok
    li r31, -42
    b L_setrtc_io_done
L_setrtc_io_ok:
    li r31, 0
L_setrtc_io_done:
    cmpwi r31, 0
    blt L_setrtc_after_result
    lis r3, shtResult@ha
    lwz r31, shtResult@l(r3)
L_setrtc_after_result:
    mr r3, r30
    bl IOS_Close
    cmpwi r3, 0
    bge L_setrtc_close_ok
    li r0, -42
    b L_setrtc_close_done
L_setrtc_close_ok:
    li r0, 0
L_setrtc_close_done:
    cmpwi r31, 0
    blt L_setrtc_return
    mr r31, r0
L_setrtc_return:
    mr r3, r31
L_setrtc_epilogue:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

static NWC24Err NWC24iOpenResourceManager_(const char* callerName, const char* path, IOSFd* fd, u32 flags) {
    if (fd == 0) {
        return -3;
    }

    *fd = IOS_Open(path, flags);
    if (*fd < IOS_ERROR_OK) {
        if (*fd == IOS_ERROR_NOEXISTS) {
            return -29;
        } else {
            return -42;
        }
    }

    return NWC24_OK;
}

static NWC24Err NWC24iCloseResourceManager_(const char* callerName, IOSFd fd) {
    int rt = IOS_Close(fd);
    if (rt < IOS_ERROR_OK) {
        return -42;
    }

    return NWC24_OK;
}

// NOTE: function doesn't exist in TP debug, stub for string data
static NWC24Err NWC24iCloseResourceManagerAsync_(const char* callerName, IOSFd fd) {
    OSReport("IOS_CloseAsync failure.");
    return NWC24_OK;
}

static NWC24Err NWC24iIoctlResourceManager_(const char* callerName, IOSFd fd, s32 cmd, void* input, u32 inputLen, void* output, u32 outputLen) {
    int rt = IOS_Ioctl(fd, cmd, input, inputLen, output, outputLen);
    if (rt < IOS_ERROR_OK) {
        return -42;
    }

    return NWC24_OK;
}

static NWC24Err NWC24iIoctlResourceManagerAsync_(const char* callerName, IOSFd fd, s32 cmd, void* input, u32 inputLen, void* output, u32 outputLen, void* cbArg) {
    int rt = IOS_IoctlAsync(fd, cmd, input, inputLen, output, outputLen, CallbackAsyncIpc, cbArg);
    if (rt < IOS_ERROR_OK) {
        return -42;
    }

    NWC24iIsRequestPending = TRUE;
    return NWC24_OK;
}

static BOOL NWC24iIsAsyncRequestPending_(void) {
    return NWC24iIsRequestPending;
}

IOSError CallbackAsyncIpc(IOSError param_0, void* param_1) {
    if (param_1 != 0) {
        *(IOSError*)param_1 = param_0;
    }

    NWC24iIsRequestPending = FALSE;
    return 0;
}

static s32 CheckCallingStatus(const char* callerName) {
    if (OSGetCurrentThread() == 0) {
        return -1;
    }

    return 0;
}

static NWC24Err GetRTC(int* rtc) {
    OSTime time;
    u32 bias;
    u32 status;
    do {
        status = SCCheckStatus();
        if (status == 2) {
            return -1;
        }
    } while (status != 0);

    bias = SCGetCounterBias();
    time = OSGetTime();
    *rtc = (time / OS_TIME_SPEED) - bias;
    return NWC24_OK;
}
