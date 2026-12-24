#ifndef RVL_SDK_OS_EXEC_H
#define RVL_SDK_OS_EXEC_H
#include "common.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef void (*appInitCallback)(void (*report)(char *));
typedef int (*appGetNextCallback)(void **addr, u32 *length, u32 *offset);
typedef void *(*appGetEntryCallback)(void);
typedef void (*AppLoaderCallback)(appInitCallback *init, appGetNextCallback *getNext, appGetEntryCallback *getEntry);

typedef struct OSExecParams {
    union {
        UNKWORD WORD_0x0;
        BOOL valid; // at 0x0
    };
    union {
        UNKWORD WORD_0x4;
        u32 restartCode; // at 0x4
    };
    union {
        char UNK_0x8[4];
        u32 bootDol; // at 0x8
    };
    void *regionStart; // at 0xC
    void *regionEnd;   // at 0x10
    union {
        char UNK_0x14[0x1C - 0x14];
        struct {
            BOOL argsUseDefault; // at 0x14
            void *argsAddr;      // at 0x18
        };
    };
} OSExecParams;

extern BOOL __OSInReboot;
extern u32 __OSNextPartitionType;

void __OSGetExecParams(OSExecParams *out);
void __OSSetExecParams(const OSExecParams *params, OSExecParams *addr);
void __OSLaunchMenu(void);

void OSExecl(const char* dolfile, const char* arg0, ...);

#ifdef __cplusplus
}
#endif
#endif
