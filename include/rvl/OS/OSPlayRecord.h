#ifndef RVL_SDK_OS_PLAY_RECORD_H
#define RVL_SDK_OS_PLAY_RECORD_H
#include "common.h"
#include "rvl/OS/OSTime.h"
#ifdef __cplusplus
extern "C" {
#endif

struct ESTicketView;

typedef struct OSPlayRecord {
    u32 checkSum;       // at 0x0
    u8 titleName[0x5C]; // at 0x4
    OSTime playTime;    // at 0x60
    u8 padding[0x18];   // at 0x68
} OSPlayRecord;

typedef void (*OSPlayTimeCallbackFunc)(void);

typedef enum {
    OSPLAYTIME_PERMANENT,
    OSPLAYTIME_LIMITED,
} __OSPlayTimeType;

BOOL OSPlayTimeIsLimited(void);
s32 __OSGetPlayTime(struct ESTicketView *ticket, __OSPlayTimeType *type, u32 *playTime);
s32 __OSGetPlayTimeCurrent(__OSPlayTimeType *type, u32 *playTime);
void __OSInitPlayTime(void);
BOOL __OSWriteExpiredFlag(void);
BOOL __OSWriteExpiredFlagIfSet(void);
void __OSPlayTimeFadeLastAIDCallback(void);
void __OSStartPlayRecord(void);
void __OSStopPlayRecord(void);

#ifdef __cplusplus
}
#endif
#endif
