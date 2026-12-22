#include <rvl/os.h>

#include <rvl/dvd.h>
#include <rvl/nand.h>

typedef struct {
    u32 checksum;
    u32 argsoff;
    u8 unk1;
    u8 unk2;
    u8 apptype;
    u8 titletype;
    u32 launchcode;
    u32 unknown[2];
    u64 launcher;
    u8 argbuf[0x1000];
} NANDBootInfo;

void __OSRelaunchTitle(u32 resetCode) {
    OSStateFlags stateFlags;
    u64 titleId __attribute__((aligned(32)));
    u32 numTicketViews = 1;
    void* ticketView;
    void* ticketViews;
    s32 result;

    OSSetArenaLo((void*)0x81280000);
    OSSetArenaHi((void*)0x812F0000);

    if (ESP_InitLib() != 0) {
        __OSReturnToMenuForError();
    }

    if (ESP_GetTitleId(&titleId) != 0) {
        __OSReturnToMenuForError();
    }

    ticketView = OSAllocFromMEM1ArenaLo(0xE0, 0x20);
    if (ticketView == (void*)0) {
        __OSReturnToMenuForError();
    }
    memset(ticketView, 0, 0xE0);

    result = ESP_DiGetTicketView(0, ticketView);
    if (result == -0x3F9) {
        result = ESP_GetTicketViews(titleId, NULL, &numTicketViews);
        if (result != 0) {
            __OSReturnToMenuForError();
        }

        ticketViews =
            OSAllocFromMEM1ArenaLo((numTicketViews * 0xD8 + 0x1F) & ~0x1F, 0x20);
        if (ticketViews == (void*)0) {
            __OSReturnToMenuForError();
        }

        result = ESP_GetTicketViews(titleId, ticketViews, &numTicketViews);
        if (result != 0) {
            __OSReturnToMenuForError();
        }

        memcpy(ticketView, ticketViews, 0xD8);
    } else if (result != 0) {
        __OSReturnToMenuForError();
    } else if (OSPlayTimeIsLimited()) {
        u32 playTime = 0;
        u32 limitTime = (u32)-1;

        __OSGetPlayTime(ticketView, &playTime, &limitTime);
        if (limitTime == 0) {
            __OSWriteExpiredFlag();
            __OSReturnToMenuForError();
        }
    }

    {
        u8* buffer = (u8*)OSAllocFromMEM1ArenaLo(0x2000, 0x40);
        NANDBootInfo* nandbootInfo = (NANDBootInfo*)(buffer + 0xFE0);

        memset(buffer, 0, 0x2000);

        nandbootInfo->launcher = titleId;
        nandbootInfo->apptype = OSGetAppType();
        nandbootInfo->titletype = 1;
        nandbootInfo->launchcode = resetCode | 0x80000000;

        __OSCreateNandbootInfo();
        __OSWriteNandbootInfo(nandbootInfo);
    }

    __OSReadStateFlags(&stateFlags);
    stateFlags.BYTE_0x5 = 3;
    __OSWriteStateFlags(&stateFlags);

    if (ESP_LaunchTitle(titleId, ticketView) != 0) {
        __OSReturnToMenuForError();
    }

    for (;;) {
    }
}
