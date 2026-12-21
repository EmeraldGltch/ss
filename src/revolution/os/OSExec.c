#include <rvl/os.h>
#include <rvl/dvd.h>
#include <rvl/nand.h>
#include <printf.h>

typedef void (*OSLowCallback)(u32 type);

extern OSExecParams* __OSExecParams;

extern u32 bootThisDol;

extern u32 __OSCurrentAppName;
extern u8 __OSCurrentAppType;
extern u8 __OSLaunchAppType;
extern u8 __OSNextAppType;

extern u32 __OSNandTitleLaunchCode;
extern u32 __OSNandTitleReturnCode;

extern u32 __OSNextPartitionId;
extern u32 __OSNextPartitionOffset;

static volatile BOOL Prepared;
BOOL __OSInReboot;
static vu32 sDVDLowIntType;
static u32 apploaderPosition;
u32 __OSNextPartitionType;

static DVDDiskID id;

#define OS_BOOT_APPLOADER_ADDR 0x81200000u
#define OS_BOOT_TRAILER_ADDR   0x81330000u
#define OS_BOOT_STATE_ADDR     0x80003100u
#define OS_PARTITION_TABLE     0x10000u
#define OS_ARGS_ARENA_SIZE     0x2000u
#define OS_APPLOADER_HDR_SIZE  0x20u
#define OS_TICKET_VIEW_SIZE    0xD8u

typedef struct OSApploaderHeader {
    char revision[0x10];
    u32 entry;
    u32 size;
    u32 trailerSize;
    u32 padding;
} OSApploaderHeader;

typedef void (*OSApploaderPrintf)(const char* format, ...);
typedef void (*OSApploaderInitPrintf)(OSApploaderPrintf printf);
typedef BOOL (*OSApploaderRead)(void** addr, u32* size, u32* offset);
typedef void* (*OSApploaderFinal)(void);
typedef void (*OSApploaderEntry)(OSApploaderInitPrintf* init, OSApploaderRead* read, OSApploaderFinal* final);

typedef struct OSPartitionEntry {
    u32 offset;
    u32 type;
} OSPartitionEntry;

typedef struct OSPartitionHeader {
    u32 numPartitions;
    u32 tableOffset;
    u32 numPartitions2;
    u32 unk_0x0C;
    u32 unk_0x10;
    u32 unk_0x14;
    u32 unk_0x18;
    u32 unk_0x1C;
} OSPartitionHeader;

BOOL PackArgs(void* args, s32 argc, char** argv) {
    s32 numArgs;
    char* bootInfo2;
    char* text;
    char* ptr;
    char** list;
    u32 i;

    bootInfo2 = (char*)args;
    memset(bootInfo2, 0, 0x2000);

    if (argc == 0) {
        *(u32*)(bootInfo2 + 8) = 0;
    } else {
        numArgs = argc;
        ptr = bootInfo2 + 0x2000;

        while (--argc >= 0) {
            text = argv[argc];

            ptr -= strlen(text) + 1;
            strcpy(ptr, text);
            argv[argc] = (char*)(ptr - bootInfo2);
        }

        ptr = bootInfo2 + (((u32)(ptr - bootInfo2)) & ~3u);
        ptr -= (numArgs + 1) * 4;
        list = (char**)ptr;

        for (i = 0; i < (u32)(numArgs + 1); i++) {
            list[i] = argv[i];
        }

        ptr -= 4;
        *(u32*)ptr = numArgs;
        *(u32*)(bootInfo2 + 8) = (u32)(ptr - bootInfo2);
    }

    return 1;
}

BOOL Utf16ToArg(char* dstArg, const u16* srcName) {
    char* srcPtr;
    char* dstPtr;
    u8 i;
    u8 mask;
    u8 shift;

    if (srcName != 0) {
        srcPtr = (char*)srcName;
        dstPtr = dstArg;

        while (*srcPtr || *(srcPtr + 1)) {
            for (i = 0; i < 4; i++) {
                mask = (u8)((i & 0x1) ? 0xF : 0xF0);
                shift = (u8)((i & 0x1) ? 0 : 4);

                if (0 <= ((*srcPtr & mask) >> shift) && ((*srcPtr & mask) >> shift) < 0xA) {
                    *dstPtr = (char)(((*srcPtr & mask) >> shift) + 0x30);
                } else if (0xA <= ((*srcPtr & mask) >> shift) && ((*srcPtr & mask) >> shift) < 0x10) {
                    *dstPtr = (char)(((*srcPtr & mask) >> shift) + 0x57);
                } else {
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

BOOL PackInstallerArgs(void* addr, s32 argc, char** argv) {
    s32 numArgs;
    char* bootInfo2;
    char* ptr;
    char** list;
    u32 i;
    char* text;

    bootInfo2 = (char*)addr;
    memset(bootInfo2, 0, 0x2000);

    if (argc == 0) {
        *(u32*)(bootInfo2 + 8) = 0;
    } else {
        numArgs = argc;
        ptr = bootInfo2 + 0x2000;

        while (--argc >= 0) {
            if (argc < 2 || (argc % 2)) {
                text = argv[argc];

                ptr -= strlen(text) + 1;
                strcpy(ptr, text);
                argv[argc] = (char*)(ptr - bootInfo2);
            } else {
                text = argv[argc];

                ptr -= (wcslen((const wchar_t*)text) * 4 + 1);
                Utf16ToArg(ptr, (u16*)text);
                argv[argc] = (char*)(ptr - bootInfo2);
            }
        }

        ptr = bootInfo2 + (((u32)(ptr - bootInfo2)) & ~3u);
        ptr -= (numArgs + 1) * 4;
        list = (char**)ptr;

        for (i = 0; i < (u32)(numArgs + 1); i++) {
            list[i] = argv[i];
        }

        ptr -= 4;
        *(u32*)ptr = numArgs;
        *(u32*)(bootInfo2 + 8) = (u32)(ptr - bootInfo2);
    }

    return TRUE;
}

asm void Run(register void* entryPoint) {
    nofralloc

    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl ICFlashInvalidate
    sync
    isync
    mtctr r31
    bctr
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

static void Callback(s32 result, DVDCommandBlock* block) {
    Prepared = TRUE;
}

void __OSGetExecParams(OSExecParams* out) {
    OSExecParams* params = *(OSExecParams**)0x800030F0;

    if ((u32)params >= 0x80000000) {
        memcpy(out, params, sizeof(OSExecParams));
        return;
    }

    out->WORD_0x0 = 0;
}

static void callback(u32 type) {
    sDVDLowIntType = type;
}

static void WaitForDvdLow(void) {
    while (sDVDLowIntType == 0) {
    }

    switch (sDVDLowIntType) {
        case DVD_INTTYPE_TC:
            break;
        case DVD_INTTYPE_DE:
            OSReport("\nDisc error occurred!\n");
            __OSReturnToMenuForError();
            break;
        case DVD_INTTYPE_TIME:
            OSReport("\nTimeout error occurred!\n");
            __OSReturnToMenuForError();
            break;
        default:
            OSReport("\nUnexpected error occurred!\n");
            __OSReturnToMenuForError();
            break;
    }
}

static void ReadAbs(void* addr, u32 length, s32 offset) {
    DVDCommandBlock block;

    DVDReadAbsAsyncPrio(&block, addr, length, offset, NULL, 0);

    while (DVDGetCommandBlockStatus(&block) != 0) {
        if (DVDGetCommandBlockStatus(&block) > 2 || DVDGetCommandBlockStatus(&block) < 0) {
            __OSReturnToMenuForError();
        }
    }
}

static u32 GetApploaderPosition(void) {
    if (apploaderPosition != 0) {
        return apploaderPosition;
    }

    if (*(s32*)0x800030F4 != 0) {
        void* work = OSAllocFromMEM1ArenaLo(0x40, 0x20);
        s32 apploaderOffsetInTGC;

        ReadAbs(work, 0x40, *(s32*)0x800030F4 >> 2);
        apploaderOffsetInTGC = *(s32*)((u8*)work + 0x38);
        apploaderPosition = (*(s32*)0x800030F4 + apploaderOffsetInTGC) >> 2;
    } else {
        apploaderPosition = 0x910;
    }

    return apploaderPosition;
}

void __OSLaunchNextFirmware(void) {
    u32 numTicketViews = 1;
    u32 tmdSize = 0;
    s32 result = -1;
    void* ticketView;
    OSPartitionEntry* partTable;
    volatile OSPartitionHeader* partHeader;
    OSPartitionEntry* entry;
    void* tmd;
    void* ticketViews;
    u64 titleId;
    u32 savedAccessibleMem2End;
    u32 savedSimMem2;

    partHeader = (OSPartitionHeader*)OSAllocFromMEM1ArenaLo(sizeof(OSPartitionHeader), 0x20);
    partTable = (OSPartitionEntry*)OSAllocFromMEM1ArenaLo(0x800, 0x20);
    tmd = (void*)OSAllocFromMEM1ArenaLo(0x4A00, 0x40);
    ticketView = (void*)OSAllocFromMEM1ArenaLo(0xE0, 0x20);

    if (__OSNextPartitionType == *(u32*)0x80003194 && *(u32*)0x80003198 != 0) {
        result = ESP_InitLib();

        if (result == 0) {
            result = ESP_DiGetTicketView(0, ticketView);
        }
        if (result == 0) {
            result = ESP_DiGetTmd(NULL, &tmdSize);
        }
        if (result == 0) {
            result = ESP_DiGetTmd(tmd, &tmdSize);
        }

        ESP_CloseLib();

        if (OSPlayTimeIsLimited()) {
            u32 playTime = 0;
            u32 limitTime = (u32)-1;

            __OSGetPlayTime(ticketView, &playTime, &limitTime);

            if (limitTime == 0) {
                __OSWriteExpiredFlag();
                __OSReturnToMenuForError();
            }
        }
    }

    if (result == 0) {
        entry = partTable;
        partTable[0].type = *(u32*)0x80003194;
        partTable[0].offset = *(u32*)0x80003198;
    } else {
        u8 i;
        OSPartitionEntry* cur;

        sDVDLowIntType = 0;
        DVDLowClosePartition(callback);
        WaitForDvdLow();

        sDVDLowIntType = 0;
        DVDLowUnencryptedRead((void*)partHeader, sizeof(OSPartitionHeader), OS_PARTITION_TABLE, callback);
        WaitForDvdLow();

        sDVDLowIntType = 0;
        DVDLowUnencryptedRead(partTable, 0x800, partHeader->tableOffset, callback);
        WaitForDvdLow();

        cur = partTable;
        entry = NULL;
        for (i = 0; i < partHeader->numPartitions; cur++, i++) {
            if (cur->type == __OSNextPartitionType) {
                entry = cur;
            }
        }

        if (entry == NULL) {
            cur = (OSPartitionEntry*)((u8*)partTable + 0x20);

            for (i = 0; i < partHeader->numPartitions2; cur++, i++) {
                if (cur->type == __OSNextPartitionType) {
                    entry = cur;
                }
            }
        }

        if (entry == NULL) {
            OSReport("\nThe specified game doesn't exist in the disc\n");
            __OSReturnToMenuForError();
        }

        *(u32*)0x80003194 = entry->type;
        *(u32*)0x80003198 = entry->offset;

        sDVDLowIntType = 0;
        if (*(u8*)0x80003187 == 0x80) {
            DVDLowOpenPartitionWithTmdAndTicketView(
                entry->offset, ticketView, tmdSize, tmd, 0, NULL, callback
            );
        } else {
            DVDLowOpenPartition(entry->offset, NULL, 0, NULL, tmd, callback);
        }
        WaitForDvdLow();

        sDVDLowIntType = 0;
        DVDLowClosePartition(callback);
        WaitForDvdLow();
    }

    titleId = *(u64*)((u8*)tmd + 0x184);

    result = ESP_InitLib();
    if (result != 0) {
        OSReport("\nOSExec(): Failed to exec %d in %d\n", result, 0x40D);
        __OSHotResetForError();
    }

    result = ESP_GetTicketViews(titleId, NULL, &numTicketViews);
    if (numTicketViews != 1 || result != 0) {
        OSReport("\nOSExec(): Failed to exec %d in %d\n", result, 0x416);
        __OSHotResetForError();
    }

    ticketViews = (void*)OSAllocFromMEM1ArenaLo((numTicketViews * OS_TICKET_VIEW_SIZE + 0x1F) & ~0x1Fu, 0x20);
    result = ESP_GetTicketViews(titleId, ticketViews, &numTicketViews);
    if (result != 0) {
        OSReport("\nOSExec(): Failed to exec %d in %d\n", result, 0x41F);
        __OSHotResetForError();
    }

    DVDLowFinalize();

    savedSimMem2 = *(u32*)(OS_BOOT_STATE_ADDR + 0x1C);
    savedAccessibleMem2End = *(u32*)(OS_BOOT_STATE_ADDR + 0x20);

    DCStoreRange((void*)OS_BOOT_STATE_ADDR, 0x100);

    result = ESP_LaunchTitle(titleId, ticketViews);
    if (result != 0) {
        OSReport("\nOSExec(): Failed to exec %d in %d\n", result, 0x42F);
        __OSHotResetForError();
    }

    ESP_CloseLib();

    DCInvalidateRange((void*)OS_BOOT_STATE_ADDR, 0x100);

    if (savedSimMem2 < *(u32*)(OS_BOOT_STATE_ADDR + 0x1C)) {
        *(u32*)(OS_BOOT_STATE_ADDR + 0x20) =
            savedSimMem2 - (*(u32*)(OS_BOOT_STATE_ADDR + 0x1C) - *(u32*)(OS_BOOT_STATE_ADDR + 0x20));
        *(u32*)(OS_BOOT_STATE_ADDR + 0x28) =
            savedSimMem2 - (*(u32*)(OS_BOOT_STATE_ADDR + 0x1C) - *(u32*)(OS_BOOT_STATE_ADDR + 0x28));
        *(u32*)(OS_BOOT_STATE_ADDR + 0x30) =
            savedSimMem2 - (*(u32*)(OS_BOOT_STATE_ADDR + 0x1C) - *(u32*)(OS_BOOT_STATE_ADDR + 0x30));
        *(u32*)(OS_BOOT_STATE_ADDR + 0x34) =
            savedSimMem2 - (*(u32*)(OS_BOOT_STATE_ADDR + 0x1C) - *(u32*)(OS_BOOT_STATE_ADDR + 0x34));
        *(u32*)(OS_BOOT_STATE_ADDR + 0x1C) = savedSimMem2;
    }

    if (savedAccessibleMem2End < *(u32*)(OS_BOOT_STATE_ADDR + 0x20)) {
        __OSInitMemoryProtection();
    }

    __OSInitIPCBuffer();
    IPCReInit();
    IPCCltReInit();
    DVDLowInit();

    sDVDLowIntType = 0;
    DVDLowReadDiskID(&id, callback);
    WaitForDvdLow();

    sDVDLowIntType = 0;
    if (*(u8*)0x80003187 == 0x80) {
        DVDLowOpenPartitionWithTmdAndTicketView(entry->offset, ticketView, tmdSize, tmd, 0, NULL, callback);
    } else {
        DVDLowOpenPartition(entry->offset, NULL, 0, NULL, tmd, callback);
    }
    WaitForDvdLow();
}

void __OSLaunchMenu(void) {
    u32 numTicketViews = 1;
    s32 result;

    OSSetArenaLo((void*)0x81280000);
    OSSetArenaHi((void*)0x812F0000);

    result = ESP_InitLib();
    if (result != 0) {
        return;
    }

    result = ESP_GetTicketViews(0x0000000100000002ULL, NULL, &numTicketViews);
    if (numTicketViews != 1 || result != 0) {
        return;
    }

    {
        void* ticketViews = (void*)OSAllocFromMEM1ArenaLo(
            (numTicketViews * OS_TICKET_VIEW_SIZE + 0x1F) & ~0x1Fu, 0x20
        );

        result = ESP_GetTicketViews(0x0000000100000002ULL, ticketViews, &numTicketViews);
        if (result != 0) {
            return;
        }

        result = ESP_LaunchTitle(0x0000000100000002ULL, ticketViews);
        if (result != 0) {
            return;
        }
    }

    for (;;) {
    }
}

static OSApploaderHeader* LoadApploader(void) {
    OSApploaderHeader* header;

    header = (OSApploaderHeader*)OSAllocFromMEM1ArenaLo(OS_APPLOADER_HDR_SIZE, 0x20);
    ReadAbs(header, OS_APPLOADER_HDR_SIZE, GetApploaderPosition());
    ReadAbs(
        (void*)OS_BOOT_APPLOADER_ADDR, (header->size + 0x1F) & ~0x1Fu, GetApploaderPosition() + 8
    );
    ICInvalidateRange((void*)OS_BOOT_APPLOADER_ADDR, (header->size + 0x1F) & ~0x1Fu);
    return header;
}

static void* LoadDol(OSExecParams* params, OSApploaderEntry getInterface) {
    OSApploaderInitPrintf initPrintf;
    OSApploaderRead read;
    OSApploaderFinal final;
    void* addr;
    u32 size;
    u32 offset;
    OSExecParams* newParams;

    getInterface(&initPrintf, &read, &final);

    newParams = (OSExecParams*)OSAllocFromMEM1ArenaLo(sizeof(OSExecParams), 1);
    memcpy(newParams, params, sizeof(OSExecParams));
    *(OSExecParams**)0x800030F0 = newParams;

    initPrintf((OSApploaderPrintf)OSReport);
    OSSetArenaLo(newParams);

    while (read(&addr, &size, &offset) != 0) {
        ReadAbs(addr, size, offset >> __DVDLayoutFormat);
    }

    return final();
}

static void StartDol(OSExecParams* params, void* entryPoint) {
    OSExecParams* newParams;

    newParams = (OSExecParams*)OSAllocFromMEM1ArenaLo(sizeof(OSExecParams), 1);
    memcpy(newParams, params, sizeof(OSExecParams));
    *(OSExecParams**)0x800030F0 = newParams;

    *(vu32*)0xCC003024 = 7;
    OSDisableInterrupts();
    Run(entryPoint);
}

void __OSBootDolSimple(u32 dolOffset, u32 args, void* regionStart, void* regionEnd, u32 unk, s32 argc, char** argv) {
    OSApploaderHeader* apploader;
    void* entryPoint;
    OSExecParams* params;
    BOOL valid;

    OSDisableInterrupts();

    if (__OSInReboot) {
        __OSNextPartitionType = *(u32*)0x80003194;
    }

    __OSRestoreCodeExecOnMEM1(0xBA2CF);

    params = (OSExecParams*)OSAllocFromMEM1ArenaLo(sizeof(OSExecParams), 1);
    params->WORD_0x0 = 1;
    params->WORD_0x4 = args;
    params->regionStart = regionStart;
    params->regionEnd = regionEnd;
    params->WORD_0x14 = unk;

    if (unk == 0) {
        params->args = OSAllocFromMEM1ArenaLo(OS_ARGS_ARENA_SIZE, 1);

        if (__OSNextPartitionType == 2 && !__OSInReboot) {
            PackInstallerArgs(params->args, (s32)argc, argv);
        } else {
            PackArgs(params->args, (s32)argc, argv);
        }
    }

    DVDInit();
    DVDSetAutoInvalidation(TRUE);
    DVDResume();

    Prepared = FALSE;
    __DVDPrepareResetAsync(Callback);
    __OSMaskInterrupts(~0x0Fu);
    __OSUnmaskInterrupts(0x10);
    OSEnableInterrupts();

    while (Prepared != TRUE) {
    }

    __OSLaunchNextFirmware();

    if (args == 0xA0000000u && !__OSInReboot) {
        u64 titleId __attribute__((aligned(32)));

        if (ESP_InitLib() != 0) {
            return;
        }
        if (ESP_GetTitleId(&titleId) != 0) {
            return;
        }
        if (ESP_CloseLib() != 0) {
            return;
        }

        snprintf(
            (char*)params->args + (u32)argv[1], 0x11, "%016llx", (unsigned long long)titleId
        );
    }

    apploader = LoadApploader();

    valid = (strncmp(apploader->revision, "2004/02/01", 10) > 0) ? TRUE : FALSE;
    if (valid) {
        u8* bootInfo;

        if (dolOffset == (u32)-1) {
            dolOffset = ((apploader->size + 0x20) >> 2) + GetApploaderPosition();
        }

        params->WORD_0x8 = dolOffset;
        entryPoint = LoadDol(params, (OSApploaderEntry)apploader->entry);

        bootInfo = (u8*)0x80000000;
        *(u32*)(bootInfo + 0x3180) = *(u32*)bootInfo;
        *(u8*)(bootInfo + 0x3184) = 0x80;

        StartDol(params, entryPoint);
    } else {
        *(u32*)(0x81300000 - 0x2010) = (u32)regionStart;
        *(u32*)(0x81300000 - 0x2014) = (u32)regionEnd;
        *(u8*)0x800030E2 = 1;

        ReadAbs(
            (void*)OS_BOOT_TRAILER_ADDR, (apploader->trailerSize + 0x1F) & ~0x1Fu,
            ((apploader->size + 0x20) >> 2) + GetApploaderPosition()
        );
        ICInvalidateRange((void*)OS_BOOT_TRAILER_ADDR, (apploader->trailerSize + 0x1F) & ~0x1Fu);

        OSDisableInterrupts();
        ICFlashInvalidate();
        Run((void*)OS_BOOT_TRAILER_ADDR);
    }
}

void __OSBootDol(u32 dolOffset, u32 args, char** argv) {
    void* regionStart;
    void* regionEnd;
    char text[20];
    s32 argc;
    char** packed;
    s32 i;

    OSGetSaveRegion(&regionStart, &regionEnd);
    sprintf(text, "%d", dolOffset);

    argc = 0;
    if (argv != 0) {
        while (argv[argc] != 0) {
            argc++;
        }
    }

    argc++;
    packed = (char**)OSAllocFromMEM1ArenaLo((argc + 1) * 4, 1);
    packed[0] = text;

    for (i = 1; i < argc; i++) {
        packed[i] = argv[i - 1];
    }

    __OSBootDolSimple((u32)-1, args, regionStart, regionEnd, 0, argc, packed);
}

void OSExecl(const char* dolfile, const char* arg0, ...) {
    va_list args;
    char* ptr;
    s32 i;
    char** argv;
    DVDFileInfo fileInfo;
    u32 doloff;

    __OSStopPlayRecord();
    __OSUnRegisterStateEvent();
    OSDisableScheduler();
    __OSShutdownDevices(OS_SD_EVENT_EXEC);
    OSEnableScheduler();
    OSSetArenaLo((void*)0x81280000);
    OSSetArenaHi((void*)0x812F0000);

    argv = (char**)OSAllocFromMEM1ArenaLo(4, 0x1000);
    va_start(args, arg0);

    i = 0;
    ptr = (char*)arg0;
    goto setarg;
    do {
        ptr = va_arg(args, char*);
    setarg:
        argv[i++] = ptr;
    } while (ptr != 0);

    va_end(args);

    if ((s8)*dolfile == '\0') {
        doloff = 0;
    } else if (DVDOpen((char*)dolfile, &fileInfo)) {
        doloff = fileInfo.offset & 0xFFFFFFFFLL;
    } else {
        OSReport("Warning: OSExec(): The specified file doesn't exist. \n");
        return;
    }

    __OSBootDol(doloff, 0xC0000000u, argv);
}
