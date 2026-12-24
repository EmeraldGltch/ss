#ifndef RVL_SDK_OS_MUTEX_H
#define RVL_SDK_OS_MUTEX_H
#include "common.h"
#include "rvl/OS/OSThread.h"


#ifdef __cplusplus
extern "C" {
#endif

typedef struct OSMutex {
    OSThreadQueue queue;  // at 0x0
    OSThread *thread;     // at 0x8
    union {
        s32 lock;         // at 0xC
        s32 count;
    };
    union {
        struct {
            struct OSMutex *next; // at 0x10
            struct OSMutex *prev; // at 0x14
        };
        struct {
            struct OSMutex *next;
            struct OSMutex *prev;
        } link;
    };
} OSMutex;

typedef struct OSCond {
    OSThreadQueue queue;
} OSCond;

void OSInitCond(OSCond *cond);
void OSWaitCond(OSCond *cond, OSMutex *mutex);
void OSSignalCond(OSCond *cond);
int __OSCheckMutex(OSMutex *mutex);
int __OSCheckDeadLock(OSThread *thread);
int __OSCheckMutexes(OSThread *thread);

void OSInitMutex(OSMutex *mutex);
void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
void __OSUnlockAllMutex(OSThread *thread);
BOOL OSTryLockMutex(OSMutex *mutex);

#ifdef __cplusplus
}
#endif
#endif
