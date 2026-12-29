#ifndef RVL_SDK_DVD_BROADWAY_H
#define RVL_SDK_DVD_BROADWAY_H
#include "common.h"
#include "rvl/DVD/dvd.h"
#include "rvl/esp.h"
#ifdef __cplusplus
extern "C" {
#endif

#define DVD_LOW_OFFSET(x) ((x) >> 2)
#define DVD_LOW_SPEED(x) (((x) & 3) << 16)

struct OSAlarm;

typedef enum {
    DVD_INTTYPE_TC = (1 << 0),   // Transaction callback?
    DVD_INTTYPE_DE = (1 << 1),   // Drive error
    DVD_INTTYPE_CVR = (1 << 2),  // Something with DVD cover
    DVD_INTTYPE_BR = (1 << 3),   // Break requested
    DVD_INTTYPE_TIME = (1 << 4), // Time out
    DVD_INTTYPE_SERR = (1 << 5), // Security error
    DVD_INTTYPE_VERR = (1 << 6), // Verify error
    DVD_INTTYPE_ARGS = (1 << 7), // Bad arguments
} DVDLowIntTypeEnum;

typedef struct DVDGamePartition DVDGamePartition;

typedef struct DVDGameTOC {
    u32 numGamePartitions; // at 0x0
    u32 partitionInfos;    // at 0x4
} DVDGameTOC;

typedef struct DVDPartitionInfo {
    DVDGamePartition *gamePartition; // at 0x0
    u32 type;                        // at 0x4
} DVDPartitionInfo;

// DICVR - DI Cover Register (via DVDLowGetCoverRegister)
#define DVD_DICVR_CVR (1 << 0)
#define DVD_DICVR_CVRINTMASK (1 << 1)
#define DVD_DICVR_CVRINT (1 << 2)

typedef struct diCommand {
    u8 theCommand; // at 0x0
    u8 pad[3];
    u32 arg[7];    // at 0x4
} diCommand_t;

typedef struct diRegVals {
    u32 ImmRegVal;  // at 0x0
    u32 CoverRegVal; // at 0x4
    u32 pad[6];     // at 0x8
} diRegVals_t;

typedef struct DVDVideoReportKey {
    u8 data[0x20];
} DVDVideoReportKey;

typedef struct DVDPartitionParams {
    ESTicket ticket;          // at 0x0
    u8 pad0[0x1C];
    ESTicketView ticketView;  // at 0x2C0
    u8 pad1[0x8];
    u32 numTmdBytes;          // at 0x3A0
    u8 pad2[0x1C];
    ESTitleMeta tmd;          // at 0x3C0
    u32 numCertBytes;         // at 0x4DC0
    u8 pad3[0x1C];
    u8 certificates[0x1000];  // at 0x4DE0
    u32 dataWordOffset;       // at 0x5DE0
    u8 pad4[0x1C];
    u8 h3Hash[0x18000];       // at 0x5E00
} DVDPartitionParams;

typedef void (*DVDLowCallback)(u32 intType);

BOOL DVDLowFinalize(void);
BOOL DVDLowInit(void);
BOOL DVDLowReadDiskID(DVDDiskID *diskID, DVDLowCallback callback);
BOOL DVDLowOpenPartition(
    const u32 partitionWordOffset, const ESTicket *eTicket, const u32 numCertBytes, const u8 *certificates,
    ESTitleMeta *tmd, DVDLowCallback callback
);
BOOL DVDLowOpenPartitionWithTmdAndTicket(void);
BOOL DVDLowOpenPartitionWithTmdAndTicketView(
    const u32 partitionWordOffset, const ESTicketView *eTicketView, const u32 numTmdBytes, const ESTitleMeta *tmd,
    const u32 numCertBytes, const u8 *certificates, DVDLowCallback callback
);
BOOL DVDLowGetNoDiscBufferSizes(
    const u32 partitionWordOffset, u32 *numTmdBytes, u32 *numCertBytes, DVDLowCallback callback
);
BOOL DVDLowGetNoDiscOpenPartitionParams(
    const u32 partitionWordOffset, ESTicket *eTicket, u32 *numTmdBytes, ESTitleMeta *tmd, u32 *numCertBytes,
    u8 *certificates, u32 *dataWordOffset, u8 *h3HashPtr, DVDLowCallback callback
);
BOOL DVDLowNoDiscOpenPartition(void);
BOOL DVDLowClosePartition(DVDLowCallback callback);
BOOL DVDLowUnencryptedRead(void *destAddr, u32 length, u32 wordOffset, DVDLowCallback callback);
BOOL DVDLowStopMotor(u8 eject, u8 saving, DVDLowCallback callback);
BOOL DVDLowWaitForCoverClose(void);
BOOL DVDLowInquiry(DVDDriveInfo *info, DVDLowCallback callback);
BOOL DVDLowRequestError(DVDLowCallback callback);
BOOL DVDLowSetSpinupFlag(u32 spinUp);
BOOL DVDLowNotifyReset(void);
BOOL DVDLowReset(DVDLowCallback callback);
BOOL DVDLowAudioBufferConfig(u32 enable, u32 size, DVDLowCallback callback);
u32 DVDLowGetCoverStatus(void);
u32 DVDLowReadDVD(void);
BOOL DVDLowReadDVDConfig(void);
BOOL DVDLowReadDvdCopyright(void);
BOOL DVDLowReadDvdPhysical(void);
BOOL DVDLowReadDvdDiscKey(void);
BOOL DVDLowReportKey(DVDVideoReportKey *reportKey, u32 format, u32 lsn, DVDLowCallback callback);
BOOL DVDLowOffset(void);
BOOL DVDLowStopLaser(void);
BOOL DVDLowReadDiskBca(void);
BOOL DVDLowSerMeasControl(void);
BOOL DVDLowRequestDiscStatus(void);
BOOL DVDLowRequestRetryNumber(void);
BOOL DVDLowSetMaximumRotation(u32 subcmd, DVDLowCallback callback);
BOOL DVDLowRead(void *destAddr, u32 length, u32 wordOffset, DVDLowCallback callback);
BOOL DVDLowSeek(u32 wordOffset, DVDLowCallback callback);
BOOL DVDLowGetCoverReg(void);
u32 DVDLowGetCoverRegister(void);
u32 DVDLowGetStatusRegister(void);
u32 DVDLowGetControlRegister(void);
BOOL DVDLowPrepareCoverRegister(DVDLowCallback callback);
BOOL DVDLowPrepareStatusRegister(DVDLowCallback callback);
BOOL DVDLowPrepareControlRegister(DVDLowCallback callback);
u32 DVDLowGetImmBufferReg(void);
BOOL DVDLowUnmaskStatusInterrupts(void);
BOOL DVDLowMaskCoverInterrupt(void);
BOOL DVDLowClearCoverInterrupt(DVDLowCallback callback);
BOOL __DVDLowTestAlarm(const struct OSAlarm *alarm);
BOOL DVDLowEnableDvdVideo(void);

#ifdef __cplusplus
}
#endif
#endif
