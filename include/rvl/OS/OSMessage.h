#ifndef RVL_SDK_OS_MESSAGE_H
#define RVL_SDK_OS_MESSAGE_H
#include "common.h"
#include "rvl/OS/OSThread.h"


#ifdef __cplusplus
extern "C" {
#endif

// General-purpose typedef
typedef void *OSMessage;

typedef u32 OSMessageFlags;
enum OSMessageFlags_et
{
	OS_MESSAGE_NO_FLAGS			= 0,

	OS_MESSAGE_FLAG_PERSISTENT	= 1 << 0,
};

typedef struct OSMessageQueue {
    union {
        OSThreadQueue sendQueue; // at 0x0
        OSThreadQueue queueSend;
    };
    union {
        OSThreadQueue recvQueue; // at 0x8
        OSThreadQueue queueReceive;
    };
    union {
        OSMessage *buffer;       // at 0x10
        void *msgArray;
    };
    union {
        s32 capacity;            // at 0x14
        s32 msgCount;
    };
    union {
        s32 front;               // at 0x18
        s32 firstIndex;
    };
    union {
        s32 size;                // at 0x1C
        s32 usedCount;
    };
} OSMessageQueue;

void OSInitMessageQueue(OSMessageQueue *queue, void *buffer, s32 capacity);
BOOL OSSendMessage(OSMessageQueue *queue, OSMessage mesg, s32 flags);
BOOL OSReceiveMessage(OSMessageQueue *queue, void *mesg, s32 flags);
BOOL OSJamMessage(OSMessageQueue *queue, OSMessage mesg, s32 flags);

#ifdef __cplusplus
}
#endif
#endif
