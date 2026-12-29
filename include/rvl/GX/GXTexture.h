#ifndef RVL_SDK_GX_TEXTURE_H
#define RVL_SDK_GX_TEXTURE_H
#include "common.h"
#include "rvl/GX/GXInternal.h"
#include "rvl/GX/GXTypes.h"

#ifdef __cplusplus
extern "C" {
#endif

GX_DECL_PUBLIC_STRUCT(GXTexObj, 32);
GX_DECL_PUBLIC_STRUCT(GXTlutObj, 12);

GX_DECL_PUBLIC_STRUCT(GXTexRegion, 16);
GX_DECL_PUBLIC_STRUCT(GXTlutRegion, 16);

typedef GXTexRegion *(*GXTexRegionCallback)(const GXTexObj *pObj, GXTexMapID map);
typedef GXTlutRegion *(*GXTlutRegionCallback)(u32 id);

void __GXSetSUTexRegs(void);
void __GXGetSUTexSize(GXTexCoordID coord, u16 *width, u16 *height);
void __GXSetTmemConfig(u32 config);
void __GetImageTileCount(GXTexFmt fmt, u16 wd, u16 ht, u32 *rowTiles, u32 *colTiles, u32 *cmpTiles);

void GXInitTexObj(
    GXTexObj *pTexObj, void *pImage, u16 width, u16 height, GXTexFmt format, GXTexWrapMode wrapS, GXTexWrapMode wrapT,
    GXBool mipmap
);
void GXInitTexObjCI(
    GXTexObj *pTexObj, void *pImage, u16 width, u16 height, GXCITexFmt format, GXTexWrapMode wrapS,
    GXTexWrapMode wrapT, GXBool mipmap, u32 tlut_name
);
void GXInitTexObjLOD(
    GXTexObj *pTexObj, GXTexFilter minFilter, GXTexFilter magFilter, f32 minLOD, f32 maxLOD, f32 LODBias,
    u8 biasClampEnable, u8 edgeLODEnable, GXAnisotropy anisotropy
);
void GXInitTexObjData(GXTexObj *pTexObj, void *pImage);
void GXInitTexObjWrapMode(GXTexObj *pTexObj, GXTexWrapMode wrapS, GXTexWrapMode wrapT);
void GXInitTexObjTlut(GXTexObj *pTexObj, u32 tlut_name);
void GXInitTexObjFilter(GXTexObj *pTexObj, GXTexFilter minFilter, GXTexFilter magFilter);
void GXInitTexObjMaxLOD(GXTexObj *pTexObj, f32 maxLOD);
void GXInitTexObjMinLOD(GXTexObj *pTexObj, f32 minLOD);
void GXInitTexObjLODBias(GXTexObj *pTexObj, f32 LODBias);
void GXInitTexObjBiasClamp(GXTexObj *pTexObj, u8 biasClamp);
void GXInitTexObjEdgeLOD(GXTexObj *pTexObj, u8 edgeLOD);
void GXInitTexObjMaxAniso(GXTexObj *pTexObj, GXAnisotropy anisotropy);
void GXInitTexObjUserData(GXTexObj *pTexObj, void *userData);

void GXGetTexObjAll(
    const GXTexObj *pTexObj, void **pImage, u16 *width, u16 *height, GXTexFmt *format, GXTexWrapMode *wrapS,
    GXTexWrapMode *wrapT, u8 *mipmap
);
void *GXGetTexObjData(const GXTexObj *pTexObj);
u16 GXGetTexObjWidth(const GXTexObj *pTexObj);
u16 GXGetTexObjHeight(const GXTexObj *pTexObj);
GXTexFmt GXGetTexObjFmt(const GXTexObj *pTexObj);
GXTexWrapMode GXGetTexObjWrapS(const GXTexObj *pTexObj);
GXTexWrapMode GXGetTexObjWrapT(const GXTexObj *pTexObj);
GXBool GXGetTexObjMipMap(const GXTexObj *pTexObj);
void GXGetTexObjLODAll(
    const GXTexObj *pTexObj, GXTexFilter *minFilter, GXTexFilter *magFilter, f32 *minLOD, f32 *maxLOD, f32 *LODBias,
    u8 *biasClampEnable, u8 *edgeLODEnable, GXAnisotropy *anisotropy
);
GXTexFilter GXGetTexObjMinFilt(const GXTexObj *pTexObj);
GXTexFilter GXGetTexObjMagFilt(const GXTexObj *pTexObj);
f32 GXGetTexObjMinLOD(const GXTexObj *pTexObj);
f32 GXGetTexObjMaxLOD(const GXTexObj *pTexObj);
f32 GXGetTexObjLODBias(const GXTexObj *pTexObj);
GXBool GXGetTexObjBiasClamp(const GXTexObj *pTexObj);
GXBool GXGetTexObjEdgeLOD(const GXTexObj *pTexObj);
GXAnisotropy GXGetTexObjMaxAniso(const GXTexObj *pTexObj);
u32 GXGetTexObjTlut(const GXTexObj *pTexObj);
void *GXGetTexObjUserData(const GXTexObj *pTexObj);

u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, GXBool mipmap, u8 maxLod);
void GXLoadTexObjPreLoaded(const GXTexObj *pTexObj, const GXTexRegion *pRegion, GXTexMapID map);
void GXLoadTexObj(GXTexObj *pTexObj, GXTexMapID map);

void GXInitTlutObj(GXTlutObj *pTlutObj, void *pLut, GXTlutFmt format, u16 numEntries);
void GXGetTlutObjAll(const GXTlutObj *pTlutObj, void **pData, GXTlutFmt *format, u16 *numEntries);
void *GXGetTlutObjData(const GXTlutObj *pTlutObj);
GXTlutFmt GXGetTlutObjFmt(const GXTlutObj *pTlutObj);
u16 GXGetTlutObjNumEntries(const GXTlutObj *pTlutObj);
void GXLoadTlut(const GXTlutObj *pTlutObj, u32 tlut_name);

void GXInitTexCacheRegion(
    GXTexRegion *pRegion, u8 is32bMipmap, u32 tmemEven, GXTexCacheSize sizeEven, u32 tmemOdd,
    GXTexCacheSize sizeOdd
);
void GXInitTexPreLoadRegion(GXTexRegion *pRegion, u32 tmemEven, u32 sizeEven, u32 tmemOdd, u32 sizeOdd);
void GXGetTexRegionAll(
    const GXTexRegion *pRegion, u8 *isCached, u8 *is32bMipmap, u32 *tmemEven, u32 *sizeEven, u32 *tmemOdd,
    u32 *sizeOdd
);
void GXInitTlutRegion(GXTlutRegion *pRegion, u32 tmemAddr, GXTlutSize tlutSize);
void GXGetTlutRegionAll(const GXTlutRegion *pRegion, u32 *tmemAddr, GXTlutSize *tlutSize);
void GXInvalidateTexRegion(GXTexRegion *pRegion);
void GXInvalidateTexAll(void);
GXTexRegionCallback GXSetTexRegionCallback(GXTexRegionCallback callback);
GXTlutRegionCallback GXSetTlutRegionCallback(GXTlutRegionCallback callback);
void GXPreLoadEntireTexture(GXTexObj *pTexObj, GXTexRegion *pRegion);

void GXSetTexCoordScaleManually(GXTexCoordID coord, GXBool enable, u16 ss, u16 ts);
void GXSetTexCoordCylWrap(GXTexCoordID coord, u8 sEnable, u8 tEnable);
void GXSetTexCoordBias(GXTexCoordID coord, u8 sEnable, u8 tEnable);

#ifdef __cplusplus
}
#endif
#endif
