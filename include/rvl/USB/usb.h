#ifndef RVL_SDK_USB_H
#define RVL_SDK_USB_H
#include "common.h"
#include "rvl/IPC.h" // IWYU pragma: export


#ifdef __cplusplus
extern "C" {
#endif

typedef void (*USBCallback)(IOSError result, void *arg);

#define SWAP16(x) ((u16)((((u16)(x)) << 8) | (((u16)(x)) >> 8)))

typedef struct IntBlkCtrlReq {
    char *data;
    u16 wLength;
} IntBlkCtrlReq;

typedef struct iusb_ctxt {
    u32 nclean;
    void *clean[7];
    USBCallback cb;
    void *cbArg;
    void (*icb)(IOSError, void *, void *);
    void *xfer;
    u8 unk_0x30[0x10];
    union {
        char path[0x40];
        u8 reqBuf[0x40];
    } u;
} iusb_ctxt;

IOSError IUSB_OpenLib(void);
IOSError IUSB_CloseLib(void);
IOSError IUSB_OpenDeviceIds(const char *interface, u16 vid, u16 pid, IOSFd *resultOut);
IOSError IUSB_CloseDeviceAsync(IOSFd fd, USBCallback callback, void *callbackArg);
IOSError
IUSB_ReadIntrMsgAsync(IOSFd fd, u32 endpoint, u32 length, char *buffer, USBCallback callback, void *callbackArg);
IOSError IUSB_ReadBlkMsgAsync(IOSFd fd, u32 endpoint, u32 length, char *buffer, USBCallback callback, void *callbackArg);
IOSError
IUSB_WriteBlkMsgAsync(IOSFd fd, u32 endpoint, u32 length, char *buffer, USBCallback callback, void *callbackArg);
IOSError IUSB_WriteCtrlMsgAsync(
    IOSFd fd, u8 requestType, u8 request, u16 value, u16 index, u16 length, char *buffer, USBCallback callback,
    void *callbackArg
);

#ifdef __cplusplus
}
#endif
#endif
