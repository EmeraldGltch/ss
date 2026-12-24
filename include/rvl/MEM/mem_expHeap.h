#ifndef RVL_SDK_MEM_EXP_HEAP_H
#define RVL_SDK_MEM_EXP_HEAP_H
#include "common.h"
#include "rvl/MEM/mem_heapCommon.h"
#ifdef __cplusplus
extern "C" {
#endif

#define MEM_EXP_HEAP_MIN_SIZE (sizeof(MEMiHeapHead) + sizeof(MEMiExpHeapHead) + sizeof(MEMiExpHeapMBlockHead) + 4)

typedef enum {
    MEM_EXP_HEAP_ALLOC_FAST, //!< When allocating memory blocks, take the first
                             //!< usable found block rather than trying to
                             //!< find a more optimal block
} MEMiExpHeapAllocMode;

typedef union MEMiExpHeapMBlockAttribute {
    u16 val;
    struct {
        u16 allocDir : 1;
        u16 alignment : 7;
        u16 groupID : 8;
    } fields;
} MEMiExpHeapMBlockAttribute;

typedef struct MEMiExpHeapMBlockHead {
    union {
        u16 state; // at 0x0
        u16 signature;
    };
    union {
        u16 settings;
        MEMiExpHeapMBlockAttribute attribute;
        struct {
            u16 allocDir : 1;
            u16 align : 7;
            u16 group : 8;
        };
    }; // at 0x2
    union {
        u32 size; // at 0x4
        u32 blockSize;
    };
    struct MEMiExpHeapMBlockHead *prev; // at 0x8
    struct MEMiExpHeapMBlockHead *next; // at 0xC
} MEMiExpHeapMBlockHead;


typedef struct MEMiExpMBlockList {
    MEMiExpHeapMBlockHead *head; // at 0x0
    MEMiExpHeapMBlockHead *tail; // at 0x4
} MEMiExpMBlockList;


typedef union MEMiExpHeapFeature {
    u16 val;
    u16 SHORT_0x12;
    struct {
        u16 unused : 14;
        u16 useMarginOfAlign : 1;
        u16 allocMode : 1;
    } fields;
    struct {
        u16 SHORT_0x12_0_15 : 15;
        u16 allocMode : 1;
    };
} MEMiExpHeapFeature;

// Placed in heap after base heap head
typedef struct MEMiExpHeapHead {
    union {
        MEMiExpMBlockList freeMBlocks; // at 0x0
        MEMiExpMBlockList mbFreeList;
    };
    union {
        MEMiExpMBlockList usedMBlocks; // at 0x8
        MEMiExpMBlockList mbUsedList;
    };
    union {
        u16 group; // at 0x10
        u16 groupID;
    };
    union {
        MEMiExpHeapFeature feature;
        u16 SHORT_0x12;
        struct {
            u16 SHORT_0x12_0_15 : 15;
            u16 allocMode : 1;
        };
    }; // at 0x12
} MEMiExpHeapHead;

MEMHeapHandle MEMCreateExpHeapEx(void *start, u32 size, u16 opt);
MEMHeapHandle MEMDestroyExpHeap(MEMHeapHandle heap);
void *MEMAllocFromExpHeapEx(MEMHeapHandle heap, u32 size, int align);
u32 MEMResizeForMBlockExpHeap(MEMHeapHandle heap, void *memBlock, u32 size);
void MEMFreeToExpHeap(MEMHeapHandle heap, void *memBlock);
u32 MEMGetAllocatableSizeForExpHeap(MEMHeapHandle heap);
u32 MEMGetTotalFreeSizeForExpHeap(MEMHeapHandle heap);
u32 MEMGetAllocatableSizeForExpHeapEx(MEMHeapHandle heap, s32 align);
void MEMSetGroupIdForExpHeap(MEMHeapHandle mHeapHandle, u16 groupId);
u32 MEMAdjustExpHeap(MEMHeapHandle heap);
u32 MEMGetSizeForMBlockExpHeap(const void *block);
void MEMSetAllocModeForExpHeap(MEMHeapHandle heap, u16 allocMode);

static inline MEMHeapHandle MEMCreateExpHeap(void *start, u32 size) {
    return MEMCreateExpHeapEx(start, size, 0);
}

static inline void *MEMAllocFromExpHeap(MEMHeapHandle heap, u32 size) {
    return MEMAllocFromExpHeapEx(heap, size, 4);
}
// This doesn't appear to be inline in SS yet
/*
static inline u32 MEMGetAllocatableSizeForExpHeap(struct MEMiHeapHead *heap) {
    return MEMGetAllocatableSizeForExpHeapEx(heap, 4);
}*/

#ifdef __cplusplus
}
#endif
#endif
