#include <rvl/os.h>
#include <rvl/dvd.h>
#include <rvl/esp.h>
#include <rvl/ipc.h>
#include <rvl/FS/fs.h>

#include <cstdio>
#include <cstring>

// extern
extern size_t wcslen(const wchar_t *);

extern volatile u32 BOOT_REGION_START AT_ADDRESS(0x812FDFF0);
extern volatile u32 BOOT_REGION_END AT_ADDRESS(0x812FDFEC);
extern volatile u8 g_unk_800030E2 AT_ADDRESS(0x800030E2);

DVDDiskID id;

static volatile BOOL OSPrepared;
BOOL __OSInReboot;
u32 __OSNextPartitionType = 0;

char OSExecFormatHex[] = "%016llx";
char OSExecFormatDec[8] = "%d";

int PackArgs(void* addr, s32 argc, char** argv) {
    s32 numArgs;
    char* bootInfo2;
    char* ptr;
    char** list;
    u32 i;

    bootInfo2 = (char*)addr;
    memset(bootInfo2, 0, 0x2000);

    if (argc == 0) {
        *(u32*)(bootInfo2 + 8) = 0;
    } else {
        numArgs = argc;
        ptr = bootInfo2 + 0x2000;
        while (--argc >= 0) {
            ptr -= strlen(argv[argc]) + 1;
            strcpy(ptr, argv[argc]);
            argv[argc] = (char*)(ptr - bootInfo2);
        }

        ptr = bootInfo2 + ((ptr - bootInfo2) & ~0x3);
        ptr -= ((numArgs + 1) * 4);
        list = (char**)ptr;

        for (i = 0; i < numArgs + 1; i++) {
            list[i] = argv[i];
        }

        ptr -= 4;
        *(u32*)ptr = numArgs;

        ASSERTMSGLINE(401, ptr - bootInfo2 >= 0x1000U, "OSExec: Argument list is too long");

        *(u32*)(bootInfo2 + 8) = (ptr - bootInfo2);
    }

    return 1;
}

BOOL Utf16ToArg(char* dstArg, u16* srcName) {
    char* srcPtr, *dstPtr;
    u8 i, mask, shift;

    if (srcName != 0) {
        srcPtr = (char*)srcName;
        dstPtr = dstArg;

        while (*srcPtr || *(srcPtr + 1)) {
            for (i = 0; i < 4; i++) {
                mask = (u8)((i & 0x1) ? 0xF : 0xF0);
                shift = (u8)((i & 0x1) ? 0 : 4);

                if (0 <= ((*srcPtr & mask) >> shift) && ((*srcPtr & mask) >> shift) < 0xA) {
                    *dstPtr = (char)(((*srcPtr & mask) >> shift) + 0x30);
                }
                else if(0xA <= ((*srcPtr & mask) >> shift) && ((*srcPtr & mask) >> shift) < 0x10) {
                    *dstPtr = (char)(((*srcPtr & mask) >> shift) + 0x57);
                }
                else {
                    return FALSE;
                }

                dstPtr++;

                if (i & 1) {
                    srcPtr++;
                }
            }
        }

        *dstPtr++ = 0;
        return TRUE;
    }

    return FALSE;
}

BOOL PackInstallerArgs(void* addr, s32 argc, char* argv[]) {
    s32 numArgs;
    char* bootInfo2;
    char* ptr;
    char** list;
    u32 i;

    bootInfo2 = (char*)addr;
    memset(bootInfo2, 0, 0x2000);

    if (argc == 0) {
        *(u32*)(bootInfo2 + 8) = 0;
    } else {
        numArgs = argc;
        ptr = bootInfo2 + 0x2000;

        while (--argc >= 0) {
            if (argc < 2 || (argc % 2)) {
                ptr -= strlen(argv[argc]) + 1;
                strcpy(ptr, argv[argc]);
                argv[argc] = (char*)(ptr - bootInfo2);
            } else {
                char* arg = argv[argc];
                ptr -= (wcslen((u16*)arg) * 4 + 1);
                Utf16ToArg(ptr, (u16*)arg);
                argv[argc] = (char*)(ptr - bootInfo2);
            }
        }

        ptr = bootInfo2 + ((ptr - bootInfo2) & ~0x3);
        ptr -= ((numArgs + 1) * 4);
        list = (char**)ptr;

        for (i = 0; i < numArgs + 1; i++) {
            list[i] = argv[i];
        }

        ptr -= 4;
        *(u32*)ptr = numArgs;

        ASSERTMSGLINE(524, ptr - bootInfo2 >= 0x1000U, "OSExec: Argument list is too long");

        *(u32*)(bootInfo2 + 8) = (ptr - bootInfo2);
    }

    return TRUE;
}

#ifdef __GEKKO__
asm void Run(__REGISTER void* entryPoint) {
    fralloc

    bl ICFlashInvalidate
    sync
    isync
    mtctr entryPoint
    bctr

    frfree
    blr
}
#endif

static void StartDol(const OSExecParams* params, void* entry) {
    OSExecParams* paramsWork = OSAllocFromMEM1ArenaLo(sizeof(OSExecParams), 1);

    memcpy(paramsWork, params, sizeof(OSExecParams));
    OS_DOL_EXEC_PARAMS = paramsWork;
    PI_HW_REGS[9] = 7;

    OSDisableInterrupts();
    Run(entry);
}

static void ReadDisc(void* addr, s32 length, s32 offset) {
    DVDCommandBlock block;

    DVDReadAbsAsyncPrio(&block, addr, length, offset, NULL, 0);

    while (DVDGetCommandBlockStatus(&block)) {
        if (DVDGetCommandBlockStatus(&block) > 2 || DVDGetCommandBlockStatus(&block) < 0) {
            __OSReturnToMenuForError();
        }
    }
}

static void Callback(s32, DVDCommandBlock*) {
    OSPrepared = TRUE;
}

static int IsStreamEnabled() {
    if (DVDGetCurrentDiskID()->strmEnable) {
        return TRUE;
    }

    return FALSE;
}

void __OSGetExecParams(OSExecParams* params) {
    if (0x80000000 <= (u32)OS_DOL_EXEC_PARAMS) {
        memcpy(params, OS_DOL_EXEC_PARAMS, sizeof(OSExecParams));
    } else {
        params->valid = FALSE;
    }
}

static void __OSSetExecParams(const OSExecParams* params, OSExecParams* addr) {
    memcpy(addr, params, sizeof(OSExecParams));
    OS_DOL_EXEC_PARAMS = addr;
}

static void StopStreaming() {
    DVDCommandBlock block;

    if (!__OSIsGcam && IsStreamEnabled()) {
        AISetStreamVolLeft(0);
        AISetStreamVolRight(0);
        DVDCancelStreamAsync(&block, NULL);


        while (DVDGetCommandBlockStatus(&block)) {
            if (!DVDCheckDisk()) {
                __OSDoHotReset(0);
            }
        }

        AISetStreamPlayState(0);
    }
}

static int GetApploaderPosition(void) {
    static s32 apploaderPosition;

    if (apploaderPosition != 0) {
        return apploaderPosition;
    }

    if (OS_APPLOADER_OFFSET != 0) {
        u32* tgcHeader;
        s32 apploaderOffsetInTGC;

        tgcHeader = OSAllocFromMEM1ArenaLo(0x40, DOLPHIN_ALIGNMENT);
        ReadDisc(tgcHeader, 0x40, (s32)OS_APPLOADER_OFFSET >> 2);
        apploaderOffsetInTGC = tgcHeader[14];
        ASSERTMSGLINE(727, apploaderOffsetInTGC != 0, "OSExec() or OSResetSystem(): Wrong apploader offset. Maybe converted by an\nolder version of gcm2tgc. Use gcm2tgc v.1.20 or later.");

        apploaderPosition = ((s32)(OS_APPLOADER_OFFSET + apploaderOffsetInTGC)) >> 2;
    } else {
        apploaderPosition = 0x910;
    }

    return apploaderPosition;
}

typedef struct {
    char date[16];
    u32 entry;
    u32 size;
    u32 rebootSize;
    u32 reserved2;
} AppLoaderStruct;

static AppLoaderStruct* LoadApploader() {
    AppLoaderStruct* header;

    header = (AppLoaderStruct*)OSAllocFromMEM1ArenaLo(sizeof(AppLoaderStruct), DOLPHIN_ALIGNMENT);
    ReadDisc(header, sizeof(AppLoaderStruct), GetApploaderPosition());
    ASSERTMSGLINE(758, header->rebootSize != 0, "OSResetSystem(): old apploader");

    ReadDisc((void*)0x81200000, OSRoundUp32B(header->size), GetApploaderPosition() + 0x8);
    ICInvalidateRange((void*)0x81200000, OSRoundUp32B(header->size));
    return header;
}

static void* LoadDol(const OSExecParams* params, AppLoaderCallback getInterface) {
    appInitCallback appInit;
    appGetNextCallback appGetNext;
    appGetEntryCallback appGetEntry;
    void* addr;
    u32 length;
    u32 offset;
    OSExecParams* paramsWork;

    getInterface(&appInit, &appGetNext, &appGetEntry);
    paramsWork = (OSExecParams*)OSAllocFromMEM1ArenaLo(sizeof(OSExecParams), 1);
    memcpy(paramsWork, params, sizeof(OSExecParams));
    OS_DOL_EXEC_PARAMS = paramsWork;
    appInit((void(*)(char*))OSReport);
    OSSetArenaLo(paramsWork);

    while (appGetNext(&addr, &length, &offset) != 0) {
        ReadDisc(addr, length, offset >> __DVDLayoutFormat);
    }

    return appGetEntry();
}

static BOOL IsNewApploader(AppLoaderStruct* header) {
    if (strncmp(header->date, "2004/02/01", 10) > 0) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static volatile u32 DVDLowIntType;

void callback(u32 param_0) {
    DVDLowIntType = param_0;
}

static inline void CheckDVDLowIntType(register int param_0) {
    (void)param_0;
    asm {
        dc.l 0x2c000002
        dc.l 0x41820020
        dc.l 0x40800010
        dc.l 0x2c000001
        dc.l 0x4080004c
        dc.l 0x48000038
        dc.l 0x2c000010
        dc.l 0x4182001c
        dc.l 0x4800002c
    }
    OSReport("\nDisc error occurred!\n");
    __OSReturnToMenuForError();
    asm {
        dc.l 0x48000028
    }
    OSReport("\nTimeout error occurred!\n");
    __OSReturnToMenuForError();
    asm {
        dc.l 0x48000014
    }
    OSReport("\nUnexpected error occurred!\n");
    __OSReturnToMenuForError();
}

void __OSLaunchNextFirmware(void) {
    ESTicketView* ticket;
    ESTicketView* sp30;
    u32 ticketCnt = 1;
    int rc = -1;
    u32 MEM2Size;
    DVDPartitionInfo* partitionInfo;
    DVDGameTOC* gameTOC;
    DVDPartitionInfo* var_r30;
    ESSysVersion version = 0x100000003;
    u32 tmd = 0;
    u8 i;
    DVDPartitionInfo* var_r28;
    ESTitleMeta* meta;
    u32 MEM2End;

    gameTOC = OSAllocFromMEM1ArenaLo(0x20, 0x20);
    partitionInfo = OSAllocFromMEM1ArenaLo(0x800, 0x20);
    meta = OSAllocFromMEM1ArenaLo(0x4A00, 0x40);
    ticket = OSAllocFromMEM1ArenaLo(0xE0, 0x20);

    if (__OSNextPartitionType == *(u32*)0x80003194 && *(u32*)OSPhysicalToCached(0x3198) != 0) {
        rc = ESP_InitLib();
        if (!rc) {
            rc = ESP_DiGetTicketView(NULL, ticket);
        }

        if (!rc) {
            rc = ESP_DiGetTmd(NULL, &tmd);
        }

        if (!rc) {
            rc = ESP_DiGetTmd(meta, &tmd);
        }

        ESP_CloseLib();

        if (OSPlayTimeIsLimited()) {
            __OSPlayTimeType type = OSPLAYTIME_PERMANENT;
            u32 playTime = -1;
            __OSGetPlayTime(ticket, &type, &playTime);
            if (playTime == 0) {
                __OSWriteExpiredFlag();
                __OSReturnToMenuForError();
            }
        }
    }

    
    if (!rc) {
        var_r30 = partitionInfo;
        var_r30->type = *(u32*)OSPhysicalToCached(0x3194);
        var_r30->gamePartition = (DVDGamePartition*)*(u32*)OSPhysicalToCached(0x3198);
    } else {
        DVDLowIntType = 0;
        DVDLowClosePartition(callback);
        while (DVDLowIntType == 0) {}

        CheckDVDLowIntType(DVDLowIntType);
        DVDLowIntType = 0;
        DVDLowUnencryptedRead(&gameTOC->numGamePartitions, 0x20, 0x10000, callback);
        while (DVDLowIntType == 0) {}

        CheckDVDLowIntType(DVDLowIntType);
        DVDLowIntType = 0;
        DVDLowUnencryptedRead(partitionInfo, 0x800, (u32)gameTOC->partitionInfos, callback);
        while (DVDLowIntType == 0) {}

        CheckDVDLowIntType(DVDLowIntType);

        var_r30 = NULL;
        var_r28 = partitionInfo;

        for (i = 0; i < ((volatile DVDGameTOC*)gameTOC)->numGamePartitions; i++) {
            if (var_r28->type == __OSNextPartitionType) {
                var_r30 = var_r28;
            }

            var_r28++;
        }

        if (var_r30 == 0) {
            gameTOC++;
            var_r28 = partitionInfo + 4;

            for (i = 0; i < ((volatile DVDGameTOC*)gameTOC)->numGamePartitions; i++) {
                if (var_r28->type == __OSNextPartitionType) {
                    var_r30 = var_r28;
                }

                var_r28++;
            }
        }

        if (var_r30 == 0) {
            OSReport("\nThe specified game doesn\'t exist in the disc\n");
            __OSReturnToMenuForError();
        }

        *(u32*)OSPhysicalToCached(0x3194) = var_r30->type;
        *(u32*)OSPhysicalToCached(0x3198) = (u32)var_r30->gamePartition;

        DVDLowIntType = 0;

        if (*(u8*)0x80003187 == 0x80) {
            DVDLowOpenPartitionWithTmdAndTicketView((u32)var_r30->gamePartition, ticket, tmd, meta, 0, 0, callback);
        } else {
            DVDLowOpenPartition((u32)var_r30->gamePartition, NULL, 0, NULL, meta, callback);
        }

        while (DVDLowIntType == 0) {}
        CheckDVDLowIntType(DVDLowIntType);
        DVDLowIntType = 0;
        DVDLowClosePartition(callback);
        
        while (DVDLowIntType == 0) {}
        CheckDVDLowIntType(DVDLowIntType);
    }

    version = meta->head.sysVersion;

    rc = ESP_InitLib();
    if (rc) {
        OSReport("\nOSExec(): Failed to exec %d in %d\n", rc, 1037);
        __OSHotResetForError();
    }

    rc = ESP_GetTicketViews(version, NULL, &ticketCnt);
    if (ticketCnt != 1 || rc) {
        OSReport("\nOSExec(): Failed to exec %d in %d\n", rc, 1046);
        __OSHotResetForError();
    }

    sp30 = OSAllocFromMEM1ArenaLo(OSRoundUp32B(ticketCnt * sizeof(ESTicketView)), 0x20);
    rc = ESP_GetTicketViews(version, sp30, &ticketCnt);
    if (rc) {
        OSReport("\nOSExec(): Failed to exec %d in %d\n", rc, 1055);
        __OSHotResetForError();
    }

    DVDLowFinalize();

    MEM2Size = *(u32*)OSPhysicalToCached(0x311C);
    MEM2End = *(u32*)OSPhysicalToCached(0x3120);
    DCStoreRange(OSPhysicalToCached(0x3100), 0x100);

    rc = ESP_LaunchTitle(version, sp30);
    if (rc) {
        OSReport("\nOSExec(): Failed to exec %d in %d\n", rc, 1071);
        __OSHotResetForError();
    }

    ESP_CloseLib();
    DCInvalidateRange(OSPhysicalToCached(0x3100), 0x100);

    if (MEM2Size < *(u32*)OSPhysicalToCached(0x311C)) {
        *(u32*)OSPhysicalToCached(0x3120) =
            MEM2Size - (*(u32*)OSPhysicalToCached(0x311C) - *(u32*)OSPhysicalToCached(0x3120));
        *(u32*)OSPhysicalToCached(0x3128) =
            MEM2Size - (*(u32*)OSPhysicalToCached(0x311C) - *(u32*)OSPhysicalToCached(0x3128));
        *(u32*)OSPhysicalToCached(0x3130) =
            MEM2Size - (*(u32*)OSPhysicalToCached(0x311C) - *(u32*)OSPhysicalToCached(0x3130));
        *(u32*)OSPhysicalToCached(0x3134) =
            MEM2Size - (*(u32*)OSPhysicalToCached(0x311C) - *(u32*)OSPhysicalToCached(0x3134));
        *(u32*)OSPhysicalToCached(0x311C) = MEM2Size;
    }

    if (MEM2End < *(u32*)OSPhysicalToCached(0x3120)) {
        __OSInitMemoryProtection();
    }

    __OSInitIPCBuffer();
    IPCReInit();
    IPCCltReInit();

    DVDLowInit();
    DVDLowIntType = 0;
    DVDLowReadDiskID(&id, callback);
    while (DVDLowIntType == 0) {}
    CheckDVDLowIntType(DVDLowIntType);
    DVDLowIntType = 0;

    if (*(u8*)0x80003187 == 0x80) {
        DVDLowOpenPartitionWithTmdAndTicketView((u32)var_r30->gamePartition, ticket, tmd, meta, 0, 0, callback);
    } else {
        DVDLowOpenPartition((u32)var_r30->gamePartition, NULL, 0, NULL, meta, callback);
    }

    while (DVDLowIntType == 0) {}

    CheckDVDLowIntType(DVDLowIntType);
}

char OSLaunchDiskString1[] = "OSLaunchDisk(): You can't call this API from DVD application.  \n";
char OSExecFileName[] = "OSExec.c";
char OSLaunchDiskString2[] = "OSLaunchDisk(): You must call DVDPrepareDisk before launching disc.\n";
char OSLaunchDiskString3[] = "OSLaunchDisk(): Specified id is different from one specified to DVDPrepareDisk.\n";
char OSLaunchDisklZero[] = "0000000000000000";

#define TITLE_ID ((((u64)1) << 32) | (2))

void __OSLaunchMenu(void) {
    u8 i;
    s32 rc;
    u32 ticketCnt = 1;
    ESTicketView* t;
    ESSysVersion version = 0x0000000100000003;

    OSSetArenaLo((void*)0x81280000);
    OSSetArenaHi((void*)0x812F0000);
    rc = ESP_InitLib();

    if (rc != 0) {
        return;
    }

    rc = ESP_GetTicketViews(TITLE_ID, NULL, &ticketCnt);

    if (ticketCnt != 1 || rc != 0) {
        return;
    }

    t = (ESTicketView*)OSAllocFromMEM1ArenaLo(OSRoundUp32B(sizeof(ESTicketView) * ticketCnt), 32);
    rc = ESP_GetTicketViews(TITLE_ID, t, &ticketCnt);

    if (rc != 0) {
        return;
    }

    rc = ESP_LaunchTitle(TITLE_ID, t);

    if (rc != 0) {
        return;
    }

    while (1) { 

    }
}

void __OSBootDolSimple(u32 doloffset, u32 restartCode, void* regionStart, void* regionEnd, BOOL argsUseDefault, s32 argc, char** argv) {
    OSExecParams* params;
    void* dolEntry;
    OSBootInfo* bootInfo;
    char* sp20;
    AppLoaderStruct* header;
    register int isNew;

    OSDisableInterrupts();

    if (__OSInReboot) {
        __OSNextPartitionType = *(u32*)0x80003194;
    }

    __OSRestoreCodeExecOnMEM1(0xBA2CF);

    params = (OSExecParams*)OSAllocFromMEM1ArenaLo(sizeof(OSExecParams), 1);
    params->valid = TRUE;
    params->restartCode = restartCode;
    params->regionStart = regionStart;
    params->regionEnd = regionEnd;
    params->argsUseDefault = argsUseDefault;

    if (!argsUseDefault) {
        params->argsAddr = OSAllocFromMEM1ArenaLo(0x2000, 1);

        if (__OSNextPartitionType == 2 && !__OSInReboot) {
            PackInstallerArgs(params->argsAddr, argc, argv);
        } else {
            PackArgs(params->argsAddr, argc, argv);
        }
    }

    DVDInit();
    DVDSetAutoInvalidation(TRUE);
    DVDResume();

    OSPrepared = FALSE;

    __DVDPrepareResetAsync(Callback);
    __OSMaskInterrupts(0xFFFFFFF0);
    __OSUnmaskInterrupts(0x10);
    OSEnableInterrupts();

    while (OSPrepared != TRUE) {}

    __OSLaunchNextFirmware();

    if (restartCode == 0xA0000000 && !__OSInReboot) {
        union {
            ESTitleId id;
            FSFileStats align;
            u8 pad[32];
        } titleID;
        int rc;

        rc = ESP_InitLib();
        if (rc) {
            return;
        }

        rc = ESP_GetTitleId(&titleID.id);
        if (rc) {
            return;
        }

        rc = ESP_CloseLib();
        if (rc) {
            return;
        }

        sp20 = (char*)params->argsAddr + (u32)argv[1];
        snprintf(sp20, 17, OSExecFormatHex, titleID.id);
    }

    header = LoadApploader();
    if (strncmp(header->date, "2004/02/01", 10) > 0) {
        asm { li isNew, 1 }
    } else {
        asm { li isNew, 0 }
    }
    if (isNew) {
        if (doloffset == 0xFFFFFFFF) {
            doloffset = GetApploaderPosition() + ((header->size + 0x20) >> 2);
        }

        params->bootDol = doloffset;
        dolEntry = LoadDol(params, (AppLoaderCallback)header->entry);
        asm {
            dc.l 0x3ca08000
            dc.l 0x7c7b1b78
            dc.l 0x80650000
            dc.l 0x38000080
            dc.l 0x90653180
            dc.l 0x3860001c
            dc.l 0x38800001
            dc.l 0x98053184
            bl OSAllocFromMEM1ArenaLo
            dc.l 0x7c7a1b78
            dc.l 0x7fc4f378
            dc.l 0x38a0001c
            bl memcpy
            dc.l 0x3c808000
            dc.l 0x3c60cc00
            dc.l 0x934430f0
            dc.l 0x38000007
            dc.l 0x90033024
            bl OSDisableInterrupts
            dc.l 0x7f63db78
            bl Run
        }
    } else {
        BOOT_REGION_START = (u32)regionStart;
        BOOT_REGION_END = (u32)regionEnd;
        g_unk_800030E2 = 1;

        ReadDisc((void*)0x81330000, OSRoundUp32B(header->rebootSize), GetApploaderPosition() + ((header->size + 0x20) >> 2));
        ICInvalidateRange((void*)0x81330000, OSRoundUp32B(header->rebootSize));
        OSDisableInterrupts();
        ICFlashInvalidate();
        Run((void*)0x81330000);
    }
}

void __OSBootDol(u32 doloffset, u32 restartCode, const char** argv) {
    char doloffInString[20];
    s32 argvlen;
    char** argvToPass;
    s32 i;
    void* saveStart;
    void* saveEnd;

    OSGetSaveRegion(&saveStart, &saveEnd);
    sprintf(doloffInString, OSExecFormatDec, doloffset);
    argvlen = 0;

    if (argv != 0) {
        while (argv[argvlen] != 0) {
            argvlen++;
        }
    }

    argvlen++;
    argvToPass = OSAllocFromMEM1ArenaLo((argvlen + 1) * 4, 1);
    *argvToPass = doloffInString;

    for (i = 1; i < argvlen; i++) {
        argvToPass[i] = (char*)argv[i - 1];
    }

    __OSBootDolSimple(-1, restartCode, saveStart, saveEnd, FALSE, argvlen, argvToPass);
}

static void ExecCommon(const char* dolfile, const char** argv) {
    DVDFileInfo fileInfo;
    u32 doloff;

    if ((s8)*dolfile == '\0') {
        doloff = 0;
    } else if (DVDOpen((char*)dolfile, &fileInfo)) {
        doloff = (u32)(fileInfo.offset & 0xFFFFFFFFULL);
    } else {
        OSReport("Warning: OSExec(): The specified file doesn't exist. \n");
        return;
    }

    __OSBootDol(doloff, 0xC0000000, argv);
}

static void OSExecv(const char* dolfile, const char** argv) {
    ASSERTMSGLINE(0, dolfile != 0, "OSExecv(): null pointer was specified for the dol file name.");
    ASSERTMSGLINE(0, argv != 0, "OSExecv(): null pointer was specified for argv.");

    OSDisableScheduler();
    __OSShutdownDevices(FALSE);
    OSEnableScheduler();
    OSSetArenaLo((void*)0x81280000);
    OSSetArenaHi((void*)0x812F0000);
    ExecCommon(dolfile, argv);
}

void OSExecl(const char* dolfile, const char* arg0, ...) {
    va_list vl;
    char* ptr;
    s32 i;
    char** argv;

    ASSERTMSGLINE(0, dolfile != 0, "OSExecl(): null pointer was specified for the dol file name.");

    __OSStopPlayRecord();
    __OSUnRegisterStateEvent();
    OSDisableScheduler();
    __OSShutdownDevices(6);
    OSEnableScheduler();
    OSSetArenaLo((void*)0x81280000);
    OSSetArenaHi((void*)0x812F0000);

    argv = OSAllocFromMEM1ArenaLo(4, 0x1000);
    va_start(vl, arg0);

    i = 0;
    ptr = (char*)arg0;
    goto setarg;

    do {
        ptr = va_arg(vl, char*);
setarg:
        argv[i++] = ptr;
    } while (ptr != 0);

    va_end(vl);
    ASSERTMSGLINE(0, i < 0x400U, "OSExecl(): Arguments too long");

    ExecCommon(dolfile, (const char**)argv);
}

char OSLaunchPartitionString1[] = "OSLaunchPartition(): You can't call this API from NAND application.  \n";
char OSLaunchPartitionString2[] = "OSLaunchPartition(): Specified title ID is not DISC application.  \n";
char OSLaunchPartitionString3[] = "/title/%08x/%08x";
char OSLaunchPartitionString4[] = "\nOSLaunchPartition(): Failed to get free i-nodes number\n";
char OSLaunchPartitionString5[] = "\nOSLaunchPartition(): There are not enough i-nodes to launch next partition\n";
char OSLaunchPartitionString6[0x38] = "\nOSLaunchPartition(): Failed to get nand status\n";
