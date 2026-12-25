#include <rvl/ax.h>
#include <rvl/os.h>

#include <cstring>

#define AX_AUX_AB_SLOT_SIZE (AX_SAMPLES_PER_FRAME * 4)
#define AX_AUX_C_SLOT_SIZE (AX_SAMPLES_PER_FRAME * 3)

static u32 __AXAuxA[3][AX_AUX_AB_SLOT_SIZE] ALIGN_DECL(32);
static u32 __AXAuxB[3][AX_AUX_AB_SLOT_SIZE] ALIGN_DECL(32);
static u32 __AXAuxC[3][AX_AUX_C_SLOT_SIZE] ALIGN_DECL(32);

static u8 __clearAuxA[4];
static u8 __clearAuxB[4];
static u8 __clearAuxC[4];

static AXAuxCallback __AXCallbackAuxA;
static AXAuxCallback __AXCallbackAuxB;
static AXAuxCallback __AXCallbackAuxC;

static void* __AXContextAuxA;
static void* __AXContextAuxB;
static void* __AXContextAuxC;

static void* __AXAuxAInput;
static void* __AXAuxAOutput;
static void* __AXAuxBInput;
static void* __AXAuxBOutput;
static void* __AXAuxCInput;
static void* __AXAuxCOutput;

static u32 __AXAuxInputPosition;
static u32 __AXAuxOutputPosition;
u32 __AXAuxCpuReadWritePosition;

void __AXAuxInit(void) {
    u32* a = (u32*)__AXAuxA;
    u32* b = (u32*)__AXAuxB;
    u32* c = (u32*)__AXAuxC;
    u32 i;

    __AXCallbackAuxA = NULL;
    __AXCallbackAuxB = NULL;
    __AXCallbackAuxC = NULL;
    __AXContextAuxA = NULL;
    __AXContextAuxB = NULL;
    __AXContextAuxC = NULL;
    __AXAuxInputPosition = 0;
    __AXAuxOutputPosition = 1;
    __AXAuxCpuReadWritePosition = 2;

    for (i = 0; i < AX_SAMPLES_PER_FRAME * AX_STEREO_CHAN_MAX; i++) {
        *a++ = 0;
        *b++ = 0;
        *c++ = 0;
    }

    memset(__clearAuxA, 0, 3);
    memset(__clearAuxB, 0, 3);
    memset(__clearAuxC, 0, 3);
}

void __AXGetAuxAInput(void** out) {
    if (__AXCallbackAuxA) {
        *out = __AXAuxA[__AXAuxInputPosition];
    } else {
        *out = NULL;
    }
}

void __AXGetAuxAOutput(void** out) {
    *out = __AXAuxA[__AXAuxOutputPosition];
}

void __AXGetAuxAInputDpl2(void** out) {
    *out = &__AXAuxA[__AXAuxInputPosition][AX_SAMPLES_PER_FRAME * 3];
}

void __AXGetAuxAOutputDpl2R(void** out) {
    *out = &__AXAuxA[__AXAuxOutputPosition][AX_SAMPLES_PER_FRAME];
}

void __AXGetAuxAOutputDpl2Ls(void** out) {
    *out = &__AXAuxA[__AXAuxOutputPosition][AX_SAMPLES_PER_FRAME * 2];
}

void __AXGetAuxAOutputDpl2Rs(void** out) {
    *out = &__AXAuxA[__AXAuxOutputPosition][AX_SAMPLES_PER_FRAME * 3];
}

void __AXGetAuxBInput(void** out) {
    if (__AXCallbackAuxB) {
        *out = __AXAuxB[__AXAuxInputPosition];
    } else {
        *out = NULL;
    }
}

void __AXGetAuxBOutput(void** out) {
    *out = __AXAuxB[__AXAuxOutputPosition];
}

void __AXGetAuxBInputDpl2(void** out) {
    *out = &__AXAuxB[__AXAuxInputPosition][AX_SAMPLES_PER_FRAME * 3];
}

void __AXGetAuxBOutputDpl2R(void** out) {
    *out = &__AXAuxB[__AXAuxOutputPosition][AX_SAMPLES_PER_FRAME];
}

void __AXGetAuxBOutputDpl2Ls(void** out) {
    *out = &__AXAuxB[__AXAuxOutputPosition][AX_SAMPLES_PER_FRAME * 2];
}

void __AXGetAuxBOutputDpl2Rs(void** out) {
    *out = &__AXAuxB[__AXAuxOutputPosition][AX_SAMPLES_PER_FRAME * 3];
}

void __AXGetAuxCInput(void** out) {
    if (__AXCallbackAuxC) {
        *out = __AXAuxC[__AXAuxInputPosition];
    } else {
        *out = NULL;
    }
}

void __AXGetAuxCOutput(void** out) {
    *out = __AXAuxC[__AXAuxOutputPosition];
}

void __AXProcessAux(void) {
    __AXAuxAInput = __AXAuxA[__AXAuxInputPosition];
    __AXAuxAOutput = __AXAuxA[__AXAuxOutputPosition];
    __AXAuxBInput = __AXAuxB[__AXAuxInputPosition];
    __AXAuxBOutput = __AXAuxB[__AXAuxOutputPosition];
    __AXAuxCInput = __AXAuxC[__AXAuxInputPosition];
    __AXAuxCOutput = __AXAuxC[__AXAuxOutputPosition];

    if (__AXCallbackAuxA) {
        if (__AXClMode == AX_CL_MODE_DPL2) {
            void* chans[4];
            chans[0] = __AXAuxA[__AXAuxCpuReadWritePosition];
            chans[1] = &__AXAuxA[__AXAuxCpuReadWritePosition][AX_SAMPLES_PER_FRAME];
            chans[2] = &__AXAuxA[__AXAuxCpuReadWritePosition][AX_SAMPLES_PER_FRAME * 2];
            chans[3] = &__AXAuxA[__AXAuxCpuReadWritePosition][AX_SAMPLES_PER_FRAME * 3];
            DCInvalidateRange(chans[0], AX_FRAME_SIZE * 4);
            __AXCallbackAuxA(chans, __AXContextAuxA);
            DCFlushRangeNoSync(chans[0], AX_FRAME_SIZE * 4);
        } else {
            void* chans[3];
            chans[0] = __AXAuxA[__AXAuxCpuReadWritePosition];
            chans[1] = &__AXAuxA[__AXAuxCpuReadWritePosition][AX_SAMPLES_PER_FRAME];
            chans[2] = &__AXAuxA[__AXAuxCpuReadWritePosition][AX_SAMPLES_PER_FRAME * 2];
            DCInvalidateRange(chans[0], AX_FRAME_SIZE * 3);
            __AXCallbackAuxA(chans, __AXContextAuxA);
            DCFlushRangeNoSync(chans[0], AX_FRAME_SIZE * 3);
        }
    } else if (__clearAuxA[__AXAuxCpuReadWritePosition]) {
        u32* aux = __AXAuxA[__AXAuxCpuReadWritePosition];
        memset(aux, 0, AX_FRAME_SIZE * 4);
        DCFlushRange(aux, AX_FRAME_SIZE * 4);
        __clearAuxA[__AXAuxCpuReadWritePosition] = 0;
    }

    if (__AXCallbackAuxB) {
        if (__AXClMode == AX_CL_MODE_DPL2) {
            void* chans[4];
            chans[0] = __AXAuxB[__AXAuxCpuReadWritePosition];
            chans[1] = &__AXAuxB[__AXAuxCpuReadWritePosition][AX_SAMPLES_PER_FRAME];
            chans[2] = &__AXAuxB[__AXAuxCpuReadWritePosition][AX_SAMPLES_PER_FRAME * 2];
            chans[3] = &__AXAuxB[__AXAuxCpuReadWritePosition][AX_SAMPLES_PER_FRAME * 3];
            DCInvalidateRange(chans[0], AX_FRAME_SIZE * 4);
            __AXCallbackAuxB(chans, __AXContextAuxB);
            DCFlushRangeNoSync(chans[0], AX_FRAME_SIZE * 4);
        } else {
            void* chans[3];
            chans[0] = __AXAuxB[__AXAuxCpuReadWritePosition];
            chans[1] = &__AXAuxB[__AXAuxCpuReadWritePosition][AX_SAMPLES_PER_FRAME];
            chans[2] = &__AXAuxB[__AXAuxCpuReadWritePosition][AX_SAMPLES_PER_FRAME * 2];
            DCInvalidateRange(chans[0], AX_FRAME_SIZE * 3);
            __AXCallbackAuxB(chans, __AXContextAuxB);
            DCFlushRangeNoSync(chans[0], AX_FRAME_SIZE * 3);
        }
    } else if (__clearAuxB[__AXAuxCpuReadWritePosition]) {
        u32* aux = __AXAuxB[__AXAuxCpuReadWritePosition];
        memset(aux, 0, AX_FRAME_SIZE * 4);
        DCFlushRange(aux, AX_FRAME_SIZE * 4);
        __clearAuxB[__AXAuxCpuReadWritePosition] = 0;
    }

    if (__AXCallbackAuxC && __AXClMode != AX_CL_MODE_DPL2) {
        void* chans[3];
        chans[0] = __AXAuxC[__AXAuxCpuReadWritePosition];
        chans[1] = &__AXAuxC[__AXAuxCpuReadWritePosition][AX_SAMPLES_PER_FRAME];
        chans[2] = &__AXAuxC[__AXAuxCpuReadWritePosition][AX_SAMPLES_PER_FRAME * 2];
        DCInvalidateRange(chans[0], AX_FRAME_SIZE * 3);
        __AXCallbackAuxC(chans, __AXContextAuxC);
        DCFlushRangeNoSync(chans[0], AX_FRAME_SIZE * 3);
    } else if (!__AXCallbackAuxC && __clearAuxC[__AXAuxCpuReadWritePosition]) {
        u32* aux = __AXAuxC[__AXAuxCpuReadWritePosition];
        memset(aux, 0, AX_FRAME_SIZE * 3);
        DCFlushRange(aux, AX_FRAME_SIZE * 3);
        __clearAuxC[__AXAuxCpuReadWritePosition] = 0;
    }

    __AXAuxInputPosition = (__AXAuxInputPosition + 1) % 3;
    __AXAuxOutputPosition = (__AXAuxOutputPosition + 1) % 3;
    __AXAuxCpuReadWritePosition = (__AXAuxCpuReadWritePosition + 1) % 3;
}

void AXRegisterAuxACallback(AXAuxCallback callback, void* context) {
    BOOL enabled = OSDisableInterrupts();

    __AXCallbackAuxA = callback;
    __AXContextAuxA = context;

    if (callback == NULL) {
        memset(&__clearAuxA, TRUE, 3);
    }

    OSRestoreInterrupts(enabled);
}

void AXRegisterAuxBCallback(AXAuxCallback callback, void* context) {
    BOOL enabled = OSDisableInterrupts();

    __AXCallbackAuxB = callback;
    __AXContextAuxB = context;

    if (callback == NULL) {
        memset(&__clearAuxB, TRUE, 3);
    }

    OSRestoreInterrupts(enabled);
}

void AXRegisterAuxCCallback(AXAuxCallback callback, void* context) {
    BOOL enabled = OSDisableInterrupts();

    __AXCallbackAuxC = callback;
    __AXContextAuxC = context;

    if (callback == NULL) {
        memset(&__clearAuxC, TRUE, 3);
    }

    OSRestoreInterrupts(enabled);
}

void AXGetAuxACallback(AXAuxCallback* callback, void** context) {
    *callback = __AXCallbackAuxA;
    *context = __AXContextAuxA;
}

void AXGetAuxBCallback(AXAuxCallback* callback, void** context) {
    *callback = __AXCallbackAuxB;
    *context = __AXContextAuxB;
}

void AXGetAuxCCallback(AXAuxCallback* callback, void** context) {
    *callback = __AXCallbackAuxC;
    *context = __AXContextAuxC;
}
