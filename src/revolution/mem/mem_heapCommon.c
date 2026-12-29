#include <rvl/mem.h>

static MEMList sRootList;
static BOOL sRootListInitialized = FALSE;
static OSMutex sRootMutex;

static MEMiHeapHead* FindContainHeap_(MEMList* pList, const void* memBlock) {
    MEMiHeapHead* pHeapHd = NULL;
    while (NULL != (pHeapHd = (MEMiHeapHead*)MEMGetNextListObject(pList, pHeapHd))) {
        if (GetUIntPtr(pHeapHd->heapStart) <= GetUIntPtr(memBlock) && GetUIntPtr(memBlock) < GetUIntPtr(pHeapHd->heapEnd)) {
            MEMiHeapHead* pChildHeapHd = FindContainHeap_(&pHeapHd->childList, memBlock);
            if (pChildHeapHd) {
                return pChildHeapHd;
            }
            return pHeapHd;
        }
    }
    return NULL;
}

static MEMiHeapHead* FindParentHeap_(MEMiHeapHead* pHeapHd, const MEMiHeapHead* pTarget) {
    MEMList* pList = &pHeapHd->childList;
    MEMiHeapHead* pChildHeapHd = NULL;

    while (NULL != (pChildHeapHd = (MEMiHeapHead*)MEMGetNextListObject(pList, pChildHeapHd))) {
        if (pChildHeapHd == pTarget) {
            return pHeapHd;
        }
        if (GetUIntPtr(pChildHeapHd->heapStart) <= GetUIntPtr(pTarget) &&
            GetUIntPtr(pTarget) < GetUIntPtr(pChildHeapHd->heapEnd)) {
            return FindParentHeap_(pChildHeapHd, pTarget);
        }
    }

    return NULL;
}

static MEMList* FindListContainHeap_(const MEMiHeapHead* pHeapHd) {
    MEMList* pList = &sRootList;

    MEMiHeapHead* pContainHeap = FindContainHeap_(&sRootList, pHeapHd);

    if (pContainHeap) {
        pList = &pContainHeap->childList;
    }

    return pList;
}

#define FillNoUseMemory(pHeapHd, address, size) ((void)0)

void MEMiInitHeapHead(MEMiHeapHead* pHeapHd, u32 signature, void* heapStart, void* heapEnd, u16 optFlag) {
    pHeapHd->signature = signature;
    pHeapHd->heapStart = heapStart;
    pHeapHd->heapEnd = heapEnd;
    pHeapHd->attribute.val = 0;

    SetOptForHeap(pHeapHd, optFlag);

    FillNoUseMemory(pHeapHd, heapStart, GetOffsetFromPtr(heapStart, heapEnd));
    MEM_INIT_LIST(&pHeapHd->childList, MEMiHeapHead, link);

    if (!sRootListInitialized) {
        MEM_INIT_LIST(&sRootList, MEMiHeapHead, link);
        OSInitMutex(&sRootMutex);
        sRootListInitialized = TRUE;
    }

    OSInitMutex(&pHeapHd->mutex);
    OSLockMutex(&sRootMutex);
    MEMAppendListObject(FindListContainHeap_(pHeapHd), pHeapHd);
    OSUnlockMutex(&sRootMutex);
}

void MEMiFinalizeHeap(MEMiHeapHead* pHeapHd) {
    OSLockMutex(&sRootMutex);
    MEMRemoveListObject(FindListContainHeap_(pHeapHd), pHeapHd);
    OSUnlockMutex(&sRootMutex);
    pHeapHd->signature = 0;
}

MEMiHeapHead* MEMFindContainHeap(const void* memBlock) {
    return FindContainHeap_(&sRootList, memBlock);
}

MEMiHeapHead* MEMFindParentHeap(const MEMiHeapHead* pHandle) {
    MEMiHeapHead* pIterHeap = NULL;

    while (NULL != (pIterHeap = (MEMiHeapHead*)MEMGetNextListObject(&sRootList, pIterHeap))) {
        if (pIterHeap == pHandle) {
            return NULL;
        }
        if (GetUIntPtr(pIterHeap->heapStart) <= GetUIntPtr(pHandle) &&
            GetUIntPtr(pHandle) < GetUIntPtr(pIterHeap->heapEnd)) {
            return FindParentHeap_(pIterHeap, pHandle);
        }
    }

    return NULL;
}
