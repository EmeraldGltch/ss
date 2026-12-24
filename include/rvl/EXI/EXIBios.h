#ifndef RVL_SDK_EXI_BIOS_H
#define RVL_SDK_EXI_BIOS_H
#include "common.h"
#include "rvl/EXI/EXICommon.h"


#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    EXI_FREQ_1MHZ,
    EXI_FREQ_2MHZ,
    EXI_FREQ_4MHZ,
    EXI_FREQ_8MHZ,
    EXI_FREQ_16MHZ,
    EXI_FREQ_32HZ,
} EXIFreq;


typedef struct EXIItem {
    u32 dev;              // at 0x0
    EXICallback callback; // at 0x4
} EXIItem;

typedef struct EXIData {
    EXICallback exiCallback; // at 0x0
    EXICallback tcCallback;  // at 0x4
    EXICallback extCallback; // at 0x8
    volatile s32 state;      // at 0xC
    union {
        s32 bytesRead;       // at 0x10
        int immLen;
    };
    union {
        void *buffer;        // at 0x14
        u8 *immBuf;
    };
    u32 dev;                 // at 0x18
    u32 id;                  // at 0x1C
    union {
        UNKWORD WORD_0x20;
        s32 idTime;
    };
    union {
        s32 numItems;        // at 0x24
        int items;
    };
    union {
        EXIItem itemArray[3]; // at 0x28
        EXIItem queue[3];
    };
} EXIData;


BOOL EXIImm(s32 chan, void *buf, s32 len, u32 type, EXICallback callback);
BOOL EXIImmEx(s32 chan, void *buf, s32 len, u32 type);
BOOL EXIDma(s32 chan, void *buf, s32 len, u32 type, EXICallback callback);
BOOL EXISync(s32 chan);
u32 EXIClearInterrupts(s32 chan, int exi, int tc, int ext);
EXICallback EXISetExiCallback(s32 chan, EXICallback callback);
void EXIProbeReset(void);
BOOL EXIProbe(s32 chan);
s32 EXIProbeEx(s32 chan);
BOOL EXIAttach(s32 chan, EXICallback callback);
BOOL EXIDetach(s32 chan);
BOOL EXISelectSD(s32 chan, u32 dev, u32 freq);
BOOL EXISelect(s32 chan, u32 dev, u32 freq);
BOOL EXIDeselect(s32 chan);
void EXIInit(void);
BOOL EXILock(s32 chan, u32 dev, EXICallback callback);
BOOL EXIUnlock(s32 chan);
u32 EXIGetState(s32 chan);
s32 EXIGetID(s32 chan, u32 dev, u32 *out);
s32 EXIGetType(s32 chan, u32 dev, u32 *type);
char *EXIGetTypeString(u32 type);

#ifdef __cplusplus
}
#endif
#endif
