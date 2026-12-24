#ifndef RVL_SDK_IPC_MEMORY_H
#define RVL_SDK_IPC_MEMORY_H
#include "common.h"
#include "rvl/IPC/ipcclt.h"
#ifdef __cplusplus
extern "C" {
#endif

IOSHeapId iosCreateHeap(void *, u32);

void *iosAllocAligned(IOSHeapId, u32, u32);
IOSError iosFree(IOSHeapId, void *);

#ifdef __cplusplus
}
#endif
#endif
