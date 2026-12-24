#ifndef RVL_SDK_GX_FIFO_H
#define RVL_SDK_GX_FIFO_H
#include "common.h"
#include "rvl/GX/GXInternal.h"
#include "rvl/OS/OSThread.h"

#ifdef __cplusplus
extern "C" {
#endif

GX_DECL_PUBLIC_STRUCT(GXFifoObj, 128);

void GXInitFifoBase(GXFifoObj *fifo, void *base, u32 size);
void GXInitFifoPtrs(GXFifoObj *fifo, void *readPtr, void *writePtr);
void GXInitFifoLimits(GXFifoObj *fifo, u32 hiWatermark, u32 loWatermark);
void GXSetCPUFifo(GXFifoObj *fifo);
GXFifoObj *GXGetCPUFifo(void);
void GXSetGPFifo(GXFifoObj *fifo);
GXFifoObj *GXGetGPFifo(void);
void GXGetGPStatus(GXBool *overhi, GXBool *underlow, GXBool *readIdle, GXBool *cmdIdle, GXBool *brkpt);
void GXGetFifoPtrs(GXFifoObj *fifo, void **readPtr, void **writePtr);
void *GXGetFifoBase(const GXFifoObj *fifo);
u32 GXGetFifoSize(const GXFifoObj *fifo);
void GXGetFifoLimits(const GXFifoObj *fifo, u32 *hi, u32 *lo);

static inline u32 GXGetFifoCount(GXFifoObj *fifo) {
    return ((__GXFifoObj *)fifo)->count;
}

static inline u8 GXGetFifoWrap(GXFifoObj *fifo) {
    return ((__GXFifoObj *)fifo)->wrap;
}

GXBreakPtCallback GXSetBreakPtCallback(GXBreakPtCallback callback);
void GXEnableBreakPt(void *break_pt);
void GXDisableBreakPt(void);
u32 GXGetOverflowCount(void);
u32 GXResetOverflowCount(void);
GXBool __GXIsGPFifoReady(void);
void __GXSaveFifo(void);
void __GXCleanGPFifo(void);
void __GXFifoInit(void);

#define GXSaveCPUFifo(fifo) GXFlush()
#define __GXSaveCPUFifoAux(fifo) ((void)(fifo))

OSThread *GXSetCurrentGXThread(void);
OSThread *GXGetCurrentGXThread(void);
GXDrawDoneCallback GXSetDrawDoneCallback(GXDrawDoneCallback callback);
#ifdef __cplusplus
}
#endif
#endif
