#ifndef RVL_SDK_VI_H
#define RVL_SDK_VI_H
#include "common.h"

#include "rvl/GX.h" // IWYU pragma: export

#ifdef __cplusplus
extern "C" {
#endif

// Merge format/mode to one value for TV info (see GXRenderModeObj)
#define VI_TV_INFO(format, mode) (((format) << 2) + (mode))
#define VI_TVMODE(format, interlace) (((format) << 2) + (interlace))
// Get TV format from TV info
#define VI_TV_INFO_FMT(info) ((info) >> 2)
// Get TV scan mode from TV info
#define VI_TV_INFO_MODE(info) ((info) & 0b00000011)

#define VI_INTERLACE 0
#define VI_NON_INTERLACE 1
#define VI_PROGRESSIVE 2

typedef enum {
    VI_TV_FMT_NTSC,
    VI_TV_FMT_PAL,
    VI_TV_FMT_MPAL,
    VI_TV_FMT_DEBUG,
    VI_TV_FMT_DEBUG_PAL,
    VI_TV_FMT_EURGB60,
    VI_TV_FMT_6,
    VI_TV_FMT_7,
    VI_TV_FMT_8,
} VITvFormat;


typedef enum {
    VI_TVMODE_NTSC_INT = VI_TVMODE(VI_TV_FMT_NTSC, VI_INTERLACE),
    VI_TVMODE_NTSC_DS = VI_TVMODE(VI_TV_FMT_NTSC, VI_NON_INTERLACE),
    VI_TVMODE_NTSC_PROG = VI_TVMODE(VI_TV_FMT_NTSC, VI_PROGRESSIVE),
    VI_TVMODE_PAL_INT = VI_TVMODE(VI_TV_FMT_PAL, VI_INTERLACE),
    VI_TVMODE_PAL_DS = VI_TVMODE(VI_TV_FMT_PAL, VI_NON_INTERLACE),
    VI_TVMODE_EURGB60_INT = VI_TVMODE(VI_TV_FMT_EURGB60, VI_INTERLACE),
    VI_TVMODE_EURGB60_DS = VI_TVMODE(VI_TV_FMT_EURGB60, VI_NON_INTERLACE),
    VI_TVMODE_EURGB60_PROG = VI_TVMODE(VI_TV_FMT_EURGB60, VI_PROGRESSIVE),
    VI_TVMODE_MPAL_INT = VI_TVMODE(VI_TV_FMT_MPAL, VI_INTERLACE),
    VI_TVMODE_MPAL_DS = VI_TVMODE(VI_TV_FMT_MPAL, VI_NON_INTERLACE),
    VI_TVMODE_MPAL_PROG = VI_TVMODE(VI_TV_FMT_MPAL, VI_PROGRESSIVE),
    VI_TVMODE_DEBUG_INT = VI_TVMODE(VI_TV_FMT_DEBUG, VI_INTERLACE),
    VI_TVMODE_DEBUG_PAL_INT = VI_TVMODE(VI_TV_FMT_DEBUG_PAL, VI_INTERLACE),
    VI_TVMODE_DEBUG_PAL_DS = VI_TVMODE(VI_TV_FMT_DEBUG_PAL, VI_NON_INTERLACE),
    VI_TVMODE_NTSC_3D = VI_TVMODE(VI_TV_FMT_NTSC, VI_TV_FMT_DEBUG),
    VI_TVMODE_GCA_INT = VI_TVMODE(VI_TV_FMT_6, VI_INTERLACE),
    VI_TVMODE_GCA_PROG = VI_TVMODE(VI_TV_FMT_6, VI_PROGRESSIVE),
    VI_TVMODE_PAL_PROG = 6,
    VI_TVMODE_EXTRA_INT = VI_TVMODE(VI_TV_FMT_7, VI_INTERLACE),
    VI_TVMODE_EXTRA_DS = VI_TVMODE(VI_TV_FMT_7, VI_NON_INTERLACE),
    VI_TVMODE_EXTRA_PROG = VI_TVMODE(VI_TV_FMT_7, VI_PROGRESSIVE),
    VI_TVMODE_HD720_PROG = VI_TVMODE(VI_TV_FMT_8, VI_PROGRESSIVE),
} VITVMode;

typedef enum VIScanMode {
    VI_SCAN_MODE_NON_INT,
    VI_SCAN_MODE_INT,
    VI_SCAN_MODE_PROG,
    VI_SCAN_MODE_3,
} VIScanMode;

typedef enum VIXfbMode {
    VI_XFB_MODE_SF,
    VI_XFB_MODE_DF,
} VIXfbMode;


typedef u8 VIBool;
#define VI_FALSE ((VIBool)0)
#define VI_TRUE ((VIBool)1)
#define VI_DISABLE ((VIBool)0)
#define VI_ENABLE ((VIBool)1)

typedef enum _VITimeToDIM {
    VI_DM_DEFAULT = 0,
    VI_DM_10M,
    VI_DM_15M
} VITimeToDIM;

typedef enum _VIVideo {
    VI_VMODE_NTSC = 0,
    VI_VMODE_MPAL = 1,
    VI_VMODE_PAL = 2,
    VI_VMODE_RGB = 3
} VIVideo;

typedef enum _VIACPType {
    VI_ACP_OFF = 1,
    VI_ACP_TYPE1 = 2,
    VI_ACP_TYPE2 = 3,
    VI_ACP_TYPE3 = 4
} VIACPType;

typedef enum _VIGamma {
    VI_GM_0_1 = 1,
    VI_GM_0_2,
    VI_GM_0_3,
    VI_GM_0_4,
    VI_GM_0_5,
    VI_GM_0_6,
    VI_GM_0_7,
    VI_GM_0_8,
    VI_GM_0_9,
    VI_GM_1_0,
    VI_GM_1_1,
    VI_GM_1_2,
    VI_GM_1_3,
    VI_GM_1_4,
    VI_GM_1_5,
    VI_GM_1_6,
    VI_GM_1_7,
    VI_GM_1_8,
    VI_GM_1_9,
    VI_GM_2_0,
    VI_GM_2_1,
    VI_GM_2_2,
    VI_GM_2_3,
    VI_GM_2_4,
    VI_GM_2_5,
    VI_GM_2_6,
    VI_GM_2_7,
    VI_GM_2_8,
    VI_GM_2_9,
    VI_GM_3_0
} VIGamma;

typedef enum _VITiming {
    VI_TMG_GAME = 0,
    VI_TMG_DVD = 1
} VITiming;

typedef enum _VIOverDrive {
    VI_ODV_L1 = 0,
    VI_ODV_L2 = 1,
    VI_ODV_L3 = 2,
    VI_ODV_L4 = 3,
    VI_ODV_L5 = 4,
    VI_ODV_L6 = 5
} VIOverDrive;

typedef struct VIGammaObj {
    u16 a[6];
    u8 yin[7];
    u16 yout[7];
} VIGammaObj;

typedef struct VIMacroVisionObj {
    u8 m[26];
} VIMacroVisionObj;

typedef void (*VIRetraceCallback)(u32 retraceCount);
typedef void (*VIPositionCallback)(s16 displayX, s16 displayY);

#define VI_DTV_STAT 54
#define VI_CLOCK_SEL 54
#define VI_HORIZ_COUNT 23
#define VI_VERT_COUNT 22

volatile u16 __VIRegs[64] AT_ADDRESS(0xCC002000);

void __VIInit(VITVMode mode);
void VIInit(void);
void VIWaitForRetrace(void);
void VIConfigure(const GXRenderModeObj *rmo);
void VIConfigurePan(u16 x, u16 y, u16 w, u16 h);
void VIFlush(void);
void VISetNextFrameBuffer(void *fb);
void *VIGetNextFrameBuffer(void);
void *VIGetCurrentFrameBuffer(void);
void VISetNextRightFrameBuffer(void *fb);
void VISetBlack(BOOL black);
void VISet3D(BOOL threeD);
u32 VIGetRetraceCount(void);
u32 VIGetNextField(void);
u32 VIGetCurrentLine(void);
u32 VIGetTvFormat(void);
u32 VIGetScanMode(void);
u32 VIGetDTVStatus(void);
VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback callback);
VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback callback);

void __VIEnableRawPositionInterrupt(s16 x, s16 y, void (*callback)(s16, s16));
void __VIDisplayPositionToXY(u32 hct, u32 vct, s16 *x, s16 *y);
void __VISetLatchMode(u32 mode);
int __VIGetLatch0Position(s16 *px, s16 *py);
int __VIGetLatch1Position(s16 *px, s16 *py);
int __VIGetLatchPosition(u32 port, s16 *px, s16 *py);
void __VISetAdjustingValues(s16 x, s16 y);
void __VIGetAdjustingValues(s16 *x, s16 *y);
void __VIGetCurrentPosition(s16 *x, s16 *y);
BOOL VIEnableDimming(BOOL enable);
BOOL VISetTimeToDimming(VITimeToDIM time);
BOOL VIResetDimmingCount(void);
BOOL VIResetRFIdle(void);
BOOL VIEnableDVDStopMotor(BOOL enable);
BOOL __VIResetSIIdle(void);
BOOL __VIResetRFIdle(void);
BOOL __VIResetDev0Idle(void);

void VISetCGMS(void);
void VISetWSS(u8 gp1, u8 gp2, u8 gp3, u8 gp4);
void VISetClosedCaption(u8 cc1, u8 cc2, u8 cc3, u8 cc4);
void VISetGamma(VIGamma gamma);
void VISetTrapFilter(VIBool filter);
void VISetRGBModeImm(void);
void VISetRGBOverDrive(VIOverDrive level);

#ifdef __cplusplus
}
#endif
#endif
