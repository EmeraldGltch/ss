#ifndef RVL_SDK_IPC_PROFILE_H
#define RVL_SDK_IPC_PROFILE_H
#include "common.h"
#include "rvl/IPC/ipcclt.h"

#ifdef __cplusplus
extern "C" {
#endif

void IPCiProfInit(void);
void IPCiProfQueueReq(IPCRequest *req, s32 handle);
void IPCiProfAck(void);
void IPCiProfReply(IPCRequest *req, s32 handle);

#ifdef __cplusplus
}
#endif
#endif
