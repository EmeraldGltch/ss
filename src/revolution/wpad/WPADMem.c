#include <rvl/wpad.h>

static WPADMEMControlBlock _wmb[WPAD_MAX_CONTROLLERS];

void WPADiClearMemBlock(WPADChannel chan) {
    WPADControlBlock* p_wpd = _wpdcb[chan];

    p_wpd->memBlock.busy = FALSE;
    p_wpd->memBlock.data = NULL;
    p_wpd->memBlock.len = 0;
    p_wpd->memBlock.addr = 0;
    p_wpd->memBlock.cb = NULL;
}

WPADResult WPADWriteExtReg(WPADChannel chan, const void* data, u16 length, WPADExtRegType extReg, u16 address, WPADCallback cb) {
    WPADControlBlock* p_wpd = _wpdcb[chan];
    BOOL handshakeFinished;
    WPADResult result;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    result = p_wpd->status;
    handshakeFinished = p_wpd->handshakeFinished;
    OSRestoreInterrupts(enabled);

    if (result != WPAD_ERR_NO_CONTROLLER) {
        if (!handshakeFinished) {
            result = WPAD_ERR_BUSY;
        } else {
            u32 addr = ((u32)extReg << 16) | (address & 0xffff) | (1 << 26);
            if (WPADiSendWriteData(&p_wpd->stdCmdQueue, (void*)data, length, addr, cb)) {
                result = WPAD_ERR_OK;
            } else {
                result = WPAD_ERR_BUSY;
            }
        }
    }

    if (result != WPAD_ERR_OK && cb != NULL) {
        cb(chan, result);
    }

    return result;
}
