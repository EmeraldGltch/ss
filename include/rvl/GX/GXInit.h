#ifndef RVL_SDK_GX_INIT_H
#define RVL_SDK_GX_INIT_H
#include "common.h"
#include "rvl/GX/GXFifo.h"
#include "rvl/GX/GXTexture.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _GXData {
    union {
        struct {
            u16 vNumNot;  // at 0x0
            u16 bpSentNot; // at 0x2
        };
        u16 SHORT_0x0;
        u32 WORD_0x0;
    };
    union {
        struct {
            u16 vNum; // at 0x4
            u16 vLim; // at 0x6
        };
        u16 SHORT_0x4;
        u16 vlim;
    };
    union {
        u32 cpCtrlReg;
        u32 cpEnable; // at 0x8
    };
    union {
        u32 cpStatReg;
        u32 cpStatus; // at 0xC
    };
    u32 cpClr; // at 0x10
    union {
        u32 vcdLoReg;
        u32 vcdLo; // at 0x14
    };
    union {
        u32 vcdHiReg;
        u32 vcdHi; // at 0x18
    };
    u32 vatA[GX_MAX_VTXFMT]; // at 0x1C
    u32 vatB[GX_MAX_VTXFMT]; // at 0x3C
    u32 vatC[GX_MAX_VTXFMT]; // at 0x5C
    union {
        u32 linePtWidth;
        u32 lpSize; // at 0x7C
    };
    union {
        u32 matrixIndex0;
        u32 matIdxA; // at 0x80
    };
    union {
        u32 matrixIndex1;
        u32 matIdxB; // at 0x84
    };
    char UNK_0x88[0xA8 - 0x88];
    union {
        GXColor ambColors[2]; // at 0xA8
        u32 ambColor[2];
    };
    union {
        GXColor matColors[2]; // at 0xB0
        u32 matColor[2];
    };
    union {
        u32 colorControl[4]; // at 0xB8
        u32 chanCtrl[4];
    };
    union {
        u32 texRegs[GX_MAX_TEXCOORD]; // at 0xC8
        u32 texGenCtrl[GX_MAX_TEXCOORD];
    };
    union {
        u32 dualTexRegs[GX_MAX_TEXCOORD]; // at 0xE8
        u32 texGenCtrl2[GX_MAX_TEXCOORD];
    };
    union {
        u32 txcRegs[GX_MAX_TEXCOORD]; // at 0x108
        u32 suTs0[GX_MAX_TEXCOORD];
    };
    u32 suTs1[GX_MAX_TEXCOORD]; // at 0x128
    union {
        u32 scissorTL;
        u32 suScis0; // at 0x148
    };
    union {
        u32 scissorBR;
        u32 suScis1; // at 0x14C
    };
    u32 tref[GX_MAX_TEVSTAGE / 2]; // at 0x150
    union {
        u32 ras1_iref;
        u32 iref; // at 0x170
    };
    union {
        u32 ind_imask;
        u32 bpMask; // at 0x174
    };
    union {
        u32 ras1_ss0;
        u32 IndTexScale0; // at 0x178
    };
    union {
        u32 ras1_ss1;
        u32 IndTexScale1; // at 0x17C
    };
    u32 tevc[GX_MAX_TEVSTAGE]; // at 0x180
    u32 teva[GX_MAX_TEVSTAGE]; // at 0x1C0
    u32 tevKsel[GX_MAX_TEVSTAGE / 2]; // at 0x200
    union {
        u32 blendMode;
        u32 cmode0; // at 0x220
    };
    union {
        u32 dstAlpha;
        u32 cmode1; // at 0x224
    };
    union {
        u32 zMode;
        u32 zmode; // at 0x228
    };
    union {
        u32 zControl;
        u32 peCtrl; // at 0x22C
    };
    u32 cpDispSrc;    // at 0x230
    u32 cpDispSize;   // at 0x234
    u32 cpDispStride; // at 0x238
    u32 cpDisp;       // at 0x23C
    u32 cpTexSrc;     // at 0x240
    u32 cpTexSize;    // at 0x244
    u32 cpTexStride;  // at 0x248
    u32 cpTex;        // at 0x24C
    u8 cpTexZ;        // at 0x250
    u8 PAD_0x251[3];
    u32 genMode; // at 0x254
    GXTexRegion TexRegions0[GX_MAX_TEXMAP]; // at 0x258
    GXTexRegion TexRegions1[GX_MAX_TEXMAP]; // at 0x2D8
    GXTexRegion TexRegions2[GX_MAX_TEXMAP]; // at 0x358
    GXTlutRegion TlutRegions[GX_BIGTLUT3 + 1]; // at 0x3D8
    GXTexRegionCallback texRegionCallback; // at 0x518
    GXTlutRegionCallback tlutRegionCallback; // at 0x51C
    union {
        GXAttrType normalType;
        GXAttrType nrmType; // at 0x520
    };
    union {
        GXBool normal;
        GXBool hasNrms; // at 0x524
    };
    union {
        GXBool binormal;
        GXBool hasBiNrms; // at 0x525
    };
    GXProjectionType projType; // at 0x528
    union {
        f32 proj[6];
        f32 projMtx[6]; // at 0x52C
    };
    union {
        struct {
            f32 vpOx;   // at 0x544
            f32 vpOy;   // at 0x548
            f32 vpSx;   // at 0x54C
            f32 vpSy;   // at 0x550
            f32 vpNear; // at 0x554
            f32 vpFar;  // at 0x558
        };
        struct {
            f32 vpLeft;  // at 0x544
            f32 vpTop;   // at 0x548
            f32 vpWd;    // at 0x54C
            f32 vpHt;    // at 0x550
            f32 vpNearz; // at 0x554
            f32 vpFarz;  // at 0x558
        };
        f32 view[6];
    }; // at 0x544
    union {
        f32 offsetZ;
        f32 zOffset; // at 0x55C
    };
    union {
        f32 scaleZ;
        f32 zScale; // at 0x560
    };
    u32 tImage0[GX_MAX_TEXMAP]; // at 0x564
    u32 tMode0[GX_MAX_TEXMAP];  // at 0x584
    u32 texmapId[GX_MAX_TEVSTAGE]; // at 0x5A4
    u32 tcsManEnab; // at 0x5E4
    u32 tevTcEnab;  // at 0x5E8
    GXPerf0 perf0;  // at 0x5EC
    GXPerf1 perf1;  // at 0x5F0
    u32 perfSel;    // at 0x5F4
    union {
        GXBool dlistActive;
        GXBool inDispList; // at 0x5F8
    };
    union {
        GXBool dlistSave;
        GXBool dlSaveContext; // at 0x5F9
    };
    union {
        u8 BYTE_0x5FA;
        u8 abtWaitPECopy; // at 0x5FA
    };
    union {
        u8 vatDirtyFlags;
        u8 dirtyVAT; // at 0x5FB
    };
    union {
        u32 gxDirtyFlags;
        u32 dirtyState; // at 0x5FC
    };
} GXData;

extern GXData *const __GXData;

// I hate typing this name out
#define gxdt __GXData

GXFifoObj *GXInit(void *, u32);
void __GXInitGX(void);

#ifdef __cplusplus
}
#endif
#endif
