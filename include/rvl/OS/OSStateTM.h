#ifndef RVL_SDK_OS_STATETM_H
#define RVL_SDK_OS_STATETM_H
#include "common.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef void (*OSStateCallback)(void);
typedef void (*OSResetCallback)(void);
typedef void (*OSPowerCallback)(void);

OSResetCallback OSSetResetCallback(OSResetCallback callback);
OSPowerCallback OSSetPowerCallback(OSPowerCallback callback);
BOOL OSGetResetButtonState(void);
BOOL OSGetResetSwitchState(void);
BOOL __OSInitSTM(void);
void __OSShutdownToSBY(void);
void __OSHotReset(void);
int __OSSetVIForceDimming(BOOL isEnabled, u32 yShift, u32 xShift);
s32 __OSSetIdleLEDMode(u32 mode);
s32 __OSUnRegisterStateEvent(void);

#ifdef __cplusplus
}
#endif
#endif
