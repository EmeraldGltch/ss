#ifndef RVL_SDK_GX_LIGHT_H
#define RVL_SDK_GX_LIGHT_H
#include "common.h"
#include "rvl/GX/GXInternal.h"
#include "rvl/GX/GXTypes.h"

#ifdef __cplusplus
extern "C" {
#endif

GX_DECL_PUBLIC_STRUCT(GXLightObj, 64);

void GXInitLightAttn(GXLightObj *light, f32 aa, f32 ab, f32 ac, f32 ka, f32 kb, f32 kc);
void GXInitLightAttnA(GXLightObj *light, f32 a, f32 b, f32 c);
void GXInitLightAttnK(GXLightObj *light, f32 a, f32 b, f32 c);
void GXInitLightSpot(GXLightObj *light, f32 angle, GXSpotFn fn);
void GXInitLightDistAttn(GXLightObj *light, f32 distance, f32 brightness, GXDistAttnFn fn);
void GXInitLightPos(GXLightObj *light, f32 x, f32 y, f32 z);
void GXGetLightPos(const GXLightObj *light, f32 *x, f32 *y, f32 *z);
void GXInitLightDir(GXLightObj *light, f32 x, f32 y, f32 z);
void GXGetLightDir(const GXLightObj *light, f32 *x, f32 *y, f32 *z);
void GXInitSpecularDir(GXLightObj *light, f32 x, f32 y, f32 z);
void GXInitSpecularDirHA(GXLightObj *light, f32 nx, f32 ny, f32 nz, f32 hx, f32 hy, f32 hz);
void GXInitLightColor(GXLightObj *light, GXColor color);
void GXGetLightColor(const GXLightObj *light, GXColor *color);
void GXGetLightAttnA(const GXLightObj *light, f32 *a, f32 *b, f32 *c);
void GXGetLightAttnK(const GXLightObj *light, f32 *a, f32 *b, f32 *c);
void GXLoadLightObjImm(const GXLightObj *light, GXLightID id);
void GXLoadLightObjIndx(u32 index, GXLightID id);
void GXSetChanAmbColor(GXChannelID chan, GXColor color);
void GXSetChanMatColor(GXChannelID chan, GXColor color);
void GXSetNumChans(u8 num);
void GXSetChanCtrl(
    GXChannelID chan, GXBool enable, GXColorSrc ambSrc, GXColorSrc matSrc, u32 lightMask, GXDiffuseFn diffFn,
    GXAttnFn attnFn
);

#ifdef __cplusplus
}
#endif
#endif
