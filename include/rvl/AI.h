#ifndef RVL_SDK_PUBLIC_AI_H
#define RVL_SDK_PUBLIC_AI_H
#ifdef __cplusplus
extern "C" {
#endif

#include "rvl/AI/ai.h"
#include "rvl/AI/ai_hardware.h"

#define AI_STREAM_START 1
#define AI_STREAM_STOP 0

#define AI_SAMPLERATE_48KHZ  0x00000001
#define AI_SAMPLERATE_32KHZ  0x00000000

typedef void (*AIDCallback)(void);

#ifdef __cplusplus
}
#endif
#endif
