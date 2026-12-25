#include <rvl/ax.h>
#include <rvl/os.h>
#include <common.h>

u32 __AXCommandListIndex[2];
u16* __AXCommandListPtr;
u32 __AXClMode;
u32 __AXCommandListCycles;
BOOL __AXCompressorEnabled;
u16* __AXCompressorTablePtr;
u16 __AXSampleFormat;
u16 __AXMasterVolume;
u16 __AXAuxAVolume;
u16 __AXAuxBVolume;
u16 __AXAuxCVolume;

u16 __AXCommandList[2][AX_CL_MAX_CMD];

#define __AXWriteToCommandList(cmd)      \
    do {                                 \
        *__AXCommandListPtr = (u16)(cmd); \
        __AXCommandListPtr++;            \
    } while (0)

u32 __AXGetCommandListCycles(void) {
    return __AXCommandListCycles;
}

void* __AXGetCommandListAddress(void) {
    u32 index = __AXCommandListIndex[0];
    void* address = &__AXCommandList[index][0];

    index = (index + 1) & 1;
    __AXCommandListIndex[0] = index;
    __AXCommandListPtr = &__AXCommandList[index][0];
    return address;
}

void __AXNextFrame(void* surround, void* lr, void* rmt) {
    u16* commandList = __AXCommandListPtr;
    void* ptr;

    __AXCommandListCycles = 0x1e83;
    ptr = __AXGetStudio();

    __AXWriteToCommandList(0);
    __AXWriteToCommandList((u32)ptr >> 16);
    __AXWriteToCommandList((u32)ptr);
    __AXCommandListCycles += 0x101e;

    switch (__AXClMode) {
    case AX_CL_MODE_STEREO:
        __AXWriteToCommandList(1);
        __AXWriteToCommandList((u32)surround >> 16);
        __AXWriteToCommandList((u32)surround);
        __AXCommandListCycles += 0x2dd;
        break;
    case AX_CL_MODE_SURROUND:
        __AXWriteToCommandList(2);
        __AXWriteToCommandList((u32)surround >> 16);
        __AXWriteToCommandList((u32)surround);
        __AXCommandListCycles += 0x33d;
        break;
    case AX_CL_MODE_DPL2:
        __AXWriteToCommandList(3);
        __AXWriteToCommandList((u32)surround >> 16);
        __AXWriteToCommandList((u32)surround);
        __AXCommandListCycles += 0x39d;
        break;
    }

    ptr = __AXGetPBs();
    __AXWriteToCommandList(4);
    __AXWriteToCommandList((u32)ptr >> 16);
    __AXWriteToCommandList((u32)ptr);

    if (__AXClMode == AX_CL_MODE_DPL2) {
        __AXGetAuxAInput(&ptr);
        if (ptr != NULL) {
            __AXWriteToCommandList(8);
            __AXWriteToCommandList(__AXAuxAVolume);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXGetAuxAInputDpl2(&ptr);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXGetAuxAOutput(&ptr);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXGetAuxAOutputDpl2R(&ptr);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXGetAuxAOutputDpl2Ls(&ptr);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXGetAuxAOutputDpl2Rs(&ptr);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXCommandListCycles += 0xbdc;
        }

        __AXGetAuxBInput(&ptr);
        if (ptr != NULL) {
            __AXWriteToCommandList(9);
            __AXWriteToCommandList(__AXAuxBVolume);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXGetAuxBInputDpl2(&ptr);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXGetAuxBOutput(&ptr);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXGetAuxBOutputDpl2R(&ptr);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXGetAuxBOutputDpl2Ls(&ptr);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXGetAuxBOutputDpl2Rs(&ptr);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXCommandListCycles += 0xbdc;
        }
    } else {
        __AXGetAuxAInput(&ptr);
        if (ptr != NULL) {
            __AXWriteToCommandList(5);
            __AXWriteToCommandList(__AXAuxAVolume);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXGetAuxAOutput(&ptr);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXCommandListCycles += 0x8bb;
        }

        __AXGetAuxBInput(&ptr);
        if (ptr != NULL) {
            __AXWriteToCommandList(6);
            __AXWriteToCommandList(__AXAuxBVolume);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXGetAuxBOutput(&ptr);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXCommandListCycles += 0x8bb;
        }

        __AXGetAuxCInput(&ptr);
        if (ptr != NULL) {
            __AXWriteToCommandList(7);
            __AXWriteToCommandList(__AXAuxCVolume);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXGetAuxCOutput(&ptr);
            __AXWriteToCommandList((u32)ptr >> 16);
            __AXWriteToCommandList((u32)ptr);

            __AXCommandListCycles += 0x8bb;
        }
    }

    if (__AXCompressorEnabled) {
        __AXWriteToCommandList(0x0a);
        __AXWriteToCommandList(AX_MAX_VOLUME);
        __AXWriteToCommandList(__AXSampleFormat);
        __AXWriteToCommandList((u32)__AXCompressorTablePtr >> 16);
        __AXWriteToCommandList((u32)__AXCompressorTablePtr);
        __AXCommandListCycles += 0x73a;
    }

    __AXWriteToCommandList(0x0d);
    __AXWriteToCommandList(((u32*)rmt)[0] >> 16);
    __AXWriteToCommandList(((u32*)rmt)[0]);
    __AXWriteToCommandList(((u32*)rmt)[1] >> 16);
    __AXWriteToCommandList(((u32*)rmt)[1]);
    __AXWriteToCommandList(((u32*)rmt)[2] >> 16);
    __AXWriteToCommandList(((u32*)rmt)[2]);
    __AXWriteToCommandList(((u32*)rmt)[3] >> 16);
    __AXWriteToCommandList(((u32*)rmt)[3]);
    __AXCommandListCycles += 0x199;

    if (__AXClMode == AX_CL_MODE_DPL2) {
        __AXWriteToCommandList(0x0c);
        __AXWriteToCommandList(__AXMasterVolume);
        __AXWriteToCommandList((u32)surround >> 16);
        __AXWriteToCommandList((u32)surround);
        __AXWriteToCommandList((u32)lr >> 16);
        __AXWriteToCommandList((u32)lr);
        __AXCommandListCycles += 0x4ab;
    } else {
        __AXWriteToCommandList(0x0b);
        __AXWriteToCommandList(__AXMasterVolume);
        __AXWriteToCommandList((u32)surround >> 16);
        __AXWriteToCommandList((u32)surround);
        __AXWriteToCommandList((u32)lr >> 16);
        __AXWriteToCommandList((u32)lr);
        __AXCommandListCycles += 0x494;
    }

    __AXWriteToCommandList(0x0e);
    __AXCommandListCycles += 0x1e;
    DCFlushRange(commandList, AX_CL_SIZE);
}

void __AXClInit(void) {
    __AXClMode = AX_CL_MODE_STEREO;
    __AXCommandListIndex[0] = 0;
    __AXCommandListPtr = &__AXCommandList[0][0];
    __AXCompressorEnabled = TRUE;
    __AXCompressorTablePtr = __AXCompressorDefaultTable;
    __AXSampleFormat = 10;
    __AXMasterVolume = AX_MAX_VOLUME;
    __AXAuxAVolume = AX_MAX_VOLUME;
    __AXAuxBVolume = AX_MAX_VOLUME;
    __AXAuxCVolume = AX_MAX_VOLUME;
}

void AXSetMode(u32 mode) {
    __AXClMode = mode;
}

u32 AXGetMode(void) {
    return __AXClMode;
}

void AXSetCompressor(BOOL enabled) {
    __AXCompressorEnabled = enabled;
}

u16 AXGetAuxAReturnVolume(void) {
    return __AXAuxAVolume;
}

u16 AXGetAuxBReturnVolume(void) {
    return __AXAuxBVolume;
}

u16 AXGetAuxCReturnVolume(void) {
    return __AXAuxCVolume;
}

void AXSetMasterVolume(u16 volume) {
    if (volume > AX_MAX_VOLUME) {
        volume = AX_MAX_VOLUME;
    }
    __AXMasterVolume = volume;
}

void AXSetAuxAReturnVolume(u16 volume) {
    __AXAuxAVolume = volume;
}

void AXSetAuxBReturnVolume(u16 volume) {
    __AXAuxBVolume = volume;
}

void AXSetAuxCReturnVolume(u16 volume) {
    __AXAuxCVolume = volume;
}
