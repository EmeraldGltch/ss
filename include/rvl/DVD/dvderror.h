#ifndef RVL_SDK_DVD_ERROR_H
#define RVL_SDK_DVD_ERROR_H
#include "common.h"
#include "rvl/DVD/dvd.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef void (*DVDErrorCallback)(s32 result, s32 arg1);

#define DVD_ERROR_CMD_MAX 5

typedef struct DVDErrorInfo {
    union {
        char game[4];     // at 0x0
        char gameName[4];
    };
    union {
        u8 disk;      // at 0x4
        u8 diskNumber;
    };
    union {
        u8 version;   // at 0x5
        u8 gameVersion;
    };
    u8 padding[2];
    u32 error; // at 0x8
    union {
        s32 sec;      // at 0xC
        u32 dateTime;
    };
    union {
        u32 disr;   // at 0x10
        u32 status;
    };
    union {
        u32 dicr;      // at 0x14
        u32 unk_0x14;
    };
    union {
        u32 next;      // at 0x18
        u32 nextOffset;
    };

    union {
        struct {
            u32 command; // at 0x1C
            u32 offset;  // at 0x20
            u32 length;  // at 0x24
            u32 intType; // at 0x28
            u32 tick;    // at 0x2C
        } lastCommand[DVD_ERROR_CMD_MAX];
        struct {
            u32 command; // at 0x1C
            u32 param1;  // at 0x20
            u32 param2;  // at 0x24
            u32 intType; // at 0x28
            u32 tick;    // at 0x2C
        } info[DVD_ERROR_CMD_MAX];
    };
} DVDErrorInfo;

extern DVDErrorInfo __ErrorInfo;
extern DVDErrorInfo __FirstErrorInfo;

void __DVDStoreErrorCode(u32 error, DVDCommandCallback callback);

#ifdef __cplusplus
}
#endif
#endif
