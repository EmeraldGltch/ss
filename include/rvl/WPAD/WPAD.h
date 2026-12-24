#ifndef RVL_SDK_WPAD_H
#define RVL_SDK_WPAD_H

// From
// https://github.com/muff1n1634/wpad_11dec2009/blob/3c3aa5416d15ccc5867517d9ed4aaf6d25a70e9c/include/revolution/WPAD/WPAD.h

#include "common.h"
#include "rvl/SC/scsystem.h"
#include "rvl/WUD.h"

/*******************************************************************************
 * macros
 */

#define WPAD_MAX_DPD_OBJECTS 4
#define WPAD_DPD_IMG_RESO_WX 1024
#define WPAD_DPD_IMG_RESO_WY 768

#define WPAD_MIN_DPD_SENS 1
#define WPAD_MAX_DPD_SENS 5

#define WPAD_STATE_DISABLED 0
#define WPAD_STATE_ENABLING 1
#define WPAD_STATE_ENABLED 2
#define WPAD_STATE_SETUP 3
#define WPAD_STATE_DISABLING 4

#define WPAD_SENSOR_BAR_POS_BOTTOM 0
#define WPAD_SENSOR_BAR_POS_TOP 1

#define WPAD_BATTERY_LEVEL_CRITICAL 0
#define WPAD_BATTERY_LEVEL_LOW 1
#define WPAD_BATTERY_LEVEL_MEDIUM 2
#define WPAD_BATTERY_LEVEL_HIGH 3
#define WPAD_BATTERY_LEVEL_MAX 4

#define WPAD_RADIO_QUALITY_GOOD 0
#define WPAD_RADIO_QUALITY_BAD 1

#define WPAD_RX_DATASIZE 96
#define WPAD_COMMAND_CMD_MAX_LEN 24
#define WPAD_COMMAND_EXT_MAX_LEN 8
#define WPAD_COMMAND_BUF_LEN 22

#define WPAD_I2CDEV_SEL_MASK (u32)(0xFF000000)
#define WPAD_I2CDEV_DADR_MASK (u32)(0x00FF0000)
#define WPAD_I2CDEV_UADR_MASK (u32)(0x0000FF00)
#define WPAD_I2CDEV_LADR_MASK (u32)(0x000000FF)
#define WPAD_WRITE_LEN_MASK (u16)(0x001F)
#define WPAD_READ_ULEN_MASK (u16)(0xFF00)
#define WPAD_READ_LLEN_MASK (u16)(0x00FF)

#define WPAD_NZFILTER_ACC 0
#define WPAD_NZFILTER_DPD 1
#define WPAD_NZFILTER_EXT 2
#define WPAD_NZFILTER_MPLS 3
#define WPAD_MAX_NZFILTERS 4

#define WPAD_HIDREP_BASE 0x10
#define WPAD_HIDREP_VIBRATOR 0x10
#define WPAD_HIDREP_PORT 0x11
#define WPAD_HIDREP_REPTYPE 0x12
#define WPAD_HIDREP_ENDPD 0x13
#define WPAD_HIDREP_ENSPK 0x14
#define WPAD_HIDREP_GETSTAT 0x15
#define WPAD_HIDREP_WRDATA 0x16
#define WPAD_HIDREP_RDDATA 0x17
#define WPAD_HIDREP_STRM 0x18
#define WPAD_HIDREP_MUTE 0x19
#define WPAD_HIDREP_DPDCSB 0x1A
#define WPAD_HIDREP_WAIT 0xFF

#define RPT_REPORT_ID 0
#define RPT_MAX_SIZE 21

#define RPTID_SET_RUMBLE 0x10
#define RPTID_SET_PORT 0x11
#define RPTID_SET_DATA_REPORT_MODE 0x12
#define RPTID_ENABLE_DPD 0x13
#define RPTID_ENABLE_SPEAKER 0x14
#define RPTID_REQUEST_STATUS 0x15
#define RPTID_WRITE_DATA 0x16
#define RPTID_READ_DATA 0x17
#define RPTID_SEND_SPEAKER_DATA 0x18
#define RPTID_MUTE_SPEAKER 0x19
#define RPTID_SEND_DPD_CSB 0x1A

#define RPTID_STATUS 0x20
#define RPTID_DATA_READ 0x21
#define RPTID_ACK 0x22
#define RPTID_DATA_BTN 0x30
#define RPTID_DATA_BTN_ACC 0x31
#define RPTID_DATA_BTN_EXT8 0x32
#define RPTID_DATA_BTN_ACC_DPD12 0x33
#define RPTID_DATA_BTN_EXT19 0x34
#define RPTID_DATA_BTN_ACC_EXT16 0x35
#define RPTID_DATA_BTN_DPD10_EXT9 0x36
#define RPTID_DATA_BTN_ACC_DPD10_EXT9 0x37
#define RPTID_DATA_EXT21 0x3D
#define RPTID_DATA_BTN_ACC_DPD18_1 0x3E
#define RPTID_DATA_BTN_ACC_DPD18_2 0x3F

#define WM_ADDR_MEM_DEV_CONFIG_0 WM_MEM_ADDR(0x0000)
#define WM_ADDR_MEM_GAME_INFO_0 WM_MEM_ADDR(0x002a)
#define WM_ADDR_MEM_GAME_INFO_1 WM_MEM_ADDR(0x0062)
#define WM_ADDR_MEM_176C WM_MEM_ADDR(0x176c)
#define WM_ADDR_MEM_1770 WM_MEM_ADDR(0x1770)

#define SPK_RST_REG WM_EXT_REG_ADDR(SPEAKER, 0x01)
#define SPK_CTRL_REG WM_EXT_REG_ADDR(SPEAKER, 0x08)
#define SPK_CLK_REG WM_EXT_REG_ADDR(SPEAKER, 0x09)

#define WM_REG_EXTENSION_CONFIG WM_EXT_REG_ADDR(EXTENSION, 0x20)
#define WM_REG_EXTENSION_40 WM_EXT_REG_ADDR(EXTENSION, 0x40)
#define WM_REG_EXTENSION_46 WM_EXT_REG_ADDR(EXTENSION, 0x46)
#define WM_REG_EXTENSION_4C WM_EXT_REG_ADDR(EXTENSION, 0x4c)
#define WM_REG_EXTENSION_CERT_PARAM WM_EXT_REG_ADDR(EXTENSION, 0x50)
#define WM_REG_EXTENSION_F0 WM_EXT_REG_ADDR(EXTENSION, 0xf0)
#define WM_REG_EXTENSION_CERT_CHALLENGE WM_EXT_REG_ADDR(EXTENSION, 0xf1)
#define WM_REG_EXTENSION_F2 WM_EXT_REG_ADDR(EXTENSION, 0xf2)
#define WM_REG_EXTENSION_F3 WM_EXT_REG_ADDR(EXTENSION, 0xf3)
#define WM_REG_EXTENSION_EXT_TYPE_2 WM_EXT_REG_ADDR(EXTENSION, 0xf6)
#define WM_REG_EXTENSION_CERT_PROBE WM_EXT_REG_ADDR(EXTENSION, 0xf7)
#define WM_REG_EXTENSION_FA WM_EXT_REG_ADDR(EXTENSION, 0xfa)
#define WM_REG_EXTENSION_FB WM_EXT_REG_ADDR(EXTENSION, 0xfb)
#define WM_REG_EXTENSION_DEV_MODE WM_EXT_REG_ADDR(EXTENSION, 0xfe)
#define WM_REG_EXTENSION_ID_BYTE WM_EXT_REG_ADDR(EXTENSION, 0xff)

#define WM_EXTENSION_CONFIG_SIZE 0x20
#define WM_EXTENSION_CERT_PARAM_SIZE 0x40

#define WM_REG_MPLS_F0 WM_EXT_REG_ADDR(MOTION_PLUS, 0xf0)
#define WM_REG_MPLS_DEV_MODE WM_EXT_REG_ADDR(MOTION_PLUS, 0xfe)
#define WM_REG_MPLS_ID_BYTE WM_EXT_REG_ADDR(MOTION_PLUS, 0xff)

#define WM_REG_DPD_CONFIG_BLOCK_1 WM_EXT_REG_ADDR(DPD, 0x00)
#define WM_REG_DPD_CONFIG_BLOCK_2 WM_EXT_REG_ADDR(DPD, 0x1a)
#define WM_REG_DPD_30 WM_EXT_REG_ADDR(DPD, 0x30)
#define WM_REG_DPD_DATA_FORMAT WM_EXT_REG_ADDR(DPD, 0x33)

#define SPK_CLK_OFF 0x00
#define SPK_CLK_ON 0x01
#define SPK_DERESET 0x01
#if SDK_AUG2010
#define SPK_RESET 0x80
#else
#define SPK_RESET 0x08
#endif
#define SPK_CTRL_PLAY 0x01

/*******************************************************************************
 * types
 */

#ifdef __cplusplus
extern "C" {
#endif

// for ease of use in ternaries
typedef s32 WPADResult;
enum WPADResult_et {
    WPAD_ERR_OK = 0,

    WPAD_ERR_NO_CONTROLLER = -1, /* name known from asserts */
    WPAD_ERR_BUSY = -2,          // [RT3P54] has this as WPAD_ERR_BUSY
    WPAD_ERR_TRANSFER = -3,      // [RT3P54] has this as WPAD_ERR_TRANSFER
    WPAD_ERR_INVALID = -4,       /* name comes from [R89JEL] */
    WPAD_ERR_NOPERM = -5,
    WPAD_ERR_BROKEN = -6,
    WPAD_ERR_CORRUPTED = -7,     /* name comes from [R89JEL] */

#define WPAD_ESUCCESS WPAD_ERR_OK
#define WPAD_ENODEV WPAD_ERR_NO_CONTROLLER
#define WPAD_ECOMM WPAD_ERR_TRANSFER
#define WPAD_EINVAL WPAD_ERR_INVALID
#define WPAD_EBADE WPAD_ERR_CORRUPTED

// apparently enum vs literal is a thing. cool
#define WPAD_CESUCCESS (WPAD_ESUCCESS + 0)
#define WPAD_CENODEV (WPAD_ENODEV + 0)
#define WPAD_CECOMM (WPAD_ECOMM + 0)
#define WPAD_CERR_3 (WPAD_ERR_TRANSFER + 0)
#define WPAD_CEINVAL (WPAD_EINVAL + 0)
#define WPAD_CEBADE (WPAD_EBADE + 0)
};

typedef WUDLibStatus WPADLibStatus;
enum WPADLibStatus_et {
    WPAD_LIB_STATUS_0 = WUD_LIB_STATUS_0,
    WPAD_LIB_STATUS_1 = WUD_LIB_STATUS_1,
    WPAD_LIB_STATUS_2 = WUD_LIB_STATUS_2,
    WPAD_LIB_STATUS_3 = WUD_LIB_STATUS_3,
    WPAD_LIB_STATUS_4 = WUD_LIB_STATUS_4,
};

// for ease of use in for loops
typedef s32 WPADChannel;
enum WPADChannel_et {
    WPAD_CHAN0,
    WPAD_CHAN1,
    WPAD_CHAN2,
    WPAD_CHAN3, /* name known from asserts */

    WPAD_MAX_CONTROLLERS, /* name known from asserts */
    WPAD_CHAN_INVALID = -1,
};

typedef s32 WPADDeviceType;
enum WPADDeviceType_et {
    WPAD_DEV_CORE = 0,
    WPAD_DEV_FREESTYLE = 1,
    WPAD_DEV_CLASSIC = 2, /* name known from asserts, but not value */
    WPAD_DEV_BALANCE_CHECKER = 3,
    WPAD_DEV_VSM = 4,

    WPAD_DEV_MOTION_PLUS = 5,
    WPAD_DEV_MPLS_PT_FS = 6,
    WPAD_DEV_MPLS_PT_CLASSIC = 7,

    WPAD_DEV_TRAIN = 16,
    WPAD_DEV_GUITAR = 17,
    WPAD_DEV_DRUM = 18,
    WPAD_DEV_TAIKO = 19,
    WPAD_DEV_TURNTABLE = 20,

    // seems to be like maybe general purpose non-specific device types
    // maybe this was for testing or something? idk
    WPAD_DEV_BULK_1 = 21,
    WPAD_DEV_BULK_2 = 22,
    WPAD_DEV_BULK_3 = 23,
    WPAD_DEV_BULK_4 = 24,
    WPAD_DEV_BULK_5 = 25,
    WPAD_DEV_BULK_6 = 26,
    WPAD_DEV_BULK_7 = 27,
    WPAD_DEV_BULK_8 = 28,

    WPAD_DEV_MPLS_PT_UNKNOWN = 250,

    WPAD_DEV_FUTURE = 251,
    WPAD_DEV_NOT_SUPPORTED = 252,
    WPAD_DEV_NOT_FOUND = 253, // sort of like WPAD_ENODEV (see __wpadAbortInitExtension in WPADHIDParser.c)
    WPAD_DEV_NULL = 254,      /* unknown, doesn't seem to be used anywhere */
    WPAD_DEV_UNKNOWN = 255,   // see __a1_20_status_report
};

typedef u32 WPADDataFormat;
enum WPADDataFormat_et {
    // see WPADiSendSetReportType and __wpadFmt2Size
    WPAD_FMT_CORE_BTN = 0,
    WPAD_FMT_CORE_BTN_ACC = 1,
    WPAD_FMT_CORE_BTN_ACC_DPD = 2,

    WPAD_FMT_FS_BTN = 3,
    WPAD_FMT_FS_BTN_ACC = 4,
    WPAD_FMT_FS_BTN_ACC_DPD = 5,

    WPAD_FMT_CLASSIC_BTN = 6,
    WPAD_FMT_CLASSIC_BTN_ACC = 7,
    WPAD_FMT_CLASSIC_BTN_ACC_DPD = 8,

    WPAD_FMT_BTN_ACC_DPD_EXTENDED = 9,

    // extensions
    WPAD_FMT_TRAIN = 10,           /* name known from asserts */
    WPAD_FMT_GUITAR = 11,          /* name known from asserts */
    WPAD_FMT_BALANCE_CHECKER = 12, /* name known from asserts */
    WPAD_FMT_VSM = 13,             /* name known from asserts */
                                   //	WPAD_FMT_14						= 14,	/* unknown */
    WPAD_FMT_DRUM = 15,            /* name known from asserts */
    WPAD_FMT_MOTION_PLUS = 16,     // see __wpadFmt2Size
    WPAD_FMT_TAIKO = 17,           /* name known from asserts */
    WPAD_FMT_TURNTABLE = 18,       /* name known from asserts */
    WPAD_FMT_BULK = 19,            /* name known from asserts */
};

typedef s32 WPADDeviceMode;
enum WPADDeviceMode_et {
    WPAD_DEV_MODE_NORMAL = 0,

    WPAD_DEV_MODE_CLASSIC_REDUCED = 1,
    WPAD_DEV_MODE_CLASSIC_EXTENDED = 2,
    WPAD_DEV_MODE_CLASSIC_STANDARD = 3,

    WPAD_DEV_MODE_MPLS_PT_MAIN = 4,
    WPAD_DEV_MODE_MPLS_PT_FS = 5,
    //	WPAD_DEV_MODE_6					= 6,	/* unknown */
    WPAD_DEV_MODE_MPLS_PT_CLASSIC = 7,
};

// names from wiiuse/wpad.h
typedef u16 WPADButton;
enum WPADButton_et {
    // H..-AB12 ...+^v><
    /* NOTE: the bytes from the report are swapped when being placed into this
     * format (see MAKE_BUTTON in WPADHIDParser.c)
     */
    WPAD_BUTTON_LEFT = (1 << 0),
    WPAD_BUTTON_RIGHT = (1 << 1),
    WPAD_BUTTON_DOWN = (1 << 2),
    WPAD_BUTTON_UP = (1 << 3),
    WPAD_BUTTON_PLUS = (1 << 4),
    //					  (1 <<  5),
    //					  (1 <<  6),
    //					  (1 <<  7),
    WPAD_BUTTON_2 = (1 << 8),
    WPAD_BUTTON_1 = (1 << 9),
    WPAD_BUTTON_B = (1 << 10),
    WPAD_BUTTON_A = (1 << 11),
    WPAD_BUTTON_MINUS = (1 << 12),
    //					  (1 << 13),	// WPAD_BUTTON_FS_Z
    //					  (1 << 14),	// WPAD_BUTTON_FS_C
    WPAD_BUTTON_HOME = (1 << 15),

    WPAD_BUTTON_ALL = 0x9f1f
};

// names from wiiuse/wpad.h
typedef u16 WPADExtButton;
enum WPADExtButton_et {
    // Nunchuk (fight stick?)
    // .CZ..... ........
    /* NOTE: these bits are actually in the normal button variable, but are
     * enumerated here because they are buttons for an extension
     */
    WPAD_BUTTON_FS_Z = (1 << 13),
    WPAD_BUTTON_FS_C = (1 << 14),

    WPAD_BUTTON_FS_ALL = 0x6000,

    // Classic Controller
    // >vL-H+R. lBYAXr<^
    WPAD_BUTTON_CL_UP = (1 << 0),
    WPAD_BUTTON_CL_LEFT = (1 << 1),
    WPAD_BUTTON_CL_ZR = (1 << 2),
    WPAD_BUTTON_CL_X = (1 << 3),
    WPAD_BUTTON_CL_A = (1 << 4),
    WPAD_BUTTON_CL_Y = (1 << 5),
    WPAD_BUTTON_CL_B = (1 << 6),
    WPAD_BUTTON_CL_ZL = (1 << 7),
    //						  (1 <<  8),
    WPAD_BUTTON_CL_FULL_R = (1 << 9),
    WPAD_BUTTON_CL_PLUS = (1 << 10),
    WPAD_BUTTON_CL_HOME = (1 << 11),
    WPAD_BUTTON_CL_MINUS = (1 << 12),
    WPAD_BUTTON_CL_FULL_L = (1 << 13),
    WPAD_BUTTON_CL_DOWN = (1 << 14),
    WPAD_BUTTON_CL_RIGHT = (1 << 15),

    WPAD_BUTTON_CL_ALL = 0xfeff,

    // Shinkansen train controller
    // shares the same format as the Classic Controller
    // (see WPADiExcludeButton)
    WPAD_BUTTON_TR_UP = WPAD_BUTTON_CL_UP,
    WPAD_BUTTON_TR_LEFT = WPAD_BUTTON_CL_LEFT,
    WPAD_BUTTON_TR_ZR = WPAD_BUTTON_CL_ZR,
    WPAD_BUTTON_TR_X = WPAD_BUTTON_CL_X,
    WPAD_BUTTON_TR_A = WPAD_BUTTON_CL_A,
    WPAD_BUTTON_TR_Y = WPAD_BUTTON_CL_Y,
    WPAD_BUTTON_TR_B = WPAD_BUTTON_CL_B,
    WPAD_BUTTON_TR_ZL = WPAD_BUTTON_CL_ZL,
    //						= WPAD_BUTTON_CL_8,
    WPAD_BUTTON_TR_FULL_R = WPAD_BUTTON_CL_FULL_R,
    WPAD_BUTTON_TR_PLUS = WPAD_BUTTON_CL_PLUS,
    WPAD_BUTTON_TR_HOME = WPAD_BUTTON_CL_HOME,
    WPAD_BUTTON_TR_MINUS = WPAD_BUTTON_CL_MINUS,
    WPAD_BUTTON_TR_FULL_L = WPAD_BUTTON_CL_FULL_L,
    WPAD_BUTTON_TR_DOWN = WPAD_BUTTON_CL_DOWN,
    WPAD_BUTTON_TR_RIGHT = WPAD_BUTTON_CL_RIGHT,

    WPAD_BUTTON_TR_ALL = WPAD_BUTTON_CL_ALL,
};

// WPADControlMotor
typedef u32 WPADMotorCommand;
enum WPADMotorCommand_et {
    WPAD_MOTOR_STOP = 0,   /* name known from asserts */
    WPAD_MOTOR_RUMBLE = 1, /* name known from asserts */
};

// WPADControlSpeaker
typedef u32 WPADSpeakerCommand;
enum WPADSpeakerCommand_et {
    WPAD_SPEAKER_OFF = 0,
    WPAD_SPEAKER_ON = 1, // might be ON? see HBMRemoteSpk.cpp
    WPAD_SPEAKER_MUTE = 2,
    WPAD_SPEAKER_UNMUTE = 3,
    WPAD_SPEAKER_PLAY = 4, // figured out from HBM usage

    // does the same thing as ENABLE? unless i'm missing something
    // not used so i don't know the context
    WPAD_SPEAKER_CMD_05 = 5,
};

// WPADControlDpd
typedef u32 WPADDpdCommand;
enum WPADDpdCommand_et {
    WPAD_DPD_DISABLE = 0x00,

    // the command here is actually the data format
    WPAD_DPD_BASIC = 0x01,
    WPAD_DPD_STANDARD = 0x03,
    WPAD_DPD_EXTENDED = 0x05,
};

// WPADControlBLC
typedef u8 WPADBLCCommand;
enum WPADBLCCommand_et {
    WPAD_BLC_DISABLE = 0x00,
    WPAD_BLC_CMD_55 = 0x55,

    /* NOTE: maybe? the code on this case in WPADControlBLC seems to follow what
     * WiiBrew describes as the initialization sequence after the generic one
     * (https://wiibrew.org/wiki/Wii_Balance_Board#Wii_Initialisation_Sequence).
     */
    WPAD_BLC_ENABLE = 0xaa,
};

// WPADMPStatus::stat
typedef u8 WPADMPStatusFlags;
enum WPADMPStatusFlags_et {
    WPAD_MPLS_STATUS_DATA_VALID = (1 << 7),
    WPAD_MPLS_STATUS_EXTENSION_DATA_VALID = (1 << 6),

    WPAD_MPLS_STATUS_YAW_SLOW_MODE = (1 << 3),
    WPAD_MPLS_STATUS_PITCH_SLOW_MODE = (1 << 2),
    WPAD_MPLS_STATUS_ROLL_SLOW_MODE = (1 << 1),
    WPAD_MPLS_STATUS_EXTENSION_CONNECTED = (1 << 0), // just that it's present; not that it's actually being used
};

// WPADGetAccGravityUnit
typedef u32 WPADAccGravityUnitType;
enum WPADAccGravityUnitType_et {
    WPAD_ACC_GRAVITY_UNIT_CORE,
    WPAD_ACC_GRAVITY_UNIT_FS,
};

typedef WUDAllocFunc WPADAllocFunc;
typedef WUDFreeFunc WPADFreeFunc;

typedef void (*WPADInitFunc)(void); // see __wpadInitSub in WPAD.c

typedef void (*WPADCallback)(WPADChannel chan, WPADResult result);

typedef void (*WPADSamplingCallback)(WPADChannel chan);
typedef void (*WPADConnectCallback)(WPADChannel chan, s32 result);
typedef void (*WPADExtensionCallback)(WPADChannel chan, WPADDeviceType devType);

typedef void (*WPADSimpleSyncCallback)(s32 result, s32 num);
typedef void (*WPADFlushCallback)(u32 result);

// [SGLEA4]/GormitiDebug.elf:.debug_info::0x79f49
typedef struct DPDObject {
    s16 x;      // size 0x02, offset 0x00
    s16 y;      // size 0x02, offset 0x02
    u16 size;   // size 0x02, offset 0x04
    u8 traceId; // size 0x01, offset 0x06
                // 1 byte padding
} DPDObject;    // size 0x08

// TODO: get a specific source (name, game id)
// TODO: check library version of game that has this
// dwarfv1_megadump.txt:21551-21559
typedef struct DPDObjEx {
    s16 range_x1; // size 0x02, offset 0x00
    s16 range_y1; // size 0x02, offset 0x02
    s16 range_x2; // size 0x02, offset 0x04
    s16 range_y2; // size 0x02, offset 0x06
    u16 pixel;    // size 0x02, offset 0x08
    s8 radius;    // size 0x01, offset 0x0a
                  // 1 byte padding
} DPDObjEx;       // size 0x0c

// [SPQE7T]/ISpyD.elf:.debug_info::0xd675b
typedef struct WPADInfo {
    BOOL dpd;       // size 0x04, offset 0x00
    BOOL speaker;   // size 0x04, offset 0x04
    BOOL attach;    // size 0x04, offset 0x08
    BOOL lowBat;    // size 0x04, offset 0x0c
    BOOL nearempty; // size 0x04, offset 0x10
    u8 battery;     // size 0x01, offset 0x14
    u8 led;         // size 0x01, offset 0x15
    u8 protocol;    // size 0x01, offset 0x16
    u8 firmware;    // size 0x01, offset 0x17
} WPADInfo;         // size 0x18

// [SGLEA4]/GormitiDebug.elf:.debug_info::0x7ab19
typedef struct WPADStatus {
    WPADButton button;                   // size 0x02, offset 0x00
    s16 accX;                            // size 0x02, offset 0x02
    s16 accY;                            // size 0x02, offset 0x04
    s16 accZ;                            // size 0x02, offset 0x06
    DPDObject obj[WPAD_MAX_DPD_OBJECTS]; // size 0x20, offset 0x08
    u8 dev;                              // size 0x01, offset 0x28
    s8 err;                              // size 0x01, offset 0x29
} WPADStatus;                            // size 0x2a

/* The following take their initial members from WPADStatus instead of including
 * an instance of it. For ease of use?
 */

// TODO: get a specific source (name, game id)
// TODO: check library version of game that has this
// dwarfv1_megadump.txt:21560-21570
typedef struct WPADStatusEx {
    union {
        WPADStatus base;
        struct {
            WPADButton button;                   // size 0x02, offset 0x00
            s16 accX;                            // size 0x02, offset 0x02
            s16 accY;                            // size 0x02, offset 0x04
            s16 accZ;                            // size 0x02, offset 0x06
            DPDObject obj[WPAD_MAX_DPD_OBJECTS]; // size 0x20, offset 0x08
            u8 dev;                              // size 0x01, offset 0x28
            s8 err;                              // size 0x01, offset 0x29
        };
    };

    DPDObjEx exp[WPAD_MAX_DPD_OBJECTS]; // size 0x30, offset 0x2a
} WPADStatusEx;                         // size 0x5a

// [SGLEA4]/GormitiDebug.elf:.debug_info::0x79e65
typedef struct WPADFSStatus {
    union {
        WPADStatus base;
        struct {
            WPADButton button;                   // size 0x02, offset 0x00
            s16 accX;                            // size 0x02, offset 0x02
            s16 accY;                            // size 0x02, offset 0x04
            s16 accZ;                            // size 0x02, offset 0x06
            DPDObject obj[WPAD_MAX_DPD_OBJECTS]; // size 0x20, offset 0x08
            u8 dev;                              // size 0x01, offset 0x28
            s8 err;                              // size 0x01, offset 0x29
        };
    };

    s16 fsAccX;  // size 0x02, offset 0x2a
    s16 fsAccY;  // size 0x02, offset 0x2c
    s16 fsAccZ;  // size 0x02, offset 0x2e
    s8 fsStickX; // size 0x01, offset 0x30
    s8 fsStickY; // size 0x01, offset 0x31
} WPADFSStatus;  // size 0x32

// [SGLEA4]/GormitiDebug.elf:.debug_info::0x7aba2
typedef struct WPADCLStatus {
    union {
        WPADStatus base;
        struct {
            WPADButton button;                   // size 0x02, offset 0x00
            s16 accX;                            // size 0x02, offset 0x02
            s16 accY;                            // size 0x02, offset 0x04
            s16 accZ;                            // size 0x02, offset 0x06
            DPDObject obj[WPAD_MAX_DPD_OBJECTS]; // size 0x20, offset 0x08
            u8 dev;                              // size 0x01, offset 0x28
            s8 err;                              // size 0x01, offset 0x29
        };
    };

    WPADExtButton clButton; // size 0x02, offset 0x2a
    s16 clLStickX;          // size 0x02, offset 0x2c
    s16 clLStickY;          // size 0x02, offset 0x2e
    s16 clRStickX;          // size 0x02, offset 0x30
    s16 clRStickY;          // size 0x02, offset 0x32
    u8 clTriggerL;          // size 0x01, offset 0x34
    u8 clTriggerR;          // size 0x01, offset 0x35
} WPADCLStatus;             // size 0x36

// [SGLEA4]/GormitiDebug.elf:.debug_info::0x7acba
typedef struct WPADTRStatus {
    WPADButton button;                   // size 0x02, offset 0x00
    s16 accX;                            // size 0x02, offset 0x02
    s16 accY;                            // size 0x02, offset 0x04
    s16 accZ;                            // size 0x02, offset 0x06
    DPDObject obj[WPAD_MAX_DPD_OBJECTS]; // size 0x20, offset 0x08
    u8 dev;                              // size 0x01, offset 0x28
    s8 err;                              // size 0x01, offset 0x29

    WPADExtButton trButton; // size 0x02, offset 0x2a
    u8 brake;               // size 0x01, offset 0x2c
    u8 mascon;              // size 0x01, offset 0x2d
} WPADTRStatus;             // size 0x2e

// [SGLEA4]/GormitiDebug.elf:.debug_info::0x7ad79
typedef struct WPADBLStatus {
    WPADButton button;                   // size 0x02, offset 0x00
    s16 accX;                            // size 0x02, offset 0x02
    s16 accY;                            // size 0x02, offset 0x04
    s16 accZ;                            // size 0x02, offset 0x06
    DPDObject obj[WPAD_MAX_DPD_OBJECTS]; // size 0x20, offset 0x08
    u8 dev;                              // size 0x01, offset 0x28
    s8 err;                              // size 0x01, offset 0x29

    u16 press[4]; // size 0x08, offset 0x2a
    s8 temp;      // size 0x01, offset 0x32
    u8 battery;   // size 0x01, offset 0x33
} WPADBLStatus;   // size 0x34

// [SGLEA4]/GormitiDebug.elf:.debug_info::0x7ae44
typedef struct WPADMPStatus {
    WPADButton button;                   // size 0x02, offset 0x00
    s16 accX;                            // size 0x02, offset 0x02
    s16 accY;                            // size 0x02, offset 0x04
    s16 accZ;                            // size 0x02, offset 0x06
    DPDObject obj[WPAD_MAX_DPD_OBJECTS]; // size 0x20, offset 0x08
    u8 dev;                              // size 0x01, offset 0x28
    s8 err;                              // size 0x01, offset 0x29

    // [SGLEA4]/GormitiDebug.elf:.debug_info::0x7af2c
    union /* explicitly untagged */
    {
        // Takes its members from WPADFSStatus
        // [SGLEA4]/GormitiDebug.elf:.debug_info::0x7af54
        struct /* explicitly untagged */
        {
            s16 fsAccX;  // size 0x02, offset 0x00
            s16 fsAccY;  // size 0x02, offset 0x02
            s16 fsAccZ;  // size 0x02, offset 0x04
            s8 fsStickX; // size 0x01, offset 0x06
            s8 fsStickY; // size 0x01, offset 0x07
        } fs;            // size 0x08

        // Takes its members from WPADCLStatus
        // [SGLEA4]/GormitiDebug.elf:.debug_info::0x7afbb
        struct /* explicitly untagged */
        {
            WPADExtButton clButton; // size 0x02, offset 0x00
            s16 clLStickX;          // size 0x02, offset 0x02
            s16 clLStickY;          // size 0x02, offset 0x04
            s16 clRStickX;          // size 0x02, offset 0x06
            s16 clRStickY;          // size 0x02, offset 0x08
            u8 clTriggerL;          // size 0x01, offset 0x0a
            u8 clTriggerR;          // size 0x01, offset 0x0b
        } cl;                       // size 0x0c
    } ext;                          // size 0x0c, offset 0x2a

    WPADMPStatusFlags stat; // size 0x01, offset 0x36
    u8 reserved;            // size 0x01, offset 0x37

    s16 pitch;  // size 0x02, offset 0x38
    s16 yaw;    // size 0x02, offset 0x3a
    s16 roll;   // size 0x02, offset 0x3c
} WPADMPStatus; // size 0x3e

// [SGLEA4]/GormitiDebug.elf:.debug_info::0x7b056
typedef struct WPADBKStatus {
    WPADButton button;                   // size 0x02, offset 0x00
    s16 accX;                            // size 0x02, offset 0x02
    s16 accY;                            // size 0x02, offset 0x04
    s16 accZ;                            // size 0x02, offset 0x06
    DPDObject obj[WPAD_MAX_DPD_OBJECTS]; // size 0x20, offset 0x08
    u8 dev;                              // size 0x01, offset 0x28
    s8 err;                              // size 0x01, offset 0x29

    byte_t bulk[21];   // size 0x15, offset 0x2a
    byte_t padding[1]; // size 0x01, offset 0x3f
} WPADBKStatus;        // size 0x40

typedef struct WPADVSStatus {
    WPADButton button;                   // size 0x02, offset 0x00
    s16 accX;                            // size 0x02, offset 0x02
    s16 accY;                            // size 0x02, offset 0x04
    s16 accZ;                            // size 0x02, offset 0x06
    DPDObject obj[WPAD_MAX_DPD_OBJECTS]; // size 0x20, offset 0x08
    u8 dev;                              // size 0x01, offset 0x28
    s8 err;                              // size 0x01, offset 0x29

    u16 at_0x2a[5]; // size 0x0a, offset 0x2a
    u8 at_0x34;     // size 0x02, offset 0x34
    // 1 byte padding (alignment? probably)
    u16 at_0x36[5]; // size 0x0a, offset 0x36
    u8 at_0x40;     // size 0x02, offset 0x40
    // 1 byte padding (alignment? probably)
    u16 at_0x42; // size 0x02, offset 0x42
    u8 at_0x44;  // size 0x01, offset 0x44
                 // 1 byte padding (alignment? probably)
} WPADVSStatus;  // size 0x46 (see __wpadFmt2Size)

typedef struct WPADAccGravityUnit {
    // probably maybe
    s16 x;            // size 0x02, offset 0x00
    s16 y;            // size 0x02, offset 0x02
    s16 z;            // size 0x02, offset 0x04
} WPADAccGravityUnit; // size 0x06

/*******************************************************************************
 * internal types
 */

typedef struct WPADGameInfo {
    OSTime timestamp; // size 0x08, offset 0x00
    u16 gameName[17]; // size 0x22, offset 0x08
    char gameID[4];   // size 0x04, offset 0x2a
    u8 gameType;      // size 0x01, offset 0x2e
    u8 checksum;      // size 0x01, offset 0x2f
    byte_t unknown[8]; // size 0x08, offset 0x30
} WPADGameInfo;        // size 0x38

typedef struct WPADUnkStatus {
    WPADStatus base;              // at 0x00
    u8 field_0x2a[0x60 - 0x2a];   // at 0x2a
} WPADUnkStatus;                  // size 0x60

typedef struct WPADMEMControlBlock {
    BOOL used;          // at 0x00
    u8* p_buf;          // at 0x04
    u16 len;            // at 0x08
    u32 addr;           // at 0x0c
    WPADCallback callback; // at 0x10
} WPADMEMControlBlock; // size 0x14

typedef struct WPADMemBlock {
    BOOL busy;         // at 0x00
    const u8* data;    // at 0x04
    BOOL len;          // at 0x08
    BOOL addr;         // at 0x0c
    WPADCallback cb;   // at 0x10
} WPADMemBlock;        // size 0x14

typedef struct WPADCommand {
    u32 command;          // at 0x00
    u8 data[22];          // at 0x04
    u16 len;              // at 0x1a
    void* readBuf;        // at 0x1c
    u16 readLen;          // at 0x20
    u32 readAddr;         // at 0x24
    WPADInfo* info;       // at 0x28
    WPADCallback callback; // at 0x2c
} WPADCommand;            // size 0x30

typedef struct WPADCmdQueue {
    s8 head;          // at 0x00
    s8 tail;          // at 0x01
    WPADCommand* cmd; // at 0x04
    u32 cmdlen;       // at 0x08
} WPADCmdQueue;       // size 0x0c

typedef struct WPADDevConfig {
    DPDObject obj[WPAD_MAX_DPD_OBJECTS]; // at 0x00
    WPADAccGravityUnit acc_0g;                      // at 0x20
    WPADAccGravityUnit acc_1g;                      // at 0x26
    u8 motor;                            // at 0x2c
    u8 volume;                           // at 0x2d
#if SDK_AUG2010
    u8 unk_0x2e[0x30 - 0x2e];
#endif
} WPADDevConfig;

typedef struct WPADStick {
    s16 x;     // at 0x00
    s16 x_min; // at 0x02
    s16 x_max; // at 0x04
    s16 y;     // at 0x06
    s16 y_min; // at 0x08
    s16 y_max; // at 0x0a
} WPADStick;

typedef struct WPADMplsCalibration {
    f32 pitchZero;  // at 0x00
    f32 pitchScale; // at 0x04
    f32 yawZero;    // at 0x08
    f32 yawScale;   // at 0x0c
    f32 rollZero;   // at 0x10
    f32 rollScale;  // at 0x14
    s32 degrees;    // at 0x18
} WPADMplsCalibration;

typedef struct WPADFsConfig {
    WPADStick stick; // at 0x00
    WPADAccGravityUnit acc_0g;  // at 0x0c
    WPADAccGravityUnit acc_1g;  // at 0x12
} WPADFsConfig;

typedef struct WPADClConfig {
    WPADStick lstk; // at 0x00
    WPADStick rstk; // at 0x0c
    u8 triggerL;    // at 0x18
    u8 triggerR;    // at 0x19
} WPADClConfig;

typedef struct WPADExtConfig {
    union {
        WPADFsConfig fs;
        WPADClConfig cl;
#if SDK_AUG2010
        u8 bytes[0x1c];
#else
        u8 bytes[0x18];
#endif
    };
#if SDK_AUG2010
    struct WPADMplsConfig {
        WPADMplsCalibration high; // at 0x00
        WPADMplsCalibration low;  // at 0x1c
        u32 calibCRC;             // at 0x38
        u16 calibID;              // at 0x3c
    } mpls;
#endif
} WPADExtConfig;

#define LINT_NUM_MAX_LENGTH 64
#define LINT_NUM_MAX_BUFSIZ (1 + LINT_NUM_MAX_LENGTH + 1)

typedef struct WPADControlBlock {
    /* 0x000 */ WPADGameInfo gameInfo;
    /* 0x038 */ s32 gameInfoErr[2];
    /* 0x040 */ WPADUnkStatus prBuf[1];
    /* 0x0A0 */ WPADUnkStatus rxBufs[2];
    /* 0x160 */ WPADCmdQueue stdCmdQueue;
    /* 0x16C */ WPADCommand stdCmdQueueList[WPAD_COMMAND_CMD_MAX_LEN];
    /* 0x5EC */ WPADCmdQueue extCmdQueue;
    /* 0x5F8 */ WPADCommand extCmdQueueList[WPAD_COMMAND_EXT_MAX_LEN];
    /* 0x778 */ WPADInfo info;
    /* 0x790 */ WPADInfo* infoOut;
    /* 0x794 */ WPADDevConfig devConf;
    /* 0x7C4 */ WPADExtConfig extConf;
    /* 0x7DC */ WPADCallback cmdBlkCallback;
    /* 0x7E0 */ WPADExtensionCallback extensionCallback;
    /* 0x7E4 */ WPADConnectCallback connectCallback;
    /* 0x7E8 */ WPADSamplingCallback samplingCallback;
    /* 0x7EC */ void* samplingBufs_ptr;
    /* 0x7F0 */ u32 samplingBufIndex;
    /* 0x7F4 */ u32 samplingBufLength;
    /* 0x7F8 */ u32 dataFormat;
    /* 0x7FC */ s32 status;
    /* 0x800 */ u8 statusReqBusy;
    /* 0x801 */ u8 devType;
    /* 0x802 */ u8 devMode;
    /* 0x803 */ s8 devHandle;
#if SDK_AUG2010
    /* 0x908 */ int at_0x908;
    /* 0x90c */ u8 rxBufIndex;
    /* 0x90d */ s8 at_0x90d;
    /* 0x90e */ u8 dpdDummyObjSize;
    /* 0x90f */ u8 currentDpdCommand;
    /* 0x910 */ u8 pendingDpdCommand;
#else
    /* 0x804 */ u16 dpdDummyObjSize;
    /* 0x806 */ u8 rxBufIndex;
    /* 0x807 */ u8 reqVolume;
    /* 0x808 */ WPADCallback reqVolCb;
#endif
    /* 0x80C */ u8 radioQuality;
    /* 0x80D */ u8 radioQualityOkMs;
    /* 0x80E */ u8 audioFrames;
    /* 0x810 */ BOOL motorBusy;
    /* 0x814 */ BOOL motorRunning;
    /* 0x818 */ BOOL used;
    /* 0x81C */ BOOL handshakeFinished;
    /* 0x820 */ BOOL oldFw;
    /* 0x824 */ OSThreadQueue threadQueue;
#if SDK_AUG2010
    WPADCallback vsmCallback;
    u8 controlMplsBusy;
    u8 mplsCBReadBuf[2];
    u8 mplsCBCounter;
    u8 pendingMplsCommand;
    u8 noParseMplsCount;
    u8 isInitingMpls;
    u8 hasReadExtType2;
    u8 at_0x93c;
    u8 parseMPState;
    u8 wmParamOffset;
    u8 certWorkCounter;
    u16 certWorkMs;
    s16 certStateWorkMs;
    s8 certChallengeRandomBit;
    u8 certWorkBusy;
    s8 certValidityStatus;
    s8 certState;
    u32* certParamPtr;
    u32 certLintX[1 + 16 + 1];
    u32 certLintY[1 + 16 + 1];
    u32 certLintBig[LINT_NUM_MAX_BUFSIZ];
    int at_0xae4;
#endif
    /* 0x830 */ OSTime lastUpdateTime;
#if SDK_AUG2010
    u16 filterDiff[WPAD_MAX_NZFILTERS];
    u16 filterSame[WPAD_MAX_NZFILTERS];
#else
    /* 0x838 */ u16 diffCountDpd;
    /* 0x83A */ u16 hystCountDpd;
    /* 0x83C */ u16 diffCountAcc;
    /* 0x83E */ u16 hystCountAcc;
    /* 0x840 */ u16 diffCountfsAcc;
    /* 0x842 */ u16 hystCountfsAcc;
#endif
    /* 0x844 */ OSTime lastReportSendTime;
    /* 0x850 */ u8 cmdTimeoutAction;
    /* 0x851 */ u8 calibrated;
    /* 0x852 */ u16 recalibrateCount;
    /* 0x854 */ u8 key[16];
    /* 0x864 */ u8 ft[8];
    /* 0x86C */ u8 sb[8];
    /* 0x874 */ u8 wmReadDataBuf[64];
    /* 0x8B4 */ void* wmReadDataPtr;
    /* 0x8B8 */ u32 wmReadAddr;
    /* 0x8BC */ s32 wmReadErr;
    /* 0x8C0 */ u16 wmReadLength;
    /* 0x8C2 */ u8 keyIdx;
    /* 0x8C3 */ u8 radioSensitivity;
    /* 0x8C4 */ u16 packetCnt;
    /* 0x8C6 */ u8 disconnect;
    /* 0x8C7 */ u8 lastReportId;
#if SDK_AUG2010
    WPADCallback getInfoCB;
    u8 getInfoBusy;
    u8 extState;
    u8 savePower;
    u8 blcBattery;
    u8 savedDevType;
    u8 extWasDisconnected;
    s16 reconnectExtMs;
    WPADMemBlock memBlock;
    WPADCallback controlMplsCB;
    u8 parseMPBuf;
    u8 certProbeByte;
    u8 dpdBusy;
    u8 interleaveFlags;
    u32 mplsCBReadAddress;
    u8 mplsCBState;
    u8 mplsUptimeMs;
    s8 certMayVerifyByCalibBlock;
    u8 unk_0xbaf[0xbb1 - 0xbaf];
    u8 certProbeStartingValue;
    u16 lastMplsCalibID;
    u32 lastMplsCalibCRC;
    u8 noParseExtCount;
    s8 extErr;
    u8 extDataLength;
    u8 extDevType;
    u8 currPwmDuty;
    u8 pendingPwmDuty;
    u8 unk_0xbbe[0xbc0 - 0xbbe];
    u8 extDataBuf[32];
#else
    /* 0x8C8 */ u8 extDataBuf[0x8e0 - 0x8c8];
#endif
} WPADControlBlock;

#if SDK_AUG2010
#define DIFF_COUNT_DPD(p_wpd) ((p_wpd)->filterDiff[WPAD_NZFILTER_DPD])
#define HYST_COUNT_DPD(p_wpd) ((p_wpd)->filterSame[WPAD_NZFILTER_DPD])
#define DIFF_COUNT_ACC(p_wpd) ((p_wpd)->filterDiff[WPAD_NZFILTER_ACC])
#define HYST_COUNT_ACC(p_wpd) ((p_wpd)->filterSame[WPAD_NZFILTER_ACC])
#define DIFF_COUNT_FS_ACC(p_wpd) ((p_wpd)->filterDiff[WPAD_NZFILTER_EXT])
#define HYST_COUNT_FS_ACC(p_wpd) ((p_wpd)->filterSame[WPAD_NZFILTER_EXT])
#else
#define DIFF_COUNT_DPD(p_wpd) ((p_wpd)->diffCountDpd)
#define HYST_COUNT_DPD(p_wpd) ((p_wpd)->hystCountDpd)
#define DIFF_COUNT_ACC(p_wpd) ((p_wpd)->diffCountAcc)
#define HYST_COUNT_ACC(p_wpd) ((p_wpd)->hystCountAcc)
#define DIFF_COUNT_FS_ACC(p_wpd) ((p_wpd)->diffCountfsAcc)
#define HYST_COUNT_FS_ACC(p_wpd) ((p_wpd)->hystCountfsAcc)
#endif

#if SDK_AUG2010
extern WPADControlBlock* __rvl_p_wpadcb[WPAD_MAX_CONTROLLERS];
#define _wpdcb __rvl_p_wpadcb
#else
extern WPADControlBlock* _wpdcb[WPAD_MAX_CONTROLLERS];
#endif

extern WPADMEMControlBlock _wmb[WPAD_MAX_CONTROLLERS];
extern SCBtDeviceInfoArray _scArray;

/*******************************************************************************
 * functions
 */

BOOL WPADIsEnabledVSM(void);
BOOL WPADIsEnabledTRN(void);
BOOL WPADIsEnabledGTR(void);
BOOL WPADIsEnabledDRM(void);
BOOL WPADIsEnabledTKO(void);
BOOL WPADIsEnabledTBL(void);
BOOL WPADIsEnabledBLK(void);

// Likely overridden by a WBC-specific library
__attribute__((weak)) WPADResult WBCSetupCalibration(void);
__attribute__((weak)) signed WBCGetCalibrationStatus(void);
__attribute__((weak)) signed WBCGetBatteryLevel(u8);
__attribute__((weak)) WPADResult WBCRead(WPADBLStatus *, f64 *, int);
__attribute__((weak)) WPADResult WBCSetZEROPoint(f64 *, int);
__attribute__((weak)) WPADResult WBCGetTGCWeight(f64, f64 *, WPADBLStatus *);

void WPADInit(void);
void WPADShutdown(void);

BOOL WPADStartSimpleSync(void);
BOOL WPADStartFastSimpleSync(void);
BOOL WPADStopSimpleSync(void);
BOOL WPADCancelSyncDevice(void);
WPADSimpleSyncCallback WPADSetSimpleSyncCallback(WPADSimpleSyncCallback cb);
void WPADRegisterAllocator(WPADAllocFunc alloc, WPADFreeFunc free);
u32 WPADGetWorkMemorySize(void);
s32 WPADGetStatus(void);
u8 WPADGetRadioSensitivity(WPADChannel chan);
void WPADGetAddress(WPADChannel chan, BD_ADDR_PTR addr);
u8 WPADGetSensorBarPosition(void);

void WPADGetAccGravityUnit(WPADChannel chan, WPADAccGravityUnitType type, WPADAccGravityUnit *acc);

void WPADDisconnect(WPADChannel chan);
WPADResult WPADProbe(WPADChannel chan, WPADDeviceType *devTypeOut);
WPADSamplingCallback WPADSetSamplingCallback(WPADChannel chan, WPADSamplingCallback cb);
WPADConnectCallback WPADSetConnectCallback(WPADChannel chan, WPADConnectCallback cb);
WPADExtensionCallback WPADSetExtensionCallback(WPADChannel chan, WPADExtensionCallback cb);
WPADDataFormat WPADGetDataFormat(WPADChannel chan);
WPADResult WPADSetDataFormat(WPADChannel chan, WPADDataFormat fmt);

WPADResult WPADGetInfoAsync(WPADChannel chan, WPADInfo *info, WPADCallback cb);
void WPADControlMotor(WPADChannel chan, WPADMotorCommand command);
void WPADEnableMotor(BOOL enabled);
BOOL WPADIsMotorEnabled(void);
WPADResult WPADControlLed(WPADChannel chan, u8 ledFlags, WPADCallback cb);
BOOL WPADSaveConfig(WPADFlushCallback cb);

/* NOTE: status should match the WPADStatus type for the channel; a check
 * against the currently assigned device type is made to know how much to copy
 *
 * for example, if devType[chan] == WPAD_DEV_CLASSIC, status should be a
 * pointer to WPADCLStatus cast to a pointer to WPADStatus
 */
void WPADRead(WPADChannel chan, WPADStatus *status);
void WPADSetAutoSamplingBuf(WPADChannel chan, void *buf, u32 length);
u32 WPADGetLatestIndexInBuf(WPADChannel chan);

BOOL WPADIsSpeakerEnabled(WPADChannel chan);
WPADResult WPADControlSpeaker(WPADChannel chan, WPADSpeakerCommand command, WPADCallback cb);
u8 WPADGetSpeakerVolume(void);
void WPADSetSpeakerVolume(u8 vol);

BOOL WPADCanSendStreamData(WPADChannel chan);
WPADResult WPADSendStreamData(WPADChannel chan, void *p_buf, u16 len);
u8 WPADGetDpdSensitivity(void);
BOOL WPADIsDpdEnabled(WPADChannel chan);

WPADResult WPADControlDpd(WPADChannel chan, WPADDpdCommand command, WPADCallback cb);
WPADResult WPADControlBLC(WPADChannel chan, WPADBLCCommand command, WPADCallback cb);

void WPADRecalibrate(WPADChannel chan);
BOOL WPADIsUsedCallbackByKPAD(void);
void WPADSetCallbackByKPAD(BOOL isKPAD);

void WPADSetAutoSleepTime(u8 min);
void WPADSetControllerLastDataUpdateTime(int min);
void WPADResetAutoSleepTimeCount(WPADChannel chan);

BOOL WPADSetAcceptConnection(u8 accept);
BOOL WPADGetAcceptConnection(void);

/*******************************************************************************
 * internal functions
 */

BOOL OnShutdown(BOOL final, u32 event);

void WPADiCreateKey(s32 chan);
void WPADiDecode(s32 chan, void *p_buf, u16 len, u16 offset);
s32 WPADiHIDParser(u8 chan, u8 *data);
void WPADiClearQueue(WPADCmdQueue *queue);
BOOL WPADiSendSetReportType(WPADCmdQueue *queue, u32 fmt, WPADCallback callback);
BOOL WPADiSendWriteDataCmd(WPADCmdQueue *queue, u8 cmd, u32 addr, WPADCallback callback);
BOOL WPADiSendReadData(WPADCmdQueue *queue, void *p_buf, u16 len, u32 addr, WPADCallback callback);
BOOL WPADiSendWriteData(WPADCmdQueue *queue, void *p_buf, u16 len, u32 addr, WPADCallback callback);
BOOL WPADiSendSetPort(WPADCmdQueue *queue, u8 pattern, WPADCallback callback);
BOOL WPADiSendDPDCSB(WPADCmdQueue *queue, BOOL enable, WPADCallback callback);
#if SDK_AUG2010
BOOL WPADiSendGetContStat(WPADCmdQueue *queue, WPADInfo *info, WPADCallback callback);
#else
BOOL WPADiSendGetContStat(WPADCmdQueue *queue, WPADInfo *info, u32 addr, WPADCallback callback);
#endif
BOOL WPADiSendEnableDPD(WPADCmdQueue *queue, BOOL enable, WPADCallback callback);
BOOL WPADiSendMuteSpeaker(WPADCmdQueue *queue, BOOL enable, WPADCallback callback);
BOOL WPADiSendEnableSpeaker(WPADCmdQueue *queue, BOOL enable, WPADCallback callback);
BOOL WPADiSendStreamData(WPADCmdQueue *queue, void *p_buf, u16 len);

void WPADiCopyOut(s32 chan);
void WPADiExcludeButton(s32 chan);
s32 WPADiGetStatus(s32 chan);
void WPADiShutdown();
void WPADiDisconnect(s32 chan, BOOL polite);
void WPADiCheckContInputs(s32 chan);
s32 WPADiRetrieveChannel(u8 dev_handle);
s32 WPADiSendData(s32 chan, WPADCommand cmd);
BOOL WPADiGetCommand(WPADCmdQueue *queue, WPADCommand *cmd);
BOOL WPADiPopCommand(WPADCmdQueue *queue);
BOOL __wpadPushCommand(WPADCmdQueue *queue, WPADCommand cmd);
BOOL WPADiProcessCommand(s32 chan);
BOOL WPADiProcessExtCommand(s32 chan);
void WPADiRumbleMotor(s32 chan, BOOL sendCmd);
void WPADiRadioSensitivity(s32 chan);
void WPADiContMapTableUpdate(void);
void WPADiAfh(void);
void WPADiGetScSettings(void);
void WPADiConnCallback(u8 dev_handle, u8 open);
void WPADiRecvCallback(u8 dev_handle, u8 *p_rpt, u16);

void WPADiManageHandler(OSAlarm *alarm, OSContext *context);
void WPADiManageHandler0(OSAlarm *alarm, OSContext *context);
s8 __wpadGetQueueSize(WPADCmdQueue *queue);
BOOL WPADiIsAvailableCmdQueue(WPADCmdQueue *queue, s8 cmd_num);
BOOL WPADiIsCoreFormat(u32 fmt);
BOOL WPADiIsFsFormat(u32 fmt);
BOOL WPADiIsClFormat(u32 fmt);
BOOL IsControllerDataChanged(WPADControlBlock *p_wpd, void *p_curr, void *p_prev);

#ifdef __cplusplus
}
#endif

#endif // RVL_SDK_WPAD_H
