#ifndef RVL_SDK_ESP_H
#define RVL_SDK_ESP_H
#include "common.h"
#include "rvl/ARC.h" // IWYU pragma: export
#include "rvl/IPC.h" // IWYU pragma: export


#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ES_IOCTLV_LAUNCH_TITLE = 8,
    ES_IOCTLV_GET_NUM_TICKET_VIEWS = 18,
    ES_IOCTLV_GET_TICKET_VIEWS = 19,
    ES_IOCTLV_GET_DATA_DIR = 29,
    ES_IOCTLV_GET_TITLE_ID = 32,
} ESIoctl;

typedef struct ESPTicket {
    u8 dummy[0x2A4];
    char padding[0x2C0 - 0x2A4];
} ESPTicket;

typedef struct ESPTmd {
    u8 dummy[0x49E4];
    char padding[0x4A00 - 0x49E4];
} ESPTmd;

typedef u64 ESSysVersion;
typedef u64 ESTitleId;
typedef u64 ESTicketId;

typedef struct ESTicket {
    u8 dummy[0x2A4];
} ESTicket;

typedef struct ESTicketLimit {
    u32 code;
    u32 limit;
} ESTicketLimit;

typedef struct ESLpEntry {
    u32 code;
    u32 limit;
} ESLpEntry;

#pragma pack(push, 4)
typedef struct ESTicketView {
    u32 field_0x0;            // at 0x0
    ESTicketId ticketID;      // at 0x4
    u8 field_0xC[0x98 - 0xC]; // at 0xC
    ESTicketLimit limits[8];  // at 0x98
} ESTicketView;               // size 0xD8

typedef struct ESTitleMetaHead {
    u8 unk[0x184];            // at 0x0
    ESSysVersion sysVersion;  // at 0x184
} ESTitleMetaHead;

typedef struct ESTitleMeta {
    ESTitleMetaHead head;           // at 0x0
    u8 rest[0x4A00 - 0x18C];        // at 0x18C
} ESTitleMeta;                      // size 0x4A00

typedef struct ESTmdView {
    u8 dummy[0x4A00];
} ESTmdView;
#pragma pack(pop)

s32 ESP_InitLib(void);
s32 ESP_CloseLib(void);
s32 ESP_LaunchTitle(u64 titleID, ESTicketView *pTicketView);
s32 ESP_GetTicketViews(ESTitleId titleId, ESTicketView *ticketViewList, u32 *ticketViewCnt);
s32 ESP_DiGetTicketView(const void *ticket, ESTicketView *ticketView);
s32 ESP_DiGetTmd(ESTitleMeta *tmd, u32 *tmdSize);
s32 ESP_GetTmdView(ESTitleId titleId, ESTmdView *tmdView, u32 *size);
s32 ESP_GetDataDir(ESTitleId titleId, char *dataDir);
s32 ESP_GetTitleId(ESTitleId *titleId);
s32 ESP_GetConsumption(ESTicketId ticketId, ESLpEntry *entries, u32 *nEntries);

s32 ESP_ReadContentFile(UNKWORD, void *, u32);
s32 ESP_SeekContentFile(UNKWORD, s32, UNKWORD);

#ifdef __cplusplus
}
#endif
#endif
