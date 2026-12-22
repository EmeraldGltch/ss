#include <rvl/os/OSMessage.h>

void OSInitMessageQueue(OSMessageQueue* mq, OSMessage* msgArray, s32 msgCount) {
    OSInitThreadQueue(&mq->sendQueue);
    OSInitThreadQueue(&mq->recvQueue);

    mq->buffer = msgArray;
    mq->capacity = msgCount;
    mq->front = 0;
    mq->size = 0;
}

BOOL OSSendMessage(OSMessageQueue* mq, OSMessage msg, u32 flags) {
    BOOL enabled;
    s32 lastIndex;

    enabled = OSDisableInterrupts();

    while (mq->capacity <= mq->size) {
        if (!(flags & 1)) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }

        OSSleepThread(&mq->sendQueue);
    }

    lastIndex = (mq->front + mq->size) % mq->capacity;
    mq->buffer[lastIndex] = msg;
    mq->size++;
    OSWakeupThread(&mq->recvQueue);

    OSRestoreInterrupts(enabled);
    return TRUE;
}

BOOL OSReceiveMessage(OSMessageQueue* mq, OSMessage* msg, u32 flags) {
    BOOL enabled;

    enabled = OSDisableInterrupts();

    while (mq->size == 0) {
        if (!(flags & 1)) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }

        OSSleepThread(&mq->recvQueue);
    }

    if (msg != NULL) {
        *msg = mq->buffer[mq->front];
    }

    mq->front = (mq->front + 1) % mq->capacity;
    mq->size--;
    OSWakeupThread(&mq->sendQueue);

    OSRestoreInterrupts(enabled);
    return TRUE;
}

// OSJamMessage would go here, but it doesn't exist in the object binary.
