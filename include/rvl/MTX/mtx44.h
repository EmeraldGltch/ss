#ifndef RVL_SDK_MTX_MTX44_H
#define RVL_SDK_MTX_MTX44_H
#include "common.h"
#include "rvl/MTX/mtx.h"


#ifdef __cplusplus
extern "C" {
#endif

void C_MTXFrustum(Mtx44, f32, f32, f32, f32, f32, f32);
void C_MTXPerspective(Mtx44, f32, f32, f32, f32);
void C_MTXOrtho(Mtx44, f32, f32, f32, f32, f32, f32);

void C_MTX44Identity(Mtx44);
void PSMTX44Identity(Mtx44);
void C_MTX44Copy(const Mtx44, Mtx44);
void PSMTX44Copy(const Mtx44, Mtx44);
void C_MTX44Concat(const Mtx44, const Mtx44, Mtx44);
void PSMTX44Concat(const Mtx44, const Mtx44, Mtx44);
void C_MTX44Transpose(const Mtx44, Mtx44);
void PSMTX44Transpose(const Mtx44, Mtx44);
u32 C_MTX44Inverse(const Mtx44, Mtx44);
void C_MTX44Trans(Mtx44, f32, f32, f32);
void PSMTX44Trans(Mtx44, f32, f32, f32);
void C_MTX44TransApply(const Mtx44, Mtx44, f32, f32, f32);
void PSMTX44TransApply(const Mtx44, Mtx44, f32, f32, f32);
void C_MTX44Scale(Mtx44, f32, f32, f32);
void PSMTX44Scale(Mtx44, f32, f32, f32);
void C_MTX44ScaleApply(const Mtx44, Mtx44, f32, f32, f32);
void PSMTX44ScaleApply(const Mtx44, Mtx44, f32, f32, f32);
void C_MTX44RotRad(Mtx44, char, f32);
void PSMTX44RotRad(Mtx44, char, f32);
void C_MTX44RotTrig(Mtx44, char, f32, f32);
void PSMTX44RotTrig(Mtx44, char, f32, f32);
void C_MTX44RotAxisRad(Mtx44, const Vec *, f32);
void PSMTX44RotAxisRad(Mtx44, const Vec *, f32);

#define MTXFrustum C_MTXFrustum
#define MTXPerspective C_MTXPerspective
#define MTXOrtho C_MTXOrtho

#ifdef __cplusplus
}
#endif
#endif
