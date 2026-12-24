#ifndef RVL_SDK_OS_CACHE_H
#define RVL_SDK_OS_CACHE_H
#include "common.h"
#ifdef __cplusplus
extern "C" {
#endif

#define OS_CACHE_BASE 0xE0000000
#define LC_BASE_PREFIX 0xE000
// Forward declarations
typedef struct OSContext;

void DCEnable(void);
void DCDisable(void);
void DCFreeze(void);
void DCUnfreeze(void);
void DCFlashInvalidate(void);
void DCTouchLoad(void *addr);
void DCBlockZero(void *addr);
void DCBlockStore(void *addr);
void DCBlockFlush(void *addr);
void DCBlockInvalidate(void *addr);
void DCInvalidateRange(void *buf, u32 len);
void DCFlushRange(void *buf, u32 len);
void DCStoreRange(void *buf, u32 len);
void DCFlushRangeNoSync(void *buf, u32 len);
void DCStoreRangeNoSync(void *buf, u32 len);
void DCZeroRange(void *buf, u32 len);
void DCTouchRange(void *buf, u32 len);

void ICInvalidateRange(void *buf, u32 len);
void ICFlashInvalidate(void);
void ICEnable(void);
void ICDisable(void);
void ICFreeze(void);
void ICUnfreeze(void);
void ICBlockInvalidate(void *addr);
void ICSync(void);

void LCEnable(void);
void LCDisable(void);
void LCAllocOneTag(BOOL invalidate, void *tag);
void LCAllocTags(BOOL invalidate, void *startTag, u32 numBlocks);
void LCLoadBlocks(void *dst, void *src, u32 len);
void LCStoreBlocks(void *dst, void *src, u32 len);
void LCAlloc(void *addr, u32 nBytes);
void LCAllocNoInvalidate(void *addr, u32 nBytes);
u32 LCLoadData(void *dst, void *src, u32 len);
u32 LCStoreData(void *dst, void *src, u32 len);
u32 LCQueueLength(void);
void LCQueueWait(u32 n);

void L2Enable(void);
void L2Disable(void);
void L2GlobalInvalidate(void);

void DMAErrorHandler(u16 error, OSContext *ctx, ...);

void __OSCacheInit(void);

#ifdef __cplusplus
}
#endif
#endif
