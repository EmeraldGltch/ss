#ifndef RVL_SDK_OS_ALLOC_H
#define RVL_SDK_OS_ALLOC_H
#include "common.h"
#ifdef __cplusplus
extern "C" {
#endif

extern volatile s32 __OSCurrHeap;

void *OSAllocFromHeap(s32 handle, s32 size);
void *OSAllocFixed(void *rstart, void *rend);
void OSFreeToHeap(int handle, void *p);
int OSSetCurrentHeap(int handle);
void *OSInitAlloc(void *start, void *end, int numHeaps);
int OSCreateHeap(void *start, void *end);
void OSDestroyHeap(int heap);
void OSAddToHeap(int heap, void *start, void *end);
s32 OSCheckHeap(int heap);
u32 OSReferentSize(void *p);
void OSDumpHeap(int heap);
void OSVisitAllocated(void (*visitor)(void *, u32));

#ifdef __cplusplus
}
#endif
#endif
