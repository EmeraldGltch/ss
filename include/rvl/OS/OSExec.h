#ifndef RVL_SDK_OS_EXEC_H
#define RVL_SDK_OS_EXEC_H
#include "common.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct OSExecParams {
    UNKWORD WORD_0x0;
    UNKWORD WORD_0x4;
    UNKWORD WORD_0x8;
    void *regionStart; // at 0xC
    void *regionEnd;   // at 0x10
    UNKWORD WORD_0x14;
    void* args;
} OSExecParams;

extern BOOL __OSInReboot;

void __OSGetExecParams(OSExecParams *out);
void __OSLaunchMenu(void);

void OSExecl(const char* dolfile, const char* arg0, ...);

#ifdef __cplusplus
}
#endif
#endif
