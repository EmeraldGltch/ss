#ifndef RVL_SDK_GX_DRAW_H
#define RVL_SDK_GX_DRAW_H
#include "common.h"
#ifdef __cplusplus
extern "C" {
#endif

void GXDrawCylinder(u8 sides);
void GXDrawSphere(u8 stacks, u8 sectors);
void GXDrawTorus(f32 rc, u8 numc, u8 numt);
void GXDrawCube(void);
void GXDrawDodeca(void);
void GXDrawOctahedron(void);
void GXDrawIcosahedron(void);
void GXDrawSphere1(u8 depth);
u32 GXGenNormalTable(u8 depth, f32 *table);
void GXDrawDone(void);
#ifdef __cplusplus
}
#endif
#endif
