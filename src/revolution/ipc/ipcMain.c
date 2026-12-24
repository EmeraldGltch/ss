#include <rvl/ipc.h>
#include <rvl/os/OSIpc.h>
#include <rvl/os.h>

static void* IPCBufferHi;
static void* IPCBufferLo;

static void* IPCCurrentBufferHi;
static void* IPCCurrentBufferLo;

static u8 Initialized;

void IPCInit(void) {
    if (Initialized) {
        return;
    }

    IPCBufferHi = __OSGetIPCBufferHi();
    IPCBufferLo = __OSGetIPCBufferLo();
    IPCCurrentBufferHi = IPCBufferHi;
    IPCCurrentBufferLo = IPCBufferLo;

    Initialized = TRUE;
}

void IPCReInit(void) {
    Initialized = FALSE;
    IPCInit();
}

u32 IPCReadReg(u32 regIdx) {
    u32 reg = IPC_HW_REGS[regIdx];
    return reg;
}

void IPCWriteReg(u32 regIdx, u32 data) {
    IPC_HW_REGS[regIdx] = data;
}

void* IPCGetBufferHi(void) {
    return IPCCurrentBufferHi;
}

void* IPCGetBufferLo(void) {
    return IPCCurrentBufferLo;
}

void IPCSetBufferLo(void* newLo) {
    ASSERTLINE(296, IPCBufferLo <= newLo);
    IPCCurrentBufferLo = newLo;
}
