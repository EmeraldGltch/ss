#ifndef RVL_SDK_PAD_H
#define RVL_SDK_PAD_H
#include "common.h"
#ifdef __cplusplus
extern "C" {
#endif

#define PAD_CHAN0_BIT 0x80000000u
#define PAD_CHAN1_BIT 0x40000000u
#define PAD_CHAN2_BIT 0x20000000u
#define PAD_CHAN3_BIT 0x10000000u

#define PAD_BUTTON_LEFT  (1 << 0)
#define PAD_BUTTON_RIGHT (1 << 1)
#define PAD_BUTTON_DOWN  (1 << 2)
#define PAD_BUTTON_UP    (1 << 3)
#define PAD_TRIGGER_Z    (1 << 4)
#define PAD_TRIGGER_R    (1 << 5)
#define PAD_TRIGGER_L    (1 << 6)
#define PAD_INTERFERE    (1 << 7)
#define PAD_BUTTON_A     (1 << 8)
#define PAD_BUTTON_B     (1 << 9)
#define PAD_BUTTON_X     (1 << 10)
#define PAD_BUTTON_Y     (1 << 11)
#define PAD_BUTTON_MENU  (1 << 12)
#define PAD_BUTTON_START (1 << 12)
#define PAD_ORIGIN       (1 << 13)

#define PAD_ERR_NONE          0
#define PAD_ERR_NO_CONTROLLER (-1)
#define PAD_ERR_NOT_READY     (-2)
#define PAD_ERR_TRANSFER      (-3)

#define PAD_MOTOR_STOP      0
#define PAD_MOTOR_RUMBLE    1
#define PAD_MOTOR_STOP_HARD 2

#define PAD_SPEC_0 0
#define PAD_SPEC_1 1
#define PAD_SPEC_2 2
#define PAD_SPEC_3 3
#define PAD_SPEC_4 4
#define PAD_SPEC_5 5

typedef struct PADStatus {
    u16 button;      // at 0x0
    s8 stickX;       // at 0x2
    s8 stickY;       // at 0x3
    s8 substickX;    // at 0x4
    s8 substickY;    // at 0x5
    u8 triggerLeft;  // at 0x6
    u8 triggerRight; // at 0x7
    u8 analogA;      // at 0x8
    u8 analogB;      // at 0x9
    s8 err;          // at 0xA
} PADStatus;

typedef void (*PADSamplingCallback)(void);

extern u32 __PADSpec;

BOOL PADInit(void);
int PADReset(u32 mask);
BOOL PADRecalibrate(u32 mask);
u32 PADRead(PADStatus *status);
void PADSetSamplingRate(u32 msec);
void __PADTestSamplingRate(u32 tvmode);
void PADControlAllMotors(const u32 *commandArray);
void PADControlMotor(s32 chan, u32 command);
void PADSetSpec(u32 spec);
u32 PADGetSpec(void);
int PADGetType(s32 chan, u32 *type);
BOOL PADSync(void);
void PADSetAnalogMode(u32 mode);
PADSamplingCallback PADSetSamplingCallback(PADSamplingCallback callback);
void __PADDisableXPatch(void);
BOOL __PADDisableRecalibration(BOOL disable);
BOOL __PADDisableRumble(BOOL disable);
BOOL PADIsBarrel(s32 chan);

#ifdef __cplusplus
}
#endif
#endif
