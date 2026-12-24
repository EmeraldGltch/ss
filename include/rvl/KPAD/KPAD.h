#ifndef REVOSDK_KPAD_H
#define REVOSDK_KPAD_H

#include "common.h"
#include "rvl/WPAD/WPAD.h"

#include "rvl/MTX.h"

#ifdef __cplusplus
extern "C" {
#endif

#define KPAD_MAX_SAMPLES 16
#define KPAD_DPD_RESO_WX 1024
#define KPAD_DPD_RESO_WY 768
#define KPAD_USE_OBJECTS 2

#define KPAD_BUTTON_MASK 0xFFFF
#define KPAD_BUTTON_RPT 0x10000
#define KPAD_BTN_NO_RPT_DELAY 0xFFFF
#define KPAD_BTN_RPT_TIME_MAX 0xFFFF

typedef union KPADEXStatus {
    struct {
        Vec2 stick;    // at 0x0
        Vec acc;       // at 0x8
        f32 acc_value; // at 0x14
        f32 acc_speed; // at 0x18
    } fs;              // at 0x0

    struct {
        u32 hold;     // at 0x0
        u32 trig;     // at 0x4
        u32 release;  // at 0x8
        Vec2 lstick;  // at 0xC
        Vec2 rstick;  // at 0x14
        f32 ltrigger; // at 0x1C
        f32 rtrigger; // at 0x20
    } cl;             // at 0x0

    struct {
        f64 tgc_weight;     // at 0x0
        f64 weight[4];      // at 0x8
        f64 weight_ave[4];  // at 0x28
        s32 weight_err;     // at 0x48
        s32 tgc_weight_err; // at 0x4C
    } bl;                   // at 0x0
} KPADEXStatus;

typedef struct KPADStatus {
    u32 hold;               // at 0x0
    u32 trig;               // at 0x4
    u32 release;            // at 0x8
    Vec acc;                // at 0xC
    f32 acc_value;          // at 0x18
    f32 acc_speed;          // at 0x1C
    Vec2 pos;               // at 0x20
    Vec2 vec;               // at 0x28
    f32 speed;              // at 0x30
    Vec2 horizon;           // at 0x34
    Vec2 hori_vec;          // at 0x3C
    f32 hori_speed;         // at 0x44
    f32 dist;               // at 0x48
    f32 dist_vec;           // at 0x4C
    f32 dist_speed;         // at 0x50
    Vec2 acc_vertical;      // at 0x54
    u8 dev_type;            // at 0x5C
    s8 wpad_err;            // at 0x5D
    s8 dpd_valid_fg;        // at 0x5E
    u8 data_format;         // at 0x5F
    KPADEXStatus ex_status; // at 0x60
    Vec mpls_rot;           // at 0xB0 // made up
    Vec field_0xBC;         // at 0xBC // made up
    Vec mpls_basis_x;       // at 0xC8 // made up
    Vec mpls_basis_y;       // at 0xD4 // made up
    Vec mpls_basis_z;       // at 0xE0 // made up
    UNKWORD field_0xEC;
} KPADStatus;

typedef struct KPADUnifiedWpadStatus {
    union {
        WPADStatus core;
        WPADFSStatus fs;
        WPADCLStatus cl;
        WPADTRStatus tr;
        WPADBLStatus bl;
        struct {
            u8 _[0x40];
        } unk;
    } u;        // at 0x0
    u8 fmt;     // 0x36;
    u8 padding; // 0x37;

} KPADUnifiedWpadStatus;

typedef void (*KPADConnectCallback)(s32, s32);

typedef struct KPADObject {
    Vec2 center;
    s8 error_fg;
    s8 state_fg;
} KPADObject;

typedef struct KPADInsideStatus {
    KPADStatus status;
    WPADStatusEx uniRingBuf[12];
    KPADObject kobj_sample[WPAD_MAX_DPD_OBJECTS];
    KPADObject kobj_regular[KPAD_USE_OBJECTS];

    Vec2 center_org;
    Vec2 acc_horizon;
    Vec2 obj_horizon;
    Vec2 sec_nrm;
    Vec2 sec_nrm_hori;
    Vec2 accXY_nrm_hori;
    Vec2 ah_circle_pos;
    Vec hard_acc;

    f32 pos_play_radius;
    f32 pos_sensitivity;
    f32 hori_play_radius;
    f32 hori_sensitivity;
    f32 dist_play_radius;
    f32 dist_sensitivity;
    f32 acc_play_radius;
    f32 acc_sensitivity;
    f32 dpd2pos_scale;
    f32 dist_org;
    f32 sec_dist;
    f32 sec_length;
    f32 trust_sec_length;

    u16 btn_repeat_delay;
    u16 btn_repeat_pulse;
    u16 btn_repeat_time;
    u16 btn_repeat_next;
    u16 btn_cl_repeat_delay;
    u16 btn_cl_repeat_pulse;
    u16 btn_cl_repeat_time;
    u16 btn_cl_repeat_next;
    u16 ah_circle_ct;

    s32 active_chan;
    s32 is_dpd_enabled;
    s32 valid_objs;
    s32 repeat_count;
    s32 dpd_valid2_ct;
    s32 unk_0x116;
    BOOL unk_0x3f0;
    BOOL unk_0x3f4;
    BOOL unk_0x3fc;
    KPADConnectCallback dpd_ctrl_callback;
} KPADInsideStatus;

void KPADSetConnectCallback(u32, KPADConnectCallback);

void KPADSetPosParam(s32 chan, f32 playRadius, f32 sensitivity);
void KPADSetHoriParam(s32 chan, f32 playRadius, f32 sensitivity);
void KPADSetDistParam(s32 chan, f32 playRadius, f32 sensitivity);
void KPADSetAccParam(s32 chan, f32 playRadius, f32 sensitivity);

s32 KPADRead(s32 chan, KPADStatus *pSamples, s32 numSamples);
s32 KPADReadEx(s32 chan, UNKTYPE *status, s32, s32 *);

void KPADGetUnifiedWpadStatus(s32 chan, KPADUnifiedWpadStatus *pStatus, int);

void KPADInit(void);
void KPADInitEx(void * /* UNKTYPE */, u32);

void KPADSetBtnRepeat(s32 chan, f32, f32);
void KPADSetReviseMode(s32 chan, s32);

void KPADSetFSStickClamp(s8 min, s8 max);
void KPADSetObjInterval(f32 interval);
void KPADSetSensorHeight(s32 chan, f32 level);
void KPADReset(void);
void KPADEnableDPD(s32 chan);
void KPADDisableDPD(s32 chan);

BOOL is_valid_device(s32 dev_type);
s32 check_device(s32 chan, KPADInsideStatus* kp);
void set_dpd_disable(s32 chan, s32 dev_type);
void set_dpd_enable(s32 chan, s32 dev_type);
void control_dpd_start_(s32 chan);
void control_dpd_end_(s32 chan);
void KPADiControlDpdCallback(s32 chan, s32 result);

void KPADEnableMpls(s32 chan, s32);
void KPADDisableMpls(s32 chan);

void KPADStartMplsCalibration(s32 chan);
f32 KPADWorkMplsCalibration(s32 chan);
void KPADStopMplsCalibration(s32 chan);

s32 KPADGetMplsWorkSize();
void KPADSetMplsWorkarea(void *);
void KPADSetControlMplsCallback(s32 chan, KPADConnectCallback cb);
void KPADResetMpls(s32 chan);
void KPADDisableMplsZeroPlay(s32 chan);
void KPADSetMplsZeroPlayParam(s32 chan, f32);
void KPADSetMplsZeroDriftMode(s32 chan, s32);
void KPADEnableMplsDirRevise(s32 chan);
void KPADDisableMplsDirRevise(s32 chan);
void KPADSetMplsDirReviseParam(s32 chan, f32);

void KPADEnableMplsAccRevise(s32 chan);
void KPADDisableMplsAccRevise(s32 chan);
void KPADSetMplsAccReviseParam(s32 chan, f32, f32);

void KPADEnableMplsDpdRevise(s32 chan);
f32 KPADIsEnableMplsDpdRevise(s32 chan);
void KPADDisableMplsDpdRevise(s32 chan);
void KPADSetMplsDpdReviseParam(s32 chan, f32);

s32 KPADGetMplsStatus(s32 chan);

typedef Vec KPADVec[3];
void KPADSetMplsDirReviseBase(s32 chan, Vec *);

#ifdef __cplusplus
}
#endif
#endif
