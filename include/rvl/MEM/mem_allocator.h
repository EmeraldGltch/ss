#ifndef RVL_SDK_MEM_ALLOCATOR_H
#define RVL_SDK_MEM_ALLOCATOR_H
#include "common.h"
#include "rvl/MEM/mem_heapCommon.h"
#ifdef __cplusplus
extern "C" {
#endif

// Forward declarations
typedef struct MEMAllocator;
typedef struct MEMiHeapHead;

typedef void *(*MEMAllocatorAllocFunc)(struct MEMAllocator *allocator, u32 size);
typedef void (*MEMAllocatorFreeFunc)(struct MEMAllocator *allocator, void *block);

typedef struct MEMAllocatorFuncs {
    union {
        MEMAllocatorAllocFunc allocFunc; // at 0x0
        MEMAllocatorAllocFunc pfAlloc;
    };
    union {
        MEMAllocatorFreeFunc freeFunc; // at 0x4
        MEMAllocatorFreeFunc pfFree;
    };
} MEMAllocatorFuncs;


typedef struct MEMAllocator {
    union {
        const MEMAllocatorFuncs *funcs; // at 0x0
        const MEMAllocatorFuncs *pFunc;
    };
    union {
        void *heap;   // at 0x4
        MEMHeapHandle pHeap;
    };
    u32 heapParam1; // at 0x8
    u32 heapParam2; // at 0xC
} MEMAllocator;

void *MEMAllocFromAllocator(MEMAllocator *allocator, u32 size);
void MEMFreeToAllocator(MEMAllocator *allocator, void *block);

void MEMInitAllocatorForExpHeap(MEMAllocator *allocator, MEMHeapHandle heap, int align);
void MEMInitAllocatorForFrmHeap(MEMAllocator *allocator, MEMHeapHandle heap, int align);

#ifdef __cplusplus
}
#endif
#endif
