#include "rvl/OS.h"

#include "rvl/DVD.h"
#include "rvl/SC.h"

extern BOOL __OSInReboot;
extern u32 __PADSpec;

OSTime __OSStartTime;

OSExecParams __OSRebootParams;
static DVDDriveInfo DriveInfo;
static DVDCommandBlock DriveBlock;

static OSBootInfo* volatile BootInfo;
static u32* BI2DebugFlag;
static u32 BI2DebugFlagHolder;
static char GameNameBuffer[5];
static OSExceptionHandler* OSExceptionTable;
static BOOL AreWeInitialized;
static f64 ZeroPS;
static f64 ZeroF;

BOOL __OSIsGcam;
BOOL __OSInNandBoot;
BOOL __OSInIPL;

#define __DIRegs ((vu32*)0xCD006000)
vu16 __OSDeviceCode AT_ADDRESS(0x8000 << 16 | 0x30E6);

static const char* __OSVersion = "<< RVL_SDK - OS \trelease build: Aug 23 2010 17:33:06 (0x4302_145) >>";

void OSExceptionInit(void);
void __OSThreadInit(void);
void __OSInitIPCBuffer(void);
void __OSInterruptInit(void);
void __OSContextInit(void);
void __OSCacheInit(void);
void __OSInitMemoryProtection(void);
void __OSUnhandledException(u8 type, OSContext* ctx, u32 dsisr, u32 dar);
void OSDefaultExceptionHandler(u8 type, OSContext* ctx);

asm void __OSInitFPRs(void) {
    nofralloc

    mfmsr r3
    ori r3, r3, 0x2000
    mtmsr r3
    mfspr r3, 920
    extrwi. r3, r3, 1, 2
    beq no_ps
    lis r3, ZeroPS@ha
    addi r3, r3, ZeroPS@l
    psq_l f0, 0x0(r3), 0, 0
    ps_mr f1, f0
    ps_mr f2, f0
    ps_mr f3, f0
    ps_mr f4, f0
    ps_mr f5, f0
    ps_mr f6, f0
    ps_mr f7, f0
    ps_mr f8, f0
    ps_mr f9, f0
    ps_mr f10, f0
    ps_mr f11, f0
    ps_mr f12, f0
    ps_mr f13, f0
    ps_mr f14, f0
    ps_mr f15, f0
    ps_mr f16, f0
    ps_mr f17, f0
    ps_mr f18, f0
    ps_mr f19, f0
    ps_mr f20, f0
    ps_mr f21, f0
    ps_mr f22, f0
    ps_mr f23, f0
    ps_mr f24, f0
    ps_mr f25, f0
    ps_mr f26, f0
    ps_mr f27, f0
    ps_mr f28, f0
    ps_mr f29, f0
    ps_mr f30, f0
    ps_mr f31, f0

    no_ps:
        lfd f0, ZeroF
        fmr f1, f0
        fmr f2, f0
        fmr f3, f0
        fmr f4, f0
        fmr f5, f0
        fmr f6, f0
        fmr f7, f0
        fmr f8, f0
        fmr f9, f0
        fmr f10, f0
        fmr f11, f0
        fmr f12, f0
        fmr f13, f0
        fmr f14, f0
        fmr f15, f0
        fmr f16, f0
        fmr f17, f0
        fmr f18, f0
        fmr f19, f0
        fmr f20, f0
        fmr f21, f0
        fmr f22, f0
        fmr f23, f0
        fmr f24, f0
        fmr f25, f0
        fmr f26, f0
        fmr f27, f0
        fmr f28, f0
        fmr f29, f0
        fmr f30, f0
        fmr f31, f0
        mtfsf 255, f0
        blr
}

void __OSGetIOSRev(OSIOSRev* rev) {
    u32 iosVer;
    u32 iosBuild;

    iosBuild = *(u32*)OSPhysicalToUncached(0x3144);
    iosVer = *(u32*)OSPhysicalToUncached(0x3140);

    rev->idHi = (iosVer >> 24) & 0xFF;
    rev->idLo = (iosVer >> 16) & 0xFF;
    rev->verMajor = (iosVer >> 8) & 0xFF;
    rev->verMinor = iosVer & 0xFF;
    rev->buildMon = (u8)(((iosBuild >> 20) & 0xF) * 10 + ((iosBuild >> 16) & 0xF));
    rev->buildDay = (u8)(((iosBuild >> 12) & 0xF) * 10 + ((iosBuild >> 8) & 0xF));
    rev->buildYear = (u16)(((iosBuild >> 4) & 0xF) * 10 + (iosBuild & 0xF) + 2000);
}

u32 OSGetConsoleType(void) {
    u32 hwRev;
    u32 gddrSize;

    OSBootInfo* info = BootInfo;

    if (info == NULL || info->consoleType == 0) {
        return 0x10000002;
    }

    hwRev = *(u32*)0x80003138;

    if ((__OSDeviceCode & 0x8000) != 0) {
        switch (__OSDeviceCode & ~0x8000) {
        case 2:
        case 3:
        case 0x203:
            switch (hwRev) {
            case 0:
                return 0x10;
            case 1:
                return 0x11;
            case 2:
                return 0x12;
            case 0x10:
                return 0x20;
            case 0x11:
                return 0x21;
            }
            if (hwRev > 0x11) {
                return 0x21;
            }

        case 0x201:
        case 0x202:
            switch (hwRev) {
            case 0:
                return 0x10000010;
            case 1:
                return 0x10000011;
            case 2:
                return 0x10000012;
            case 0x10:
                return 0x10000020;
            case 0x11:
                return 0x10000021;
            }
            if (hwRev > 0x11) {
                return 0x10000021;
            }

        case 0x300:
            return 0x100;
        }
    }

    gddrSize = OSGetPhysicalMem2Size();

    switch (hwRev) {
    case 0:
        return gddrSize == 0x4000000 ? 0x10 : 0x10000010;
    case 1:
        return gddrSize == 0x4000000 ? 0x11 : 0x10000011;
    case 2:
        return gddrSize == 0x4000000 ? 0x12 : 0x10000012;
    case 0x10:
        return gddrSize == 0x4000000 ? 0x20 : 0x10000020;
    case 0x11:
        return gddrSize == 0x4000000 ? 0x21 : 0x10000021;
    }

    if (hwRev > 0x11) {
        return gddrSize == 0x4000000 ? 0x21 : 0x10000021;
    }

    return BootInfo->consoleType;
}

#define IsMEM1Region(addr) (((u32)(addr) & 0x30000000) == 0)
#define IsMEM2Region(addr) (((u32)(addr) & 0x30000000) == 0x10000000)

// I tried making these inlined functions, but the compiler just wouldn't inline them
#define OSIsRestart() ((OSGetResetCode() >> 31) != 0)
#define ClearMem(addr, clearSize)                                  \
    do {                                                           \
        void* _addr;                                               \
        size = (clearSize);                                        \
        _addr = (addr);                                            \
        if (size > 0x40000) {                                      \
            flushAddr = (void*)((u32)_addr + (size - 0x40000));    \
        } else {                                                   \
            flushAddr = _addr;                                     \
        }                                                          \
        DCZeroRange(_addr, size);                                  \
        DCFlushRange(flushAddr, 0x40000);                          \
    } while (0)

#pragma dont_inline on
void ClearArena(void) {
    void* flushAddr;
    u32 size;

    if (!OSIsRestart()) {
        ClearMem(OSGetArenaLo(), (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
    } else if (__OSRebootParams.regionStart == NULL || !IsMEM1Region(__OSRebootParams.regionStart)) {
        ClearMem(OSGetArenaLo(), (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
    } else if ((u32)OSGetArenaLo() < (u32)__OSRebootParams.regionStart) {
        if ((u32)OSGetArenaHi() <= (u32)__OSRebootParams.regionStart) {
            ClearMem(OSGetArenaLo(), (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
        } else {
            ClearMem(OSGetArenaLo(), (u32)__OSRebootParams.regionStart - (u32)OSGetArenaLo());

            if ((u32)OSGetArenaHi() > (u32)__OSRebootParams.regionEnd) {
                ClearMem(__OSRebootParams.regionEnd,
                         (u32)OSGetArenaHi() - (u32)__OSRebootParams.regionEnd);
            }
        }
    }
}

void ClearMEM2Arena(void) {
    void* flushAddr;
    u32 size;

    if (!OSIsRestart()) {
        ClearMem(OSGetMEM2ArenaLo(), (u32)OSGetMEM2ArenaHi() - (u32)OSGetMEM2ArenaLo());
    } else if (__OSRebootParams.regionStart == NULL || !IsMEM2Region(__OSRebootParams.regionStart)) {
        ClearMem(OSGetMEM2ArenaLo(), (u32)OSGetMEM2ArenaHi() - (u32)OSGetMEM2ArenaLo());
    } else if ((u32)OSGetMEM2ArenaLo() < (u32)__OSRebootParams.regionStart) {
        if ((u32)OSGetMEM2ArenaHi() <= (u32)__OSRebootParams.regionStart) {
            ClearMem(OSGetMEM2ArenaLo(), (u32)OSGetMEM2ArenaHi() - (u32)OSGetMEM2ArenaLo());
        } else {
            ClearMem(OSGetMEM2ArenaLo(), (u32)__OSRebootParams.regionStart - (u32)OSGetMEM2ArenaLo());

            if ((u32)OSGetMEM2ArenaHi() > (u32)__OSRebootParams.regionEnd) {
                ClearMem(__OSRebootParams.regionEnd,
                         (u32)OSGetMEM2ArenaHi() - (u32)__OSRebootParams.regionEnd);
            }
        }
    }
}
#pragma dont_inline reset

static void InquiryCallback(s32 result, DVDCommandBlock* block) {
    (void)result;

    switch (block->state) {
        case 0:
            *(u16*)OSPhysicalToCached(0x30E6) = (u16)(0x8000 | DriveInfo.deviceCode);
            return;
        default:
            *(u16*)OSPhysicalToCached(0x30E6) = 1;
            return;
    }
}

void ReportOSInfo(void) {
    u32 consoleType;
    u32 sysMemSize;
    OSIOSRev ios;

    OSReport("\nRevolution OS\n");
    OSReport("Kernel built : %s %s\n", "Aug 23 2010", "17:33:06");
    OSReport("Console Type : ");

    consoleType = OSGetConsoleType();

    switch (consoleType & 0xF0000000) {
    case 0:
        switch (consoleType) {
        case 0x11:
            OSReport("Pre-production board 1\n");
            break;
        case 0x12:
            OSReport("Pre-production board 2-1\n");
            break;
        case 0x20:
            OSReport("Pre-production board 2-2\n");
            break;
        case 0x100:
            OSReport("RVA 1\n");
            break;
        default:
            OSReport("Retail %d\n", consoleType);
            break;
        }
        break;

    case 0x10000000:
        switch (consoleType) {
        case 0x10000021:
            OSReport("NDEV 2.1\n");
            break;
        case 0x10000020:
            OSReport("NDEV 2.0\n");
            break;
        case 0x10000012:
            OSReport("NDEV 1.2\n");
            break;
        case 0x10000011:
            OSReport("NDEV 1.1\n");
            break;
        case 0x10000010:
            OSReport("NDEV 1.0\n");
            break;
        case 0x10000008:
            OSReport("Revolution Emulator\n");
            break;
        default:
            OSReport("Emulation platform (%08x)\n", consoleType);
            break;
        }
        break;

    case 0x20000000:
        OSReport("TDEV-based emulation HW%d\n", (consoleType & ~0xF0000000) - 3);
        break;

    default:
        OSReport("%08x\n", consoleType);
        break;
    }

    __OSGetIOSRev(&ios);
    OSReport("Firmware     : %d.%d.%d ", ios.idLo, ios.verMajor, ios.verMinor);
    OSReport("(%d/%d/%d)\n", ios.buildMon, ios.buildDay, ios.buildYear);

    sysMemSize = OSGetConsoleSimulatedMem1Size() + OSGetConsoleSimulatedMem2Size();
    OSReport("Memory %d MB\n", sysMemSize / (1024 * 1024));
    OSReport("MEM1 Arena : 0x%x - 0x%x\n", OSGetMEM1ArenaLo(), OSGetMEM1ArenaHi());
    OSReport("MEM2 Arena : 0x%x - 0x%x\n", OSGetMEM2ArenaLo(), OSGetMEM2ArenaHi());
}

static void CheckFirmware(void) {
    OSIOSRev iosRev;
    GXColor bg = { 0x00, 0x00, 0xFF, 0x00 };
    GXColor fg = { 0xFF, 0xFF, 0xFF, 0x00 };
    u32 firmware;

    __OSGetIOSRev((OSIOSRev*)&iosRev);
    firmware = (*(u32*)OSPhysicalToUncached(0x3140) & 0xFFFFFF);

    if (iosRev.idLo != (*(u32*)OSPhysicalToCached(0x3188) >> 16) ||
        (iosRev.idLo == (*(u32*)OSPhysicalToCached(0x3188) >> 16) &&
         firmware < *(u32*)OSPhysicalToCached(0x3188))) {
        OSReport("OS ERROR: This firmware is an improper version for this SDK. Please use a correct Firmware.\n");
        OSFatal(fg, bg, "\n\nERROR #002\nAn error has occurred.\nPress the Eject Button, remove the\nGame Disc, and turn off the power to \nthe console. \nPlease read the Wii Operations Manual \nfor further instructions.\n");
        OSPanic(__FILE__, 0x4DB, "Failed to run app");
    }
}

void OSInit(void) {
    void* bi2StartAddr;
    void* arenaLo;
    void* roundArenaLo;
    void* arenaHi = (void*)0x81730000;
    OSIOSRev ios;

    roundArenaLo = (void*)OSRoundUp32B(__ArenaLo);

    if (AreWeInitialized != FALSE) {
        return;
    }

    AreWeInitialized = TRUE;
    __OSStartTime = __OSGetSystemTime();
    OSDisableInterrupts();
    __OSGetExecParams(&__OSRebootParams);

    PPCMtmmcr0(0);
    PPCMtmmcr1(0);
    PPCMtpmc1(0);
    PPCMtpmc2(0);
    PPCMtpmc3(0);
    PPCMtpmc4(0);
    PPCMthid4(0x83900000);
    PPCDisableSpeculation();
    PPCSetFpNonIEEEMode();

    BootInfo = (OSBootInfo*)OSPhysicalToCached(0);
    BI2DebugFlag = NULL;
    __DVDLongFileNameFlag = 0;

    bi2StartAddr = *(void**)OSPhysicalToCached(0xF4);
    if (bi2StartAddr != NULL) {
        BI2DebugFlag = (u32*)((u32)bi2StartAddr + 0xC);
        __PADSpec = *(u32*)((u32)bi2StartAddr + 0x24);
        *(u8*)OSPhysicalToCached(0x30E8) = (u8)*BI2DebugFlag;
        *(u8*)OSPhysicalToCached(0x30E9) = (u8)__PADSpec;
    } else if (((OSBootInfo*)OSPhysicalToCached(0))->arenaHi != NULL) {
        BI2DebugFlagHolder = (u32)*(u8*)OSPhysicalToCached(0x30E8);
        BI2DebugFlag = &BI2DebugFlagHolder;
        __PADSpec = *(u8*)OSPhysicalToCached(0x30E9);
    }

    __DVDLongFileNameFlag = 1;

    arenaLo = *(void**)OSPhysicalToCached(0x310C);
    if (arenaLo == NULL) {
        if (((u32)roundArenaLo & 0x30000000) == 0) {
            arenaLo = BootInfo->arenaLo;
            if (arenaLo == NULL) {
                arenaLo = roundArenaLo;
            }
            if (BootInfo->arenaLo == NULL && BI2DebugFlag != NULL && *BI2DebugFlag < 2) {
                arenaLo = (void*)OSRoundUp32B(_stack_addr);
            }
        } else {
            arenaLo = OSPhysicalToCached(0x4000);
        }
    }
    OSSetMEM1ArenaLo(arenaLo);

    {
        void* mem = *(void**)OSPhysicalToCached(0x3110);
        if (mem == NULL) {
            void* bootArenaHi = BootInfo->arenaHi;
            arenaHi = !bootArenaHi ? arenaHi : bootArenaHi;
            mem = arenaHi;
        }
        OSSetMEM1ArenaHi(mem);
    }

    arenaLo = *(void**)OSPhysicalToCached(0x3124);
    if (arenaLo != NULL) {
        if (((u32)roundArenaLo & 0x30000000) == 0x10000000) {
            arenaLo = roundArenaLo;
            if (BI2DebugFlag != NULL && *BI2DebugFlag < 2) {
                arenaLo = (void*)OSRoundUp32B(_stack_addr);
            }
        } else if ((u32)arenaLo >= 0x90000000 && (u32)arenaLo < 0x90000800) {
            arenaLo = (void*)0x90000800;
        }
        OSSetMEM2ArenaLo(arenaLo);
    }

    arenaHi = *(void**)OSPhysicalToCached(0x3128);
    if (arenaHi != NULL) {
        OSSetMEM2ArenaHi(arenaHi);
    }

    __OSInitIPCBuffer();
    OSExceptionInit();
    __OSInitSystemCall();
    __OSInitAlarm();
    __OSModuleInit();
    __OSInterruptInit();
    __OSContextInit();
    __OSCacheInit();
    EXIInit();
    SIInit();
    __OSInitSram();
    __OSThreadInit();
    __OSInitAudioSystem();
    PPCMthid2(PPCMfhid2() & 0xBFFFFFFF);

    if (!__OSInIPL) {
        __OSInitMemoryProtection();
    }

    ReportOSInfo();
    OSReport("%s\n", __OSVersion);

    if (BI2DebugFlag != NULL && *BI2DebugFlag >= 2) {
        EnableMetroTRKInterrupts();
    }

    if (!__OSInNandBoot && !__OSInReboot) {
        ClearArena();
        ClearMEM2Arena();
    }

    OSEnableInterrupts();
    IPCCltInit();

    if (!__OSInNandBoot && !__OSInReboot) {
        __OSInitSTM();
        SCInit();
        while (SCCheckStatus() == 1) {
        }
        __OSInitNet();
    }

    if (!__OSInIPL) {
        switch (*(u8*)OSPhysicalToCached(0x315C)) {
        case 0x80:
            break;
        case 0x81:
            OSReport("OS ERROR: boot program is not for RVL target. Please use correct boot program.\n");
            OSPanic(__FILE__, 0x488, "Failed to run app");
            break;
        }

        switch (*(u8*)OSPhysicalToCached(0x315D)) {
        case 0x80:
            break;
        case 0x81:
            OSReport("OS ERROR: apploader[D].img is not for RVL target. Please use correct apploader[D].img.\n");
            OSPanic(__FILE__, 0x49A, "Failed to run app");
            break;
        }

        CheckFirmware();
        DVDInit();

        if (__OSIsGcam) {
            __OSDeviceCode = (u16)(0x8000 | 0x1000);
        } else if (__OSDeviceCode == 0) {
            DCInvalidateRange(&DriveInfo, sizeof(DriveInfo));
            DVDInquiryAsync(&DriveBlock, &DriveInfo, InquiryCallback);
        }

        if (OSGetAppType() == 0x80 && !__OSInReboot) {
            if (!__DVDCheckDevice()) {
                OSReturnToMenu();
            }
        }
    }

    if (!__OSInIPL && !__OSInNandBoot) {
        __OSInitPlayTime();
    }

    if (!__OSInIPL && !__OSInNandBoot && !__OSInReboot) {
        __OSStartPlayRecord();
    }
}

void __OSEVStart(void);
void __OSEVEnd(void);
void __OSEVSetNumber(void);
void __OSDBINTSTART(void);
void __OSDBINTEND(void);
void __OSDBJUMPSTART(void);
void __OSDBJUMPEND(void);
void __DBVECTOR(void);

static u32 __OSExceptionLocations[] = {
    0x00000100, 0x00000200, 0x00000300, 0x00000400, 0x00000500,
    0x00000600, 0x00000700, 0x00000800, 0x00000900, 0x00000C00,
    0x00000D00, 0x00000F00, 0x00001300, 0x00001400, 0x00001700,
};

void OSExceptionInit(void) {
    u8 exception;
    u32* pInst;
    u32 inst;
    void* vectorCode;
    u32 vectorSize;
    void* dst;
    u32* code;
    int j;

    pInst = (u32*)__OSEVSetNumber;
    inst = *pInst;

    vectorCode = __OSEVStart;
    vectorSize = (u32)__OSEVEnd - (u32)__OSEVStart;

    if (*(u32*)OSPhysicalToCached(0x60) == 0) {
        memcpy(OSPhysicalToCached(0x60), __OSDBINTSTART,
               (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
        DCFlushRangeNoSync(OSPhysicalToCached(0x60),
                           (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
        __sync();
        ICInvalidateRange(OSPhysicalToCached(0x60),
                          (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
    }

    for (exception = 0; exception < 15; exception++) {
        if (BI2DebugFlag != NULL && *BI2DebugFlag >= 2) {
            continue;
        }

        *pInst = inst | exception;

        code = (u32*)__DBVECTOR;
        for (j = 0; j < (u32)__OSDBJUMPEND - (u32)__OSDBJUMPSTART;
             j += sizeof(u32), code++) {
            *code = 0x60000000;
        }

        dst = OSPhysicalToCached(__OSExceptionLocations[exception]);
        memcpy(dst, vectorCode, vectorSize);
        DCFlushRangeNoSync(dst, vectorSize);
        __sync();
        ICInvalidateRange(dst, vectorSize);
    }

    OSExceptionTable = (OSExceptionHandler*)OSPhysicalToCached(0x3000);
    for (exception = 0; exception < 15; exception++) {
        OSExceptionTable[exception] = OSDefaultExceptionHandler;
    }

    *pInst = inst;
}

asm void __OSDBIntegrator(void) {
    entry __OSDBINTSTART
    li r5, 0x40
    mfspr r3, LR
    stw r3, 0xC(r5)
    lwz r3, 0x8(r5)
    oris r3, r3, 0x8000
    mtspr LR, r3
    li r3, 0x30
    mtmsr r3
    blr
    entry __OSDBINTEND
}

asm void __OSDBJump(void) {
    nofralloc

    entry __OSDBJUMPSTART
    bla 0x60
    entry __OSDBJUMPEND
}

OSExceptionHandler __OSSetExceptionHandler(u8 type, OSExceptionHandler handler) {
    OSExceptionHandler old;

    old = OSExceptionTable[type & 0xFF];
    OSExceptionTable[type & 0xFF] = handler;
    return old;
}

OSExceptionHandler __OSGetExceptionHandler(u8 type) {
    return OSExceptionTable[type & 0xFF];
}

asm void OSExceptionVector(void) {
    nofralloc

    entry __OSEVStart
    mtsprg 0, r4
    lwz r4, 0xc0(r0)
    stw r3, 0xc(r4)
    mfsprg r3, 0
    stw r3, 0x10(r4)
    stw r5, 0x14(r4)
    lhz r3, 0x1a2(r4)
    ori r3, r3, 0x2
    sth r3, 0x1a2(r4)
    mfcr r3
    stw r3, 0x80(r4)
    mflr r3
    stw r3, 0x84(r4)
    mfctr r3
    stw r3, 0x88(r4)
    mfxer r3
    stw r3, 0x8c(r4)
    mfsrr0 r3
    stw r3, 0x198(r4)
    mfsrr1 r3
    stw r3, 0x19c(r4)
    mr r5, r3
    entry __DBVECTOR
    nop
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    entry __OSEVSetNumber
    li r3, 0x0
    lwz r4, 0xd4(r0)
    rlwinm. r5, r5, 0, 30, 30
    bne recover
    lis r5, OSDefaultExceptionHandler@ha
    addi r5, r5, OSDefaultExceptionHandler@l
    mtsrr0 r5
    rfi

    recover:
        clrlslwi r5, r3, 24, 2
        lwz r5, 0x3000(r5)
        mtsrr0 r5
        rfi
        entry __OSEVEnd
        nop
}

asm void OSDefaultExceptionHandler(u8 type, OSContext* ctx) {
    nofralloc

    stw r0, 0x0(r4)
    stw r1, 0x4(r4)
    stw r2, 0x8(r4)
    stmw r6, 0x18(r4)
    mfspr r0, GQR1
    stw r0, 0x1a8(r4)
    mfspr r0, GQR2
    stw r0, 0x1ac(r4)
    mfspr r0, GQR3
    stw r0, 0x1b0(r4)
    mfspr r0, GQR4
    stw r0, 0x1b4(r4)
    mfspr r0, GQR5
    stw r0, 0x1b8(r4)
    mfspr r0, GQR6
    stw r0, 0x1bc(r4)
    mfspr r0, GQR7
    stw r0, 0x1c0(r4)
    mfdsisr r5
    mfdar r6
    stwu r1, -0x8(r1)
    b __OSUnhandledException
}

void __OSPSInit(void) {
    PPCMthid2(PPCMfhid2() | 0xA0000000);
    ICFlashInvalidate();
    __sync();
    OSInitFastCast();
}

u32 __OSGetDIConfig(void) {
    return __DIRegs[9] & 0xFF;
}

void OSRegisterVersion(const char* id) {
    OSReport("%s\n", id);
}

const char* OSGetAppGamename(void) {
    const char* appNameSrc = (char*)OSPhysicalToCached(0x3194);

    static const char* FallbackGamename = "HAEA";

    if (__OSInIPL) {
        appNameSrc = FallbackGamename;
    } else if (*appNameSrc < '0' || ('9' < *appNameSrc && *appNameSrc < 'A') || 'Z' < *appNameSrc) {
        appNameSrc = (char*)OSPhysicalToCached(0x3180);
    }

    GameNameBuffer[0] = *appNameSrc++;
    GameNameBuffer[1] = *appNameSrc++;
    GameNameBuffer[2] = *appNameSrc++;
    GameNameBuffer[3] = *appNameSrc;
    GameNameBuffer[4] = '\0';
    return GameNameBuffer;
}

const u8 OSGetAppType(void) {
    if (__OSInIPL) {
        return 0x40;
    }

    return *(u8*)OSPhysicalToCached(0x3184);
}
