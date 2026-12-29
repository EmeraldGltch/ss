#include <rvl/mem.h>

// I've tried inlines but only a macro seems to work
#define GetLink(parent_list, obj) ((MEMLink*)(((u32)(obj))+(parent_list)->offs))

void MEMInitList(MEMList *pList, u16 offs) {
    pList->head = NULL;
    pList->tail = NULL;
    pList->num = 0;
    pList->offs = offs;
}

void MEMAppendListObject(MEMList *pList, void *pObj) {
    MEMLink* link;

    if (pList->head == NULL) {
        link = GetLink(pList, pObj);
        link->next = NULL;
        link->prev = NULL;
        pList->head = pObj;
        pList->tail = pObj;
        pList->num++;
    }
    else {
        link = GetLink(pList, pObj);
        link->prev = pList->tail;
        link->next = NULL;

        GetLink(pList, pList->tail)->next = pObj;
        pList->tail = pObj;
        pList->num++;
    }
}

void MEMRemoveListObject(MEMList *pList, void *pObj) {
    MEMLink* pLink = GetLink(pList, pObj);

    if (pLink->prev == NULL) {
        pList->head = pLink->next;
    } else {
        GetLink(pList, pLink->prev)->next = pLink->next;
    }

    if (pLink->next == NULL) {
        pList->tail = pLink->prev;
    } else {
        GetLink(pList, pLink->next)->prev = pLink->prev;
    }

    pLink->prev = NULL;
    pLink->next = NULL;
    pList->num--;
}

void* MEMGetNextListObject(MEMList *pList, void *pObj) {
    if (pObj == NULL) {
        return pList->head;
    }

    return GetLink(pList, pObj)->next;
}
