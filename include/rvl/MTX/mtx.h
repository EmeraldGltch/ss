#ifndef RVL_SDK_MTX_MTX_H
#define RVL_SDK_MTX_MTX_H
#include "common.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef f32 Mtx[3][4];
typedef f32 Mtx44[4][4];

// do these belong in the sdk?
typedef f32 Mtx33[3][3];
typedef f32 Mtx23[2][3];
typedef f32 (*Mtx3P)[3];
typedef f32 (*MtxP)[4];
typedef f32 (*MtxPtr)[4];
typedef f32 (*Mtx44Ptr)[4];
typedef const f32 (*CMtxP)[4];
typedef f32 QuaternionP[4];

#define MTXDegToRad(deg) ((deg) * 0.017453292f)

typedef struct Vec {
    f32 x, y, z;
} Vec;


typedef struct Vec2 {
    f32 x, y;
} Vec2;

typedef struct Quaternion {
    f32 x, y, z, w;
} Quaternion;

#define MTXIdentity PSMTXIdentity
#define MTXCopy PSMTXCopy
#define MTXConcat PSMTXConcat
#define MTXConcatArray PSMTXConcatArray
#define MTXInverse PSMTXInverse
#define MTXTranspose PSMTXTranspose
#define MTXInverse PSMTXInverse
#define MTXInvXpose PSMTXInvXpose
#define MTXRotRad PSMTXRotRad
#define MTXRotTrig PSMTXRotTrig
#define MTXRotAxisRad PSMTXRotAxisRad
#define MTXTrans PSMTXTrans
#define MTXTransApply PSMTXTransApply
#define MTXScale PSMTXScale
#define MTXScaleApply PSMTXScaleApply
#define MTXQuat PSMTXQuat
#define MTXReflect PSMTXReflect

void C_MTXIdentity(Mtx);
void PSMTXIdentity(Mtx);
void C_MTXCopy(const Mtx, Mtx);
void PSMTXCopy(const Mtx, Mtx);
void C_MTXConcat(const Mtx, const Mtx, Mtx);
void PSMTXConcat(const Mtx, const Mtx, Mtx);
void C_MTXConcatArray(const Mtx, const Mtx *, Mtx *, u32);
void PSMTXConcatArray(const Mtx, const Mtx *, Mtx *, u32);
void C_MTXTranspose(const Mtx, Mtx);
void PSMTXTranspose(const Mtx, Mtx);
u32 C_MTXInverse(const Mtx, Mtx);
u32 PSMTXInverse(const Mtx, Mtx);
u32 C_MTXInvXpose(const Mtx, Mtx);
u32 PSMTXInvXpose(const Mtx, Mtx);
void C_MTXRotRad(Mtx, char, f32);
void PSMTXRotRad(Mtx, char, f32);
void C_MTXRotTrig(Mtx, char, f32, f32);
void PSMTXRotTrig(Mtx, char, f32, f32);
void C_MTXRotAxisRad(Mtx, const Vec *, f32);
void PSMTXRotAxisRad(Mtx, const Vec *, f32);
void C_MTXTrans(Mtx, f32, f32, f32);
void PSMTXTrans(Mtx, f32, f32, f32);
void C_MTXTransApply(const Mtx, Mtx, f32, f32, f32);
void PSMTXTransApply(const Mtx, Mtx, f32, f32, f32);
void C_MTXScale(Mtx, f32, f32, f32);
void PSMTXScale(Mtx, f32, f32, f32);
void C_MTXScaleApply(const Mtx, Mtx, f32, f32, f32);
void PSMTXScaleApply(const Mtx, Mtx, f32, f32, f32);
void C_MTXQuat(Mtx, const Quaternion *);
void PSMTXQuat(Mtx, const Quaternion *);
void C_MTXReflect(Mtx, const Vec *, const Vec *);
void PSMTXReflect(Mtx, const Vec *, const Vec *);

void C_MTXLookAt(Mtx, const Vec *, const Vec *, const Vec *);
void C_MTXLightFrustum(Mtx, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void C_MTXLightPerspective(Mtx, f32, f32, f32, f32, f32, f32);
void C_MTXLightOrtho(Mtx, f32, f32, f32, f32, f32, f32, f32, f32);

#ifdef __cplusplus
}
#endif
#endif
