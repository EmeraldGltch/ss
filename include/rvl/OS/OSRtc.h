#ifndef RVL_SDK_OS_RTC_H
#define RVL_SDK_OS_RTC_H
#include "common.h"
#ifdef __cplusplus
extern "C" {
#endif

/**
 * Documentation from:
 * https://www.gc-forever.com/yagcd/chap10.html#sec10.5
 */

#define SRAM_SIZE 0x40

#define OS_SOUND_MODE_MONO 0
#define OS_SOUND_MODE_STEREO 1
#define OS_VIDEO_MODE_NTSC 0
#define OS_VIDEO_MODE_PAL 1
#define OS_VIDEO_MODE_MPAL 2
#define OS_PROGRESSIVE_MODE_OFF 0
#define OS_PROGRESSIVE_MODE_ON 1
#define OS_EURGB60_OFF 0
#define OS_EURGB60_ON 1

typedef struct OSSram {
    union {
        u16 checksum;    // at 0x0
        u16 checkSum;
    };
    union {
        u16 invchecksum; // at 0x2
        u16 checkSumInv;
    };
    u32 ead0;        // at 0x4
    u32 ead1;        // at 0x8
    u32 counterBias; // at 0xC
    u8 dispOfsH;     // at 0x10
    u8 ntd;          // at 0x11
    union {
        u8 lang;         // at 0x12
        u8 language;
    };
    u8 flags;        // at 0x13
} OSSram;

typedef struct OSSramEx {
    char UNK_0x0[0x1C];
    union {
        u16 wirelessPadId[4]; // at 0x1C
        u16 wirelessPadID[4];
    };
    char UNK_0x38[0x3C - 0x38];
    u16 gbs; // at 0x3C
    char UNK_0x3E[0x40 - 0x3E];
} OSSramEx;

typedef struct SramControl {
    u8 sram[SRAM_SIZE]; // at 0x0
    u32 offset;         // at 0x40
    BOOL enabled;       // at 0x44
    BOOL locked;        // at 0x48
    BOOL sync;          // at 0x4C
    void (*callback)(); // at 0x50
} SramControl;

void __OSInitSram(void);
OSSram *__OSLockSram(void);
OSSramEx *__OSLockSramEx(void);
int __OSUnlockSram(int commit);
int __OSUnlockSramEx(int commit);
int __OSSyncSram(void);
int __OSCheckSram(void);
int __OSReadROM(void *buffer, s32 length, s32 offset);
int __OSReadROMAsync(void *buffer, s32 length, s32 offset, void (*callback)());
int __OSGetRTC(u32 *rtc);
int __OSSetRTC(u32 rtc);
u32 OSGetSoundMode(void);
void OSSetSoundMode(u32 mode);
u32 OSGetProgressiveMode(void);
void OSSetProgressiveMode(u32 on);
u32 OSGetVideoMode(void);
void OSSetVideoMode(u32 mode);
u8 OSGetLanguage(void);
void OSSetLanguage(u8 language);
u8 __OSGetBootMode(void);
void __OSSetBootMode(u8 ntd);
u32 OSGetEuRgb60Mode(void);
void OSSetEuRgb60Mode(u32 on);
u16 OSGetWirelessID(s32 pad);
void OSSetWirelessID(s32 pad, u16 id);
u16 OSGetGbsMode(void);
void OSSetGbsMode(u16 gbs);
BOOL __OSGetRTCFlags(u32 *out);
BOOL __OSClearRTCFlags(void);

#ifdef __cplusplus
}
#endif
#endif
