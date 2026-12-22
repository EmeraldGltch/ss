#include <rvl/nand.h>

BOOL __OSCreateNandbootInfo(void) {
    NANDStatus status;
    NANDResult result;

    result = NANDPrivateGetStatus("/shared2/sys/NANDBOOTINFO", &status);
    if (result == NAND_RESULT_OK && status.perm == 0x3F) {
        return TRUE;
    }

    if (result == NAND_RESULT_OK && status.perm != 0x3F) {
        result = NANDPrivateDelete("/shared2/sys/NANDBOOTINFO");
        if (result != NAND_RESULT_OK) {
            return FALSE;
        }
    } else if (result != NAND_RESULT_NOEXISTS) {
        return FALSE;
    }

    result = NANDPrivateCreate("/shared2/sys/NANDBOOTINFO", 0x3F, 0);
    if (result != NAND_RESULT_OK) {
        return FALSE;
    }

    return TRUE;
}

static u32 CheckSum(void* info) {
    u32* ptr = (u32*)((u8*)info + 4);
    u32 sum = 0;
    u32 i;

    for (i = 0; i < (0x1020 - 4) / 4; i++) {
        sum += *ptr;
        ptr++;
    }

    return sum;
}

BOOL __OSWriteNandbootInfo(void* info) {
    NANDFileInfo fileInfo;
    s32 result;

    *(u32*)info = CheckSum(info);
    result = NANDPrivateOpen("/shared2/sys/NANDBOOTINFO", &fileInfo, 2);

    if (result == 0) {
        result = NANDWrite(&fileInfo, info, (u32)0x1020);

        if (result != (u32)0x1020) {
            NANDClose(&fileInfo);
            return FALSE;
        }

        result = NANDClose(&fileInfo);

        if (result != 0) {
            return FALSE;
        }
    } else {
        return FALSE;
    }

    return TRUE;
}
