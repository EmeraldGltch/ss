#ifndef RVL_SDK_OS_STATE_FLAGS_H
#define RVL_SDK_OS_STATE_FLAGS_H
#include "common.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct OSStateFlags {
    union {
        u32 checksum; // at 0x0
        u32 checkSum;
    };
    union {
        u8 BYTE_0x4;
        u8 lastBootApp;
    };
    union {
        u8 BYTE_0x5;
        u8 lastShutdown;
    };
    union {
        u8 discState;
        u8 lastDiscState;
    };
    union {
        u8 BYTE_0x7;
        u8 menuMode;
    };
    u32 WORD_0x8;
    u32 WORD_0xC;
    u32 WORD_0x10;
    u32 WORD_0x14;
    u32 WORD_0x18;
    u32 WORD_0x1C;
} OSStateFlags;

BOOL __OSWriteStateFlags(OSStateFlags *state);
BOOL __OSReadStateFlags(OSStateFlags *state);

#ifdef __cplusplus
}
#endif
#endif
