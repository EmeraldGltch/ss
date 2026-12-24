#ifndef RVL_SDK_DSP_H
#define RVL_SDK_DSP_H
#include "common.h"
#ifdef __cplusplus
extern "C" {
#endif

// Forward declarations
typedef struct DSPTask;

// General-purpose typedef
typedef u32 DSPMail;

u32 DSPCheckMailToDSP(void);
u32 DSPCheckMailFromDSP(void);
DSPMail DSPReadMailFromDSP(void);
void DSPSendMailToDSP(DSPMail mail);
u32 DSPReadCPUToDSPMbox(void);
void DSPAssertInt(void);
void DSPInit(void);
BOOL DSPCheckInit(void);
void DSPReset(void);
void DSPHalt(void);
void DSPUnhalt(void);
u32 DSPGetDMAStatus(void);
struct DSPTask *DSPAddTask(struct DSPTask *task);
struct DSPTask *DSPCancelTask(struct DSPTask *task);
struct DSPTask *DSPAssertTask(struct DSPTask *task);

#ifdef __cplusplus
}
#endif
#endif
