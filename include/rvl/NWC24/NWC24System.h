#ifndef RVL_SDK_NWC24_SYSTEM_H
#define RVL_SDK_NWC24_SYSTEM_H
#include "common.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef s32 NWC24Err;
#define NWC24_OK 0

NWC24Err NWC24iPrepareShutdown(void);
NWC24Err NWC24iSetRtcCounter_(int rtc, BOOL param_1);
NWC24Err NWC24iOpenResourceManager_(const char *callerName, const char *path, s32 *fd, u32 flags);
NWC24Err NWC24iCloseResourceManager_(const char *callerName, s32 fd);
NWC24Err NWC24iCloseResourceManagerAsync_(const char *callerName, s32 fd);
NWC24Err NWC24iIoctlResourceManager_(
    const char *callerName, s32 fd, s32 cmd, void *input, u32 inputLen, void *output, u32 outputLen
);
NWC24Err NWC24iIoctlResourceManagerAsync_(
    const char *callerName,
    s32 fd,
    s32 cmd,
    void *input,
    u32 inputLen,
    void *output,
    u32 outputLen,
    void *cbArg
);
BOOL NWC24iIsAsyncRequestPending_(void);
NWC24Err NWC24iRequestShutdown(u32 event, s32 *result);
BOOL NWC24Shutdown_(BOOL final, u32 event);

#ifdef __cplusplus
}
#endif
#endif
