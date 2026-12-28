/**
 * For more details, see:
 * https://www.gc-forever.com/yagcd/chap8.html#sec8
 * https://www.gc-forever.com/yagcd/chap5.html#sec5
 * https://github.com/dolphin-emu/dolphin/blob/master/Source/Core/VideoCommon/BPMemory.h
 * https://github.com/dolphin-emu/dolphin/blob/master/Source/Core/VideoCommon/XFMemory.h
 * https://github.com/dolphin-emu/dolphin/blob/master/Source/Core/VideoCommon/OpcodeDecoding.h
 * https://patents.google.com/patent/US6700586B1/en
 * https://patents.google.com/patent/US6639595B1/en
 * https://patents.google.com/patent/US7002591
 * https://patents.google.com/patent/US6697074
 */

#ifndef RVL_SDK_GX_HARDWARE_H
#define RVL_SDK_GX_HARDWARE_H
#include "rvl/GX/GXTypes.h"

#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

/************************************************************
 *
 *
 * GX FIFO
 *
 *
 ***********************************************************/

/**
 * FIFO write/gather pipe
 */
extern volatile union {
    // 1-byte
    char c;
    unsigned char uc;
    u8 u8;
    // 2-byte
    short s;
    unsigned short us;
    u16 u16;
    // 4-byte
    int i;
    unsigned int ui;
    u32 u32;
    void *p;
    float f;
    f32 f32;
    // 8-byte
    u64 u64;
} WGPIPE AT_ADDRESS(0xCC008000);


extern volatile void *__piReg;
extern volatile void *__cpReg;
extern volatile void *__peReg;
extern volatile void *__memReg;

#define GXFIFO_ADDR 0xCC008000

#define GX_WRITE_U8(data) (WGPIPE.u8 = (u8)(data))
#define GX_WRITE_U16(data) (WGPIPE.u16 = (u16)(data))
#define GX_WRITE_U32(data) (WGPIPE.u32 = (u32)(data))
#define GX_WRITE_F32(data) (WGPIPE.f32 = (f32)(data))

#define GX_WRITE_RAS_REG(data)                                                                                         \
    do {                                                                                                               \
        GX_WRITE_U8(GX_FIFO_CMD_LOAD_BP_REG);                                                                          \
        GX_WRITE_U32(data);                                                                                            \
    } while (0)

#define GX_WRITE_RA_REG(data) GX_WRITE_RAS_REG(data)

#define GX_WRITE_XF_REG(addr, data, idx)                                                                               \
    do {                                                                                                               \
        GX_WRITE_U8(GX_FIFO_CMD_LOAD_XF_REG);                                                                          \
        GX_WRITE_U32((addr) | ((idx) << 16));                                                                          \
        GX_WRITE_U32(data);                                                                                            \
    } while (0)

#define GX_WRITE_XF_REG_2(addr, data) GX_WRITE_XF_REG((addr) + 0x1000, data, 0)

#define GX_WRITE_XF_REG_F(addr, data)                                                                                  \
    do {                                                                                                               \
        GX_WRITE_U8(GX_FIFO_CMD_LOAD_XF_REG);                                                                          \
        GX_WRITE_U32(addr);                                                                                            \
        GX_WRITE_F32(data);                                                                                            \
    } while (0)

#define GX_WRITE_CP_STRM_REG(reg, idx, data)                                                                           \
    do {                                                                                                               \
        GX_WRITE_U8(GX_FIFO_CMD_LOAD_CP_REG);                                                                          \
        GX_WRITE_U8((reg) | (idx));                                                                                    \
        GX_WRITE_U32(data);                                                                                            \
    } while (0)

#define GX_WRITE_CP_STRM_REG_alt(reg, idx, data, line) GX_WRITE_CP_STRM_REG(reg, idx, data)
#define GX_WRITE_CP_STRM_REG_alt2(reg, idx, data, line) GX_WRITE_CP_STRM_REG(reg, idx, data)
#define GX_WRITE_CP_STRM_REG_alt3(reg, idx, data, line) GX_WRITE_CP_STRM_REG(reg, idx, data)

#define GX_WRITE_SOME_REG4(a, b, c, d)                                                                                 \
    do {                                                                                                               \
        GX_WRITE_U8(a);                                                                                                \
        GX_WRITE_U8(b);                                                                                                \
        GX_WRITE_U32(c);                                                                                               \
    } while (0)

#define GX_PHY_ADDR(x) ((u32)(x) & 0x3FFFFFFF)

#define GX_CP_REG_READ_U16(reg) (*(volatile u16 *)((u8 *)__cpReg + (reg)))
#define GX_CP_REG_WRITE_U16(reg, data) (*(volatile u16 *)((u8 *)__cpReg + (reg)) = (u16)(data))
#define GX_PI_REG_READ_U32(reg) (*(volatile u32 *)((u8 *)__piReg + (reg)))
#define GX_PI_REG_WRITE_U32(reg, data) (*(volatile u32 *)((u8 *)__piReg + (reg)) = (u32)(data))

#define GX_GET_CP_REG(idx) (((volatile u16 *)__cpReg)[(idx)])
#define GX_SET_CP_REG(idx, data) (((volatile u16 *)__cpReg)[(idx)] = (u16)(data))
#define GX_GET_PE_REG(idx) (((volatile u16 *)__peReg)[(idx)])
#define GX_SET_PE_REG(idx, data) (((volatile u16 *)__peReg)[(idx)] = (u16)(data))
#define GX_GET_PI_REG(idx) (((volatile u32 *)__piReg)[(idx)])
#define GX_SET_PI_REG(idx, data) (((volatile u32 *)__piReg)[(idx)] = (u32)(data))
#define GX_SET_MEM_REG(idx, data) (((volatile u16 *)__memReg)[(idx)] = (u16)(data))

#define __GXReadMEMCounterU32(hi, lo) ((((u32)((volatile u16 *)__memReg)[(hi)]) << 16) | ((u16)((volatile u16 *)__memReg)[(lo)]))
#define __GXReadCPCounterU32(hi, lo) (((u32)GX_GET_CP_REG(hi) << 16) | GX_GET_CP_REG(lo))
#define __GXReadPECounterU32(hi, lo) (((u32)GX_GET_PE_REG(hi) << 16) | GX_GET_PE_REG(lo))

#define MEMPERF_ZERO 0
#define STALLPERF_ZERO 0

#define CP_REG_ENABLE(a, b, c, d, e, f) (0)
#define CP_REG_CLR(a, b, c) (((a) & 1) | (((b) & 1) << 1) | (((c) & 1) << 2))
#define CP_REG_MEMPERFSEL(x) (x)

#define PI_REG_CPBAS 0x0C
#define PI_REG_CPTOP 0x10
#define PI_REG_CPWRT 0x14
#define PI_CPWRT_REG_CPWRT_MASK 0x003FFFE0
#define PI_CPWRT_REG_CPWRAP_MASK 0x04000000

/**
 * FIFO commands
 */
typedef enum {
    GX_FIFO_CMD_NOOP = 0x00,

    GX_FIFO_CMD_LOAD_BP_REG = 0x61,
    GX_FIFO_CMD_LOAD_CP_REG = 0x08,
    GX_FIFO_CMD_LOAD_XF_REG = 0x10,

    GX_FIFO_CMD_LOAD_INDX_A = 0x20,
    GX_FIFO_CMD_LOAD_INDX_B = 0x28,
    GX_FIFO_CMD_LOAD_INDX_C = 0x30,
    GX_FIFO_CMD_LOAD_INDX_D = 0x38,

    GX_FIFO_CMD_CALL_DL = 0x40,
    GX_FIFO_CMD_INVAL_VTX = 0x48
} GXFifoCmd;

#define __GX_FIFO_SET_LOAD_INDX_DST(reg, x) ((reg) = GX_BITSET(reg, 20, 12, x))
#define __GX_FIFO_SET_LOAD_INDX_NELEM(reg, x) ((reg) = GX_BITSET(reg, 16, 4, x))
#define __GX_FIFO_SET_LOAD_INDX_INDEX(reg, x) ((reg) = GX_BITSET(reg, 0, 16, x))

#define __GX_FIFO_LOAD_INDX(reg, dst, nelem, index)                                                                    \
    {                                                                                                                  \
        u32 cmd = 0;                                                                                                   \
        __GX_FIFO_SET_LOAD_INDX_DST(cmd, dst);                                                                         \
        __GX_FIFO_SET_LOAD_INDX_NELEM(cmd, nelem);                                                                     \
        __GX_FIFO_SET_LOAD_INDX_INDEX(cmd, index);                                                                     \
        WGPIPE.c = reg;                                                                                                \
        WGPIPE.i = cmd;                                                                                                \
    }

#define GX_FIFO_LOAD_INDX_A(dst, nelem, index) __GX_FIFO_LOAD_INDX(GX_FIFO_CMD_LOAD_INDX_A, dst, nelem, index)

#define GX_FIFO_LOAD_INDX_B(dst, nelem, index) __GX_FIFO_LOAD_INDX(GX_FIFO_CMD_LOAD_INDX_B, dst, nelem, index)

#define GX_FIFO_LOAD_INDX_C(dst, nelem, index) __GX_FIFO_LOAD_INDX(GX_FIFO_CMD_LOAD_INDX_C, dst, nelem, index)

#define GX_FIFO_LOAD_INDX_D(dst, nelem, index) __GX_FIFO_LOAD_INDX(GX_FIFO_CMD_LOAD_INDX_D, dst, nelem, index)

/************************************************************
 *
 *
 * GX Blitting Processor (BP)
 *
 *
 ***********************************************************/

/**
 * Load immediate value into BP register
 */
#define GX_BP_LOAD_REG(data)                                                                                           \
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;                                                                                \
    WGPIPE.i = (data);

/**
 * Set BP command opcode (first 8 bits)
 */
#define GX_BP_SET_OPCODE(cmd, opcode) (cmd) = GX_BITSET(cmd, 0, 8, (opcode))

#define GX_BP_OPCODE_SHIFT 24
#define GX_BP_CMD_SZ (sizeof(u8) + sizeof(u32))

/************************************************************
 *
 *
 * GX Command Processor (CP)
 *
 *
 ***********************************************************/

/**
 * Load immediate value into CP register
 */
#define GX_CP_LOAD_REG(addr, data)                                                                                     \
    WGPIPE.c = GX_FIFO_CMD_LOAD_CP_REG;                                                                                \
    WGPIPE.c = (addr);                                                                                                 \
    WGPIPE.i = (data);

#define GX_CP_CMD_SZ (sizeof(u8) + sizeof(u8) + sizeof(u32))

/************************************************************
 *
 *
 * GX Transform Unit (XF)
 *
 *
 ***********************************************************/

/**
 * XF memory
 */
typedef enum {
    GX_XF_MEM_POSMTX = 0x0000,
    GX_XF_MEM_NRMMTX = 0x0400,
    GX_XF_MEM_DUALTEXMTX = 0x0500,
    GX_XF_MEM_LIGHTOBJ = 0x0600
} GXXfMem;

/**
 * Header for an XF register load
 */
#define GX_XF_LOAD_REG_HDR(addr)                                                                                       \
    WGPIPE.c = GX_FIFO_CMD_LOAD_XF_REG;                                                                                \
    WGPIPE.i = (addr);

/**
 * Load immediate value into XF register
 */
#define GX_XF_LOAD_REG(addr, data)                                                                                     \
    GX_XF_LOAD_REG_HDR(addr);                                                                                          \
    WGPIPE.i = (data);

#define GX_XF_CMD_SZ (sizeof(u8) + sizeof(u32) + sizeof(u32))

/**
 * Load immediate values into multiple XF registers
 */
#define GX_XF_LOAD_REGS(size, addr)                                                                                    \
    {                                                                                                                  \
        u32 cmd = 0;                                                                                                   \
        cmd |= (addr);                                                                                                 \
        cmd |= (size) << 16;                                                                                           \
        GX_XF_LOAD_REG_HDR(cmd);                                                                                       \
    }

/**
 * Enums for Tex0-Tex7 register fields
 */
typedef enum {
    GX_XF_TEX_PROJ_ST, // (s,t): texmul is 2x4
    GX_XF_TEX_PROJ_STQ // (s,t,q): texmul is 3x4
} GXXfTexProj;

typedef enum {
    GX_XF_TEX_FORM_AB11, // (A, B, 1.0, 1.0) (used for regular texture source)
    GX_XF_TEX_FORM_ABC1  // (A, B, C, 1.0) (used for geometry or normal source)
} GXXfTexForm;

typedef enum {
    GX_XF_TG_REGULAR, // Regular transformation (transform incoming data)
    GX_XF_TG_BUMP,    // Texgen bump mapping

    GX_XF_TG_CLR0, // Color texgen: (s,t)=(r,g:b) (g and b are concatenated),
                   // color0

    GX_XF_TG_CLR1 // Color texgen: (s,t)=(r,g:b) (g and b are concatenated),
                  // color1
} GXXfTexGen;

/**
 * Misc. hardware enums
 */
typedef enum {
    GX_RAS_COLOR0A0,
    GX_RAS_COLOR1A1,
    GX_RAS_ALPHA_BUMP = 5,
    GX_RAS_ALPHA_BUMPN,
    GX_RAS_COLOR_ZERO,

    GX_RAS_MAX_CHANNEL
} GXRasChannelID;

typedef enum {
    GX_TEVREG_COLOR,
    GX_TEVREG_KONST,
} GXTevRegType;

#define SC_SET_FIELD(line, reg, size, shift, val) ((reg) = GX_BITSET((reg), 32 - (shift) - (size), size, val))

/* CP register addresses */
#define CP_STATUS 0x00
#define CP_ENABLE 0x02
#define CP_CLR 0x04
#define CP_FIFO_BASEL 0x20
#define CP_FIFO_BASEH 0x22
#define CP_FIFO_TOPL 0x24
#define CP_FIFO_TOPH 0x26
#define CP_FIFO_HICNTL 0x28
#define CP_FIFO_HICNTH 0x2A
#define CP_FIFO_LOCNTL 0x2C
#define CP_FIFO_LOCNTH 0x2E
#define CP_FIFO_COUNTL 0x30
#define CP_FIFO_COUNTH 0x32
#define CP_FIFO_WPTRL 0x34
#define CP_FIFO_WPTRH 0x36
#define CP_FIFO_RPTRL 0x38
#define CP_FIFO_RPTRH 0x3A
#define CP_FIFO_BRKL 0x3C
#define CP_FIFO_BRKH 0x3E
#define CP_VCD_LO 0x50
#define CP_VCD_HI 0x60
#define CP_VAT_A 0x70
#define CP_VAT_B 0x80
#define CP_VAT_C 0x90
#define CP_ARRAY_BASE 0xA0
#define CP_ARRAY_STRIDE 0xB0
#define CP_STAT_SEL 0x20
#define CP_MEMPERF_SEL 0x06

#define CP_VCD_REG_HI_TEXALL_MASK 0x0000FFFF
#define CP_VCD_REG_HI_TEXALL_SHIFT 0
#define CP_VCD_REG_LO_COLALL_MASK 0x0001E000
#define CP_VCD_REG_LO_COLALL_SHIFT 13

#define SC_CP_MATIDX_REG_A_SET_TEX0IDX(line, reg, v) GX_CP_SET_MATRIXINDEXA_TEX0(reg, v)
#define SC_CP_MATIDX_REG_A_SET_TEX1IDX(line, reg, v) GX_CP_SET_MATRIXINDEXA_TEX1(reg, v)
#define SC_CP_MATIDX_REG_A_SET_TEX2IDX(line, reg, v) GX_CP_SET_MATRIXINDEXA_TEX2(reg, v)
#define SC_CP_MATIDX_REG_A_SET_TEX3IDX(line, reg, v) GX_CP_SET_MATRIXINDEXA_TEX3(reg, v)
#define SC_CP_MATIDX_REG_B_SET_TEX4IDX(line, reg, v) GX_CP_SET_MATRIXINDEXB_TEX4(reg, v)
#define SC_CP_MATIDX_REG_B_SET_TEX5IDX(line, reg, v) GX_CP_SET_MATRIXINDEXB_TEX5(reg, v)
#define SC_CP_MATIDX_REG_B_SET_TEX6IDX(line, reg, v) GX_CP_SET_MATRIXINDEXB_TEX6(reg, v)
#define SC_CP_MATIDX_REG_B_SET_TEX7IDX(line, reg, v) GX_CP_SET_MATRIXINDEXB_TEX7(reg, v)

#define SC_CP_VCD_REG_LO_SET_PMIDX(line, reg, v) GX_CP_SET_VCD_LO_POSMATIDX(reg, v)
#define SC_CP_VCD_REG_LO_SET_T0MIDX(line, reg, v) GX_CP_SET_VCD_LO_TEX0MATIDX(reg, v)
#define SC_CP_VCD_REG_LO_SET_T1MIDX(line, reg, v) GX_CP_SET_VCD_LO_TEX1MATIDX(reg, v)
#define SC_CP_VCD_REG_LO_SET_T2MIDX(line, reg, v) GX_CP_SET_VCD_LO_TEX2MATIDX(reg, v)
#define SC_CP_VCD_REG_LO_SET_T3MIDX(line, reg, v) GX_CP_SET_VCD_LO_TEX3MATIDX(reg, v)
#define SC_CP_VCD_REG_LO_SET_T4MIDX(line, reg, v) GX_CP_SET_VCD_LO_TEX4MATIDX(reg, v)
#define SC_CP_VCD_REG_LO_SET_T5MIDX(line, reg, v) GX_CP_SET_VCD_LO_TEX5MATIDX(reg, v)
#define SC_CP_VCD_REG_LO_SET_T6MIDX(line, reg, v) GX_CP_SET_VCD_LO_TEX6MATIDX(reg, v)
#define SC_CP_VCD_REG_LO_SET_T7MIDX(line, reg, v) GX_CP_SET_VCD_LO_TEX7MATIDX(reg, v)
#define SC_CP_VCD_REG_LO_SET_POS(line, reg, v) GX_CP_SET_VCD_LO_POSITION(reg, v)
#define SC_CP_VCD_REG_LO_SET_NRM(line, reg, v) GX_CP_SET_VCD_LO_NORMAL(reg, v)
#define SC_CP_VCD_REG_LO_SET_COL0(line, reg, v) GX_CP_SET_VCD_LO_COLORDIFFUSED(reg, v)
#define SC_CP_VCD_REG_LO_SET_COL1(line, reg, v) GX_CP_SET_VCD_LO_COLORSPECULAR(reg, v)
#define SC_CP_VCD_REG_HI_SET_TEX0(line, reg, v) GX_CP_SET_VCD_HI_TEX0COORD(reg, v)
#define SC_CP_VCD_REG_HI_SET_TEX1(line, reg, v) GX_CP_SET_VCD_HI_TEX1COORD(reg, v)
#define SC_CP_VCD_REG_HI_SET_TEX2(line, reg, v) GX_CP_SET_VCD_HI_TEX2COORD(reg, v)
#define SC_CP_VCD_REG_HI_SET_TEX3(line, reg, v) GX_CP_SET_VCD_HI_TEX3COORD(reg, v)
#define SC_CP_VCD_REG_HI_SET_TEX4(line, reg, v) GX_CP_SET_VCD_HI_TEX4COORD(reg, v)
#define SC_CP_VCD_REG_HI_SET_TEX5(line, reg, v) GX_CP_SET_VCD_HI_TEX5COORD(reg, v)
#define SC_CP_VCD_REG_HI_SET_TEX6(line, reg, v) GX_CP_SET_VCD_HI_TEX6COORD(reg, v)
#define SC_CP_VCD_REG_HI_SET_TEX7(line, reg, v) GX_CP_SET_VCD_HI_TEX7COORD(reg, v)

#define CP_VCD_REG_LO_GET_PMIDX(reg) GX_CP_GET_VCD_LO_POSMATIDX(reg)
#define CP_VCD_REG_LO_GET_T0MIDX(reg) GX_CP_GET_VCD_LO_TEX0MATIDX(reg)
#define CP_VCD_REG_LO_GET_T1MIDX(reg) GX_CP_GET_VCD_LO_TEX1MATIDX(reg)
#define CP_VCD_REG_LO_GET_T2MIDX(reg) GX_CP_GET_VCD_LO_TEX2MATIDX(reg)
#define CP_VCD_REG_LO_GET_T3MIDX(reg) GX_CP_GET_VCD_LO_TEX3MATIDX(reg)
#define CP_VCD_REG_LO_GET_T4MIDX(reg) GX_CP_GET_VCD_LO_TEX4MATIDX(reg)
#define CP_VCD_REG_LO_GET_T5MIDX(reg) GX_CP_GET_VCD_LO_TEX5MATIDX(reg)
#define CP_VCD_REG_LO_GET_T6MIDX(reg) GX_CP_GET_VCD_LO_TEX6MATIDX(reg)
#define CP_VCD_REG_LO_GET_T7MIDX(reg) GX_CP_GET_VCD_LO_TEX7MATIDX(reg)
#define CP_VCD_REG_LO_GET_POS(reg) GX_CP_GET_VCD_LO_POSITION(reg)
#define CP_VCD_REG_LO_GET_NRM(reg) GX_CP_GET_VCD_LO_NORMAL(reg)
#define CP_VCD_REG_LO_GET_COL0(reg) GX_CP_GET_VCD_LO_COLORDIFFUSED(reg)
#define CP_VCD_REG_LO_GET_COL1(reg) GX_CP_GET_VCD_LO_COLORSPECULAR(reg)
#define CP_VCD_REG_HI_GET_TEX0(reg) GX_CP_GET_VCD_HI_TEX0COORD(reg)
#define CP_VCD_REG_HI_GET_TEX1(reg) GX_CP_GET_VCD_HI_TEX1COORD(reg)
#define CP_VCD_REG_HI_GET_TEX2(reg) GX_CP_GET_VCD_HI_TEX2COORD(reg)
#define CP_VCD_REG_HI_GET_TEX3(reg) GX_CP_GET_VCD_HI_TEX3COORD(reg)
#define CP_VCD_REG_HI_GET_TEX4(reg) GX_CP_GET_VCD_HI_TEX4COORD(reg)
#define CP_VCD_REG_HI_GET_TEX5(reg) GX_CP_GET_VCD_HI_TEX5COORD(reg)
#define CP_VCD_REG_HI_GET_TEX6(reg) GX_CP_GET_VCD_HI_TEX6COORD(reg)
#define CP_VCD_REG_HI_GET_TEX7(reg) GX_CP_GET_VCD_HI_TEX7COORD(reg)

#define SC_CP_VAT_REG_A_SET_POSCNT(line, reg, v) GX_CP_SET_VAT_GROUP0_POS_CNT(reg, v)
#define SC_CP_VAT_REG_A_SET_POSFMT(line, reg, v) GX_CP_SET_VAT_GROUP0_POS_TYPE(reg, v)
#define SC_CP_VAT_REG_A_SET_POSSHFT(line, reg, v) GX_CP_SET_VAT_GROUP0_POS_SHIFT(reg, v)
#define SC_CP_VAT_REG_A_SET_NRMCNT(line, reg, v) GX_CP_SET_VAT_GROUP0_NRM_CNT(reg, v)
#define SC_CP_VAT_REG_A_SET_NRMFMT(line, reg, v) GX_CP_SET_VAT_GROUP0_NRM_TYPE(reg, v)
#define SC_CP_VAT_REG_A_SET_NORMALINDEX3(line, reg, v) GX_CP_SET_VAT_GROUP0_NORMALINDEX3(reg, v)
#define SC_CP_VAT_REG_A_SET_COL0CNT(line, reg, v) GX_CP_SET_VAT_GROUP0_COLORDIFF_CNT(reg, v)
#define SC_CP_VAT_REG_A_SET_COL0FMT(line, reg, v) GX_CP_SET_VAT_GROUP0_COLORDIFF_TYPE(reg, v)
#define SC_CP_VAT_REG_A_SET_COL1CNT(line, reg, v) GX_CP_SET_VAT_GROUP0_COLORSPEC_CNT(reg, v)
#define SC_CP_VAT_REG_A_SET_COL1FMT(line, reg, v) GX_CP_SET_VAT_GROUP0_COLORSPEC_TYPE(reg, v)
#define SC_CP_VAT_REG_A_SET_TEX0CNT(line, reg, v) GX_CP_SET_VAT_GROUP0_TXC0_CNT(reg, v)
#define SC_CP_VAT_REG_A_SET_TEX0FMT(line, reg, v) GX_CP_SET_VAT_GROUP0_TXC0_TYPE(reg, v)
#define SC_CP_VAT_REG_A_SET_TEX0SHFT(line, reg, v) GX_CP_SET_VAT_GROUP0_TXC0_SHIFT(reg, v)
#define SC_CP_VAT_REG_A_SET_BYTEDEQUANT(line, reg, v) GX_CP_SET_VAT_GROUP0_BYTEDEQUANT(reg, v)
#define SC_CP_VAT_REG_B_SET_TEX1CNT(line, reg, v) GX_CP_SET_VAT_GROUP1_TXC1_CNT(reg, v)
#define SC_CP_VAT_REG_B_SET_TEX1FMT(line, reg, v) GX_CP_SET_VAT_GROUP1_TXC1_TYPE(reg, v)
#define SC_CP_VAT_REG_B_SET_TEX1SHFT(line, reg, v) GX_CP_SET_VAT_GROUP1_TXC1_SHIFT(reg, v)
#define SC_CP_VAT_REG_B_SET_TEX2CNT(line, reg, v) GX_CP_SET_VAT_GROUP1_TXC2_CNT(reg, v)
#define SC_CP_VAT_REG_B_SET_TEX2FMT(line, reg, v) GX_CP_SET_VAT_GROUP1_TXC2_TYPE(reg, v)
#define SC_CP_VAT_REG_B_SET_TEX2SHFT(line, reg, v) GX_CP_SET_VAT_GROUP1_TXC2_SHIFT(reg, v)
#define SC_CP_VAT_REG_B_SET_TEX3CNT(line, reg, v) GX_CP_SET_VAT_GROUP1_TXC3_CNT(reg, v)
#define SC_CP_VAT_REG_B_SET_TEX3FMT(line, reg, v) GX_CP_SET_VAT_GROUP1_TXC3_TYPE(reg, v)
#define SC_CP_VAT_REG_B_SET_TEX3SHFT(line, reg, v) GX_CP_SET_VAT_GROUP1_TXC3_SHIFT(reg, v)
#define SC_CP_VAT_REG_B_SET_TEX4CNT(line, reg, v) GX_CP_SET_VAT_GROUP1_TXC4_CNT(reg, v)
#define SC_CP_VAT_REG_B_SET_TEX4FMT(line, reg, v) GX_CP_SET_VAT_GROUP1_TXC4_TYPE(reg, v)
#define SC_CP_VAT_REG_B_SET_VCACHE_ENHANCE(line, reg, v) ((reg) = GX_BITSET((reg), 0, 1, v))
#define SC_CP_VAT_REG_C_SET_TEX4SHFT(line, reg, v) GX_CP_SET_VAT_GROUP2_TXC4_SHIFT(reg, v)
#define SC_CP_VAT_REG_C_SET_TEX5CNT(line, reg, v) GX_CP_SET_VAT_GROUP2_TXC5_CNT(reg, v)
#define SC_CP_VAT_REG_C_SET_TEX5FMT(line, reg, v) GX_CP_SET_VAT_GROUP2_TXC5_TYPE(reg, v)
#define SC_CP_VAT_REG_C_SET_TEX5SHFT(line, reg, v) GX_CP_SET_VAT_GROUP2_TXC5_SHIFT(reg, v)
#define SC_CP_VAT_REG_C_SET_TEX6CNT(line, reg, v) GX_CP_SET_VAT_GROUP2_TXC6_CNT(reg, v)
#define SC_CP_VAT_REG_C_SET_TEX6FMT(line, reg, v) GX_CP_SET_VAT_GROUP2_TXC6_TYPE(reg, v)
#define SC_CP_VAT_REG_C_SET_TEX6SHFT(line, reg, v) GX_CP_SET_VAT_GROUP2_TXC6_SHIFT(reg, v)
#define SC_CP_VAT_REG_C_SET_TEX7CNT(line, reg, v) GX_CP_SET_VAT_GROUP2_TXC7_CNT(reg, v)
#define SC_CP_VAT_REG_C_SET_TEX7FMT(line, reg, v) GX_CP_SET_VAT_GROUP2_TXC7_TYPE(reg, v)
#define SC_CP_VAT_REG_C_SET_TEX7SHFT(line, reg, v) GX_CP_SET_VAT_GROUP2_TXC7_SHIFT(reg, v)

#define CP_VAT_REG_A_GET_POSCNT(reg) GX_CP_GET_VAT_GROUP0_POS_CNT(reg)
#define CP_VAT_REG_A_GET_POSFMT(reg) GX_CP_GET_VAT_GROUP0_POS_TYPE(reg)
#define CP_VAT_REG_A_GET_POSSHFT(reg) GX_CP_GET_VAT_GROUP0_POS_SHIFT(reg)
#define CP_VAT_REG_A_GET_NRMCNT(reg) GX_CP_GET_VAT_GROUP0_NRM_CNT(reg)
#define CP_VAT_REG_A_GET_NRMFMT(reg) GX_CP_GET_VAT_GROUP0_NRM_TYPE(reg)
#define CP_VAT_REG_A_GET_NORMALINDEX3(reg) GX_CP_GET_VAT_GROUP0_NORMALINDEX3(reg)
#define CP_VAT_REG_A_GET_COL0CNT(reg) GX_CP_GET_VAT_GROUP0_COLORDIFF_CNT(reg)
#define CP_VAT_REG_A_GET_COL0FMT(reg) GX_CP_GET_VAT_GROUP0_COLORDIFF_TYPE(reg)
#define CP_VAT_REG_A_GET_COL1CNT(reg) GX_CP_GET_VAT_GROUP0_COLORSPEC_CNT(reg)
#define CP_VAT_REG_A_GET_COL1FMT(reg) GX_CP_GET_VAT_GROUP0_COLORSPEC_TYPE(reg)
#define CP_VAT_REG_A_GET_TEX0CNT(reg) GX_CP_GET_VAT_GROUP0_TXC0_CNT(reg)
#define CP_VAT_REG_A_GET_TEX0FMT(reg) GX_CP_GET_VAT_GROUP0_TXC0_TYPE(reg)
#define CP_VAT_REG_A_GET_TEX0SHFT(reg) GX_CP_GET_VAT_GROUP0_TXC0_SHIFT(reg)
#define CP_VAT_REG_B_GET_TEX1CNT(reg) GX_CP_GET_VAT_GROUP1_TXC1_CNT(reg)
#define CP_VAT_REG_B_GET_TEX1FMT(reg) GX_CP_GET_VAT_GROUP1_TXC1_TYPE(reg)
#define CP_VAT_REG_B_GET_TEX1SHFT(reg) GX_CP_GET_VAT_GROUP1_TXC1_SHIFT(reg)
#define CP_VAT_REG_B_GET_TEX2CNT(reg) GX_CP_GET_VAT_GROUP1_TXC2_CNT(reg)
#define CP_VAT_REG_B_GET_TEX2FMT(reg) GX_CP_GET_VAT_GROUP1_TXC2_TYPE(reg)
#define CP_VAT_REG_B_GET_TEX2SHFT(reg) GX_CP_GET_VAT_GROUP1_TXC2_SHIFT(reg)
#define CP_VAT_REG_B_GET_TEX3CNT(reg) GX_CP_GET_VAT_GROUP1_TXC3_CNT(reg)
#define CP_VAT_REG_B_GET_TEX3FMT(reg) GX_CP_GET_VAT_GROUP1_TXC3_TYPE(reg)
#define CP_VAT_REG_B_GET_TEX3SHFT(reg) GX_CP_GET_VAT_GROUP1_TXC3_SHIFT(reg)
#define CP_VAT_REG_B_GET_TEX4CNT(reg) GX_CP_GET_VAT_GROUP1_TXC4_CNT(reg)
#define CP_VAT_REG_B_GET_TEX4FMT(reg) GX_CP_GET_VAT_GROUP1_TXC4_TYPE(reg)
#define CP_VAT_REG_C_GET_TEX4SHFT(reg) GX_CP_GET_VAT_GROUP2_TXC4_SHIFT(reg)
#define CP_VAT_REG_C_GET_TEX5CNT(reg) GX_CP_GET_VAT_GROUP2_TXC5_CNT(reg)
#define CP_VAT_REG_C_GET_TEX5FMT(reg) GX_CP_GET_VAT_GROUP2_TXC5_TYPE(reg)
#define CP_VAT_REG_C_GET_TEX5SHFT(reg) GX_CP_GET_VAT_GROUP2_TXC5_SHIFT(reg)
#define CP_VAT_REG_C_GET_TEX6CNT(reg) GX_CP_GET_VAT_GROUP2_TXC6_CNT(reg)
#define CP_VAT_REG_C_GET_TEX6FMT(reg) GX_CP_GET_VAT_GROUP2_TXC6_TYPE(reg)
#define CP_VAT_REG_C_GET_TEX6SHFT(reg) GX_CP_GET_VAT_GROUP2_TXC6_SHIFT(reg)
#define CP_VAT_REG_C_GET_TEX7CNT(reg) GX_CP_GET_VAT_GROUP2_TXC7_CNT(reg)
#define CP_VAT_REG_C_GET_TEX7FMT(reg) GX_CP_GET_VAT_GROUP2_TXC7_TYPE(reg)
#define CP_VAT_REG_C_GET_TEX7SHFT(reg) GX_CP_GET_VAT_GROUP2_TXC7_SHIFT(reg)

#define SC_CP_REG_ENABLE_SET_FIFORD(line, reg, v) SC_SET_FIELD(line, reg, 1, 0, v)
#define SC_CP_REG_ENABLE_SET_WRPTRINC(line, reg, v) SC_SET_FIELD(line, reg, 1, 1, v)
#define SC_CP_REG_ENABLE_SET_OVFLINT(line, reg, v) SC_SET_FIELD(line, reg, 1, 2, v)
#define SC_CP_REG_ENABLE_SET_UNFLINT(line, reg, v) SC_SET_FIELD(line, reg, 1, 3, v)
#define SC_CP_REG_ENABLE_SET_FIFOBRK(line, reg, v) SC_SET_FIELD(line, reg, 1, 4, v)
#define SC_CP_REG_ENABLE_SET_FIFOBRKINT(line, reg, v) SC_SET_FIELD(line, reg, 1, 5, v)
#define SC_CP_REG_CLR_SET_OVFLINT(line, reg, v) SC_SET_FIELD(line, reg, 1, 0, v)
#define SC_CP_REG_CLR_SET_UNFLINT(line, reg, v) SC_SET_FIELD(line, reg, 1, 1, v)
#define SC_CP_STAT_SEL_REG_SET_STALLPERF_SEL(line, reg, v) SC_SET_FIELD(line, reg, 4, 4, v)

#define CP_REG_ENABLE_GET_FIFORD(reg) GET_REG_FIELD(reg, 1, 0)
#define CP_REG_ENABLE_GET_WRPTRINC(reg) GET_REG_FIELD(reg, 1, 1)
#define CP_REG_ENABLE_GET_OVFLINT(reg) GET_REG_FIELD(reg, 1, 2)
#define CP_REG_ENABLE_GET_UNFLINT(reg) GET_REG_FIELD(reg, 1, 3)
#define CP_REG_ENABLE_GET_FIFOBRK(reg) GET_REG_FIELD(reg, 1, 4)
#define CP_REG_ENABLE_GET_FIFOBRKINT(reg) GET_REG_FIELD(reg, 1, 5)
#define CP_REG_STATUS_GET_OVFL(reg) GET_REG_FIELD(reg, 1, 0)
#define CP_REG_STATUS_GET_UNFL(reg) GET_REG_FIELD(reg, 1, 1)
#define CP_REG_STATUS_GET_FIFO_RDIDLE(reg) GET_REG_FIELD(reg, 1, 2)
#define CP_REG_STATUS_GET_CPIDLE(reg) GET_REG_FIELD(reg, 1, 3)
#define CP_REG_STATUS_GET_FIFOBRK(reg) GET_REG_FIELD(reg, 1, 4)

/* BP register fields */
#define SC_BP_CMD_SET_BT(line, reg, v) SC_SET_FIELD(line, reg, 2, 0, v)
#define SC_BP_CMD_SET_FMT(line, reg, v) SC_SET_FIELD(line, reg, 2, 2, v)
#define SC_BP_CMD_SET_BIAS(line, reg, v) SC_SET_FIELD(line, reg, 3, 4, v)
#define SC_BP_CMD_SET_BS(line, reg, v) SC_SET_FIELD(line, reg, 2, 7, v)
#define SC_BP_CMD_SET_M(line, reg, v) SC_SET_FIELD(line, reg, 4, 9, v)
#define SC_BP_CMD_SET_SW(line, reg, v) SC_SET_FIELD(line, reg, 3, 13, v)
#define SC_BP_CMD_SET_TW(line, reg, v) SC_SET_FIELD(line, reg, 3, 16, v)
#define SC_BP_CMD_SET_LB(line, reg, v) SC_SET_FIELD(line, reg, 1, 19, v)
#define SC_BP_CMD_SET_FB(line, reg, v) SC_SET_FIELD(line, reg, 1, 20, v)
#define SC_BP_CMD_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)

#define SC_BP_MTXA_SET_MA(line, reg, v) SC_SET_FIELD(line, reg, 11, 0, v)
#define SC_BP_MTXA_SET_MB(line, reg, v) SC_SET_FIELD(line, reg, 11, 11, v)
#define SC_BP_MTXA_SET_S(line, reg, v) SC_SET_FIELD(line, reg, 2, 22, v)
#define SC_BP_MTXA_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_BP_MTXB_SET_MC(line, reg, v) SC_SET_FIELD(line, reg, 11, 0, v)
#define SC_BP_MTXB_SET_MD(line, reg, v) SC_SET_FIELD(line, reg, 11, 11, v)
#define SC_BP_MTXB_SET_S(line, reg, v) SC_SET_FIELD(line, reg, 2, 22, v)
#define SC_BP_MTXB_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_BP_MTXC_SET_ME(line, reg, v) SC_SET_FIELD(line, reg, 11, 0, v)
#define SC_BP_MTXC_SET_MF(line, reg, v) SC_SET_FIELD(line, reg, 11, 11, v)
#define SC_BP_MTXC_SET_S(line, reg, v) SC_SET_FIELD(line, reg, 2, 22, v)
#define SC_BP_MTXC_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)

#define SC_BP_IMASK_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_RAS1_IREF_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_RAS1_TREF_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_RAS1_TREF_SET_TI0(line, reg, v) GX_BP_SET_RAS1_TREF_TEXMAP_EVEN(reg, v)
#define SC_RAS1_TREF_SET_TI1(line, reg, v) GX_BP_SET_RAS1_TREF_TEXMAP_ODD(reg, v)
#define SC_RAS1_TREF_SET_TC0(line, reg, v) GX_BP_SET_RAS1_TREF_TEXCOORD_EVEN(reg, v)
#define SC_RAS1_TREF_SET_TC1(line, reg, v) GX_BP_SET_RAS1_TREF_TEXCOORD_ODD(reg, v)
#define SC_RAS1_TREF_SET_CC0(line, reg, v) GX_BP_SET_RAS1_TREF_COLORCHAN_EVEN(reg, v)
#define SC_RAS1_TREF_SET_CC1(line, reg, v) GX_BP_SET_RAS1_TREF_COLORCHAN_ODD(reg, v)
#define SC_RAS1_TREF_SET_TE0(line, reg, v) GX_BP_SET_RAS1_TREF_ENABLE_TEX_EVEN(reg, v)
#define SC_RAS1_TREF_SET_TE1(line, reg, v) GX_BP_SET_RAS1_TREF_ENABLE_TEX_ODD(reg, v)

#define SC_GEN_MODE_SET_NCOL(line, reg, v) GX_BP_SET_GENMODE_NUMCOLORS(reg, v)
#define SC_GEN_MODE_SET_NTEV(line, reg, v) GX_BP_SET_GENMODE_NUMTEVSTAGES(reg, v)
#define SC_GEN_MODE_SET_NTEX(line, reg, v) GX_BP_SET_GENMODE_NUMTEX(reg, v)
#define SC_GEN_MODE_SET_REJECT_EN(line, reg, v) GX_BP_SET_GENMODE_CULLMODE(reg, v)
#define SC_GEN_MODE_SET_ZFREEZE(line, reg, v) GX_BP_SET_GENMODE_COPLANAR(reg, v)
#define SC_GEN_MODE_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define GEN_MODE_GET_REJECT_EN(reg) GX_BP_GET_GENMODE_CULLMODE(reg)

#define SC_SU_LPSIZE_SET_LSIZE(line, reg, v) SC_SET_FIELD(line, reg, 8, 0, v)
#define SC_SU_LPSIZE_SET_LTOFF(line, reg, v) SC_SET_FIELD(line, reg, 3, 16, v)
#define SC_SU_LPSIZE_SET_PSIZE(line, reg, v) SC_SET_FIELD(line, reg, 8, 8, v)
#define SC_SU_LPSIZE_SET_PTOFF(line, reg, v) SC_SET_FIELD(line, reg, 3, 19, v)
#define SC_SU_LPSIZE_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SU_LPSIZE_GET_LSIZE(reg) GET_REG_FIELD(reg, 8, 0)
#define SU_LPSIZE_GET_LTOFF(reg) GET_REG_FIELD(reg, 3, 16)
#define SU_LPSIZE_GET_PSIZE(reg) GET_REG_FIELD(reg, 8, 8)
#define SU_LPSIZE_GET_PTOFF(reg) GET_REG_FIELD(reg, 3, 19)

#define SC_SU_TS0_SET_LF(line, reg, v) SC_SET_FIELD(line, reg, 1, 18, v)
#define SC_SU_TS0_SET_PF(line, reg, v) SC_SET_FIELD(line, reg, 1, 19, v)
#define SC_SU_TS0_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_SU_TS1_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_SU_SCIS0_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_SU_SCIS1_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)

#define SU_PERF(a, b, c, d, e, f, g, h, i, rid) ((u32)(rid) << 24)
#define RAS_PERF(a, b, c, d, e, rid) ((u32)(rid) << 24)
#define TX_PERFMODE(a, b, c, d, rid) ((u32)(rid) << 24)

/* TEV register fields */
#define SC_TEV_COLOR_ENV_SET_SELA(line, reg, v) SC_SET_FIELD(line, reg, 4, 12, v)
#define SC_TEV_COLOR_ENV_SET_SELB(line, reg, v) SC_SET_FIELD(line, reg, 4, 8, v)
#define SC_TEV_COLOR_ENV_SET_SELC(line, reg, v) SC_SET_FIELD(line, reg, 4, 4, v)
#define SC_TEV_COLOR_ENV_SET_SELD(line, reg, v) SC_SET_FIELD(line, reg, 4, 0, v)
#define SC_TEV_COLOR_ENV_SET_SUB(line, reg, v) SC_SET_FIELD(line, reg, 1, 18, v)
#define SC_TEV_COLOR_ENV_SET_CLAMP(line, reg, v) SC_SET_FIELD(line, reg, 1, 19, v)
#define SC_TEV_COLOR_ENV_SET_SHIFT(line, reg, v) SC_SET_FIELD(line, reg, 2, 20, v)
#define SC_TEV_COLOR_ENV_SET_BIAS(line, reg, v) SC_SET_FIELD(line, reg, 2, 16, v)
#define SC_TEV_COLOR_ENV_SET_DEST(line, reg, v) SC_SET_FIELD(line, reg, 2, 22, v)
#define SC_TEV_COLOR_ENV_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)

#define SC_TEV_ALPHA_ENV_SET_SELA(line, reg, v) SC_SET_FIELD(line, reg, 3, 13, v)
#define SC_TEV_ALPHA_ENV_SET_SELB(line, reg, v) SC_SET_FIELD(line, reg, 3, 10, v)
#define SC_TEV_ALPHA_ENV_SET_SELC(line, reg, v) SC_SET_FIELD(line, reg, 3, 7, v)
#define SC_TEV_ALPHA_ENV_SET_SELD(line, reg, v) SC_SET_FIELD(line, reg, 3, 4, v)
#define SC_TEV_ALPHA_ENV_SET_SUB(line, reg, v) SC_SET_FIELD(line, reg, 1, 18, v)
#define SC_TEV_ALPHA_ENV_SET_CLAMP(line, reg, v) SC_SET_FIELD(line, reg, 1, 19, v)
#define SC_TEV_ALPHA_ENV_SET_SHIFT(line, reg, v) SC_SET_FIELD(line, reg, 2, 20, v)
#define SC_TEV_ALPHA_ENV_SET_BIAS(line, reg, v) SC_SET_FIELD(line, reg, 2, 16, v)
#define SC_TEV_ALPHA_ENV_SET_DEST(line, reg, v) SC_SET_FIELD(line, reg, 2, 22, v)
#define SC_TEV_ALPHA_ENV_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_TEV_ALPHA_ENV_SET_MODE(line, reg, v) SC_SET_FIELD(line, reg, 2, 0, v)
#define SC_TEV_ALPHA_ENV_SET_SWAP(line, reg, v) SC_SET_FIELD(line, reg, 2, 2, v)

#define SC_TEV_KSEL_SET_KCSEL0(line, reg, v) GX_BP_SET_TEVKSEL_KCSEL_EVEN(reg, v)
#define SC_TEV_KSEL_SET_KCSEL1(line, reg, v) GX_BP_SET_TEVKSEL_KCSEL_ODD(reg, v)
#define SC_TEV_KSEL_SET_KASEL0(line, reg, v) GX_BP_SET_TEVKSEL_KASEL_EVEN(reg, v)
#define SC_TEV_KSEL_SET_KASEL1(line, reg, v) GX_BP_SET_TEVKSEL_KASEL_ODD(reg, v)
#define SC_TEV_KSEL_SET_XRB(line, reg, v) GX_BP_SET_TEVKSEL_SWAP_RB(reg, v)
#define SC_TEV_KSEL_SET_XGA(line, reg, v) GX_BP_SET_TEVKSEL_SWAP_GA(reg, v)
#define SC_TEV_KSEL_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)

#define SC_TEV_REGISTERL_SET_R(line, reg, v) SC_SET_FIELD(line, reg, 11, 0, v)
#define SC_TEV_REGISTERL_SET_A(line, reg, v) SC_SET_FIELD(line, reg, 11, 12, v)
#define SC_TEV_REGISTERL_SET_R8(line, reg, v) SC_SET_FIELD(line, reg, 8, 0, v)
#define SC_TEV_REGISTERL_SET_A8(line, reg, v) SC_SET_FIELD(line, reg, 8, 12, v)
#define SC_TEV_REGISTERH_SET_B(line, reg, v) SC_SET_FIELD(line, reg, 11, 0, v)
#define SC_TEV_REGISTERH_SET_G(line, reg, v) SC_SET_FIELD(line, reg, 11, 12, v)
#define SC_TEV_REGISTERH_SET_B8(line, reg, v) SC_SET_FIELD(line, reg, 8, 0, v)
#define SC_TEV_REGISTERH_SET_G8(line, reg, v) SC_SET_FIELD(line, reg, 8, 12, v)
#define SC_TEV_KREGISTERL_SET_R(line, reg, v) SC_SET_FIELD(line, reg, 8, 0, v)
#define SC_TEV_KREGISTERL_SET_A(line, reg, v) SC_SET_FIELD(line, reg, 8, 12, v)
#define SC_TEV_KREGISTERL_SET_PAD1(line, reg, v) SC_SET_FIELD(line, reg, 4, 20, v)
#define SC_TEV_KREGISTERH_SET_B(line, reg, v) SC_SET_FIELD(line, reg, 8, 0, v)
#define SC_TEV_KREGISTERH_SET_G(line, reg, v) SC_SET_FIELD(line, reg, 8, 12, v)
#define SC_TEV_KREGISTERH_SET_PAD1(line, reg, v) SC_SET_FIELD(line, reg, 4, 20, v)

#define SC_TEV_ALPHAFUNC_SET_A0(line, reg, v) SC_SET_FIELD(line, reg, 8, 0, v)
#define SC_TEV_ALPHAFUNC_SET_A1(line, reg, v) SC_SET_FIELD(line, reg, 8, 8, v)
#define SC_TEV_ALPHAFUNC_SET_OP0(line, reg, v) SC_SET_FIELD(line, reg, 3, 16, v)
#define SC_TEV_ALPHAFUNC_SET_OP1(line, reg, v) SC_SET_FIELD(line, reg, 3, 19, v)
#define SC_TEV_ALPHAFUNC_SET_LOGIC(line, reg, v) SC_SET_FIELD(line, reg, 2, 22, v)

#define SC_TEV_Z_ENV_0_SET_ZOFF(line, reg, v) SC_SET_FIELD(line, reg, 24, 0, v)
#define SC_TEV_Z_ENV_0_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_TEV_Z_ENV_1_SET_TYPE(line, reg, v) SC_SET_FIELD(line, reg, 2, 0, v)
#define SC_TEV_Z_ENV_1_SET_OP(line, reg, v) SC_SET_FIELD(line, reg, 2, 2, v)
#define SC_TEV_Z_ENV_1_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)

/* PE register fields */
#define SC_PE_CMODE0_SET_BLEND_ENABLE(line, reg, v) SC_SET_FIELD(line, reg, 1, 0, v)
#define SC_PE_CMODE0_SET_LOGICOP_ENABLE(line, reg, v) SC_SET_FIELD(line, reg, 1, 1, v)
#define SC_PE_CMODE0_SET_DITHER_ENABLE(line, reg, v) SC_SET_FIELD(line, reg, 1, 2, v)
#define SC_PE_CMODE0_SET_COLOR_MASK(line, reg, v) SC_SET_FIELD(line, reg, 1, 3, v)
#define SC_PE_CMODE0_SET_ALPHA_MASK(line, reg, v) SC_SET_FIELD(line, reg, 1, 4, v)
#define SC_PE_CMODE0_SET_DFACTOR(line, reg, v) SC_SET_FIELD(line, reg, 3, 5, v)
#define SC_PE_CMODE0_SET_SFACTOR(line, reg, v) SC_SET_FIELD(line, reg, 3, 8, v)
#define SC_PE_CMODE0_SET_BLENDOP(line, reg, v) SC_SET_FIELD(line, reg, 1, 11, v)
#define SC_PE_CMODE0_SET_LOGICOP(line, reg, v) SC_SET_FIELD(line, reg, 4, 12, v)
#define SC_PE_CMODE0_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_PE_CMODE1_SET_CONSTANT_ALPHA(line, reg, v) SC_SET_FIELD(line, reg, 8, 0, v)
#define SC_PE_CMODE1_SET_CONSTANT_ALPHA_ENABLE(line, reg, v) SC_SET_FIELD(line, reg, 1, 8, v)
#define SC_PE_CMODE1_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_PE_ZMODE_SET_ENABLE(line, reg, v) SC_SET_FIELD(line, reg, 1, 0, v)
#define SC_PE_ZMODE_SET_FUNC(line, reg, v) SC_SET_FIELD(line, reg, 3, 1, v)
#define SC_PE_ZMODE_SET_MASK(line, reg, v) SC_SET_FIELD(line, reg, 1, 4, v)
#define SC_PE_ZMODE_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_PE_PI_CTL_SET_AFMT(line, reg, v) SC_SET_FIELD(line, reg, 2, 0, v)
#define SC_PE_PI_CTL_SET_ZFMT(line, reg, v) SC_SET_FIELD(line, reg, 1, 2, v)
#define SC_PE_PI_EFB_ADDR_SET_X(line, reg, v) SC_SET_FIELD(line, reg, 10, 2, v)
#define SC_PE_PI_EFB_ADDR_SET_Y(line, reg, v) SC_SET_FIELD(line, reg, 10, 12, v)
#define SC_PE_PI_EFB_ADDR_SET_TYPE(line, reg, v) SC_SET_FIELD(line, reg, 2, 22, v)
#define SC_PE_INTRCTL_SET_INT0EN(line, reg, v) SC_SET_FIELD(line, reg, 1, 0, v)
#define SC_PE_INTRCTL_SET_INT1EN(line, reg, v) SC_SET_FIELD(line, reg, 1, 1, v)
#define SC_PE_INTRCTL_SET_INT0CLR(line, reg, v) SC_SET_FIELD(line, reg, 1, 2, v)
#define SC_PE_INTRCTL_SET_INT1CLR(line, reg, v) SC_SET_FIELD(line, reg, 1, 3, v)
#define SC_PE_TOKEN_SET_TOKEN(line, reg, v) SC_SET_FIELD(line, reg, 16, 0, v)
#define SC_PE_TOKEN_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_PE_CHICKEN_SET_PIWR(line, reg, v) SC_SET_FIELD(line, reg, 1, 0, v)
#define SC_PE_CHICKEN_SET_TXCPY_FMT(line, reg, v) SC_SET_FIELD(line, reg, 1, 1, v)
#define SC_PE_CHICKEN_SET_TXCPY_CCV(line, reg, v) SC_SET_FIELD(line, reg, 1, 2, v)
#define SC_PE_CHICKEN_SET_BLENDOP(line, reg, v) SC_SET_FIELD(line, reg, 1, 3, v)
#define SC_PE_CHICKEN_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_PE_CONTROL_SET_RID(line, reg, v) SC_SET_FIELD(line, reg, 8, 24, v)
#define SC_PE_COPY_CMD_SET_GAMMA(line, reg, v) SC_SET_FIELD(line, reg, 2, 7, v)
#define SC_PI_CPWRT_REG_SET_CPWRT(line, reg, v) SC_SET_FIELD(line, reg, 21, 5, v)
#define SC_PI_CPWRT_REG_SET_CPWRAP(line, reg, v) SC_SET_FIELD(line, reg, 1, 26, v)

/* XF register fields */
#define SC_XF_ERROR_F_SET_CTEX_BUG_ENABLE(line, reg, v) SC_SET_FIELD(line, reg, 1, 0, v)
#define SC_XF_ERROR_F_SET_TFAN4_BUG_ENABLE(line, reg, v) SC_SET_FIELD(line, reg, 1, 1, v)
#define SC_XF_ERROR_F_SET_TFAN16_BUG_ENABLE(line, reg, v) SC_SET_FIELD(line, reg, 1, 2, v)
#define SC_XF_ERROR_F_SET_DUALTRAN_REG_ENABLE(line, reg, v) SC_SET_FIELD(line, reg, 1, 3, v)
#define SC_XF_ERROR_F_SET_BYPASS_BUG_ENABLE(line, reg, v) SC_SET_FIELD(line, reg, 1, 4, v)
#define SC_XF_ERROR_F_SET_FAST_MATRIX_ENABLE(line, reg, v) SC_SET_FIELD(line, reg, 1, 5, v)
#define SC_XF_DUALTEXTRAN_F_SET_DUALTEXTRAN_ENABLE(line, reg, v) SC_SET_FIELD(line, reg, 1, 0, v)
#define SC_XF_AMBIENT0_F_SET_ALPHA(line, reg, v) SC_SET_FIELD(line, reg, 8, 0, v)
#define SC_XF_AMBIENT0_F_SET_RGB(line, reg, v) SC_SET_FIELD(line, reg, 24, 8, v)
#define SC_XF_AMBIENT1_F_SET_ALPHA(line, reg, v) SC_SET_FIELD(line, reg, 8, 0, v)
#define SC_XF_AMBIENT1_F_SET_RGB(line, reg, v) SC_SET_FIELD(line, reg, 24, 8, v)
#define SC_XF_MATERIAL0_F_SET_ALPHA(line, reg, v) SC_SET_FIELD(line, reg, 8, 0, v)
#define SC_XF_MATERIAL0_F_SET_RGB(line, reg, v) SC_SET_FIELD(line, reg, 24, 8, v)
#define SC_XF_MATERIAL1_F_SET_ALPHA(line, reg, v) SC_SET_FIELD(line, reg, 8, 0, v)
#define SC_XF_MATERIAL1_F_SET_RGB(line, reg, v) SC_SET_FIELD(line, reg, 24, 8, v)
#define SC_XF_COLOR0CNTRL_F_SET_MATERIAL_SRC(line, reg, v) GX_XF_SET_COLOR0CNTRL_MATSRC(reg, v)
#define SC_XF_COLOR0CNTRL_F_SET_LIGHTFUNC(line, reg, v) GX_XF_SET_COLOR0CNTRL_LIGHT(reg, v)
#define SC_XF_COLOR0CNTRL_F_SET_LIGHT0123(line, reg, v) GX_XF_SET_COLOR0CNTRL_LMASKLO(reg, v)
#define SC_XF_COLOR0CNTRL_F_SET_AMBIENT_SRC(line, reg, v) GX_XF_SET_COLOR0CNTRL_AMBSRC(reg, v)
#define SC_XF_COLOR0CNTRL_F_SET_DIFFUSEATTEN(line, reg, v) GX_XF_SET_COLOR0CNTRL_DIFFUSEATTN(reg, v)
#define SC_XF_COLOR0CNTRL_F_SET_ATTENENABLE(line, reg, v) GX_XF_SET_COLOR0CNTRL_ATTNENABLE(reg, v)
#define SC_XF_COLOR0CNTRL_F_SET_ATTENSELECT(line, reg, v) GX_XF_SET_COLOR0CNTRL_ATTNSELECT(reg, v)
#define SC_XF_COLOR0CNTRL_F_SET_LIGHT4567(line, reg, v) GX_XF_SET_COLOR0CNTRL_LMASKHI(reg, v)
#define SC_XF_DUALTEX_F_SET_DUALMATRIX_ADRS(line, reg, v) GX_XF_SET_DUALTEX_BASEROW(reg, v)
#define SC_XF_DUALTEX_F_SET_NORMAL_ENABLE(line, reg, v) GX_XF_SET_DUALTEX_NORMALIZE(reg, v)
#define SC_XF_TEX_SET_PROJECTION(line, reg, v) GX_XF_SET_TEX_PROJTYPE(reg, v)
#define SC_XF_TEX_SET_INPUT_FORM(line, reg, v) GX_XF_SET_TEX_INPUTFORM(reg, v)
#define SC_XF_TEX_SET_TEXGEN_TYPE(line, reg, v) GX_XF_SET_TEX_TEXGENTYPE(reg, v)
#define SC_XF_TEX_SET_SOURCE_ROW(line, reg, v) GX_XF_SET_TEX_SRCROW(reg, v)
#define SC_XF_TEX_SET_BUMP_MAP_SOURCE(line, reg, v) GX_XF_SET_TEX_BUMPSRCTEX(reg, v)
#define SC_XF_TEX_SET_BUMP_MAP_LIGHT(line, reg, v) GX_XF_SET_TEX_BUMPSRCLIGHT(reg, v)

#define XF_INVERTEXSPEC_F(ncol, nnrm, ntex)                                                                            \
    (GX_BITSET(GX_BITSET(GX_BITSET(0, 30, 2, (ncol)), 28, 2, (nnrm)), 24, 4, (ntex)))
#define XF_PERF0_F(a, b, c, d) ((u32)0)

#ifdef __cplusplus
}
#endif
#endif
