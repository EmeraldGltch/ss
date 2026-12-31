#ifndef RVL_SDK_SC_SCAPI_H
#define RVL_SDK_SC_SCAPI_H
#include "common.h"
#include "context_bte.h"
#ifdef __cplusplus
extern "C" {
#endif

/**
 * SC/SYSCONF documentation from:
 * https://wiibrew.org/wiki//shared2/sys/SYSCONF
 */

typedef enum {
    SC_ASPECT_STD,
    SC_ASPECT_WIDE
} SCAspectRatio;

typedef enum {
    SC_EURGB_50_HZ,
    SC_EURGB_60_HZ
} SCEuRgb60Mode;

typedef enum {
    SC_LANG_JP,
    SC_LANG_EN,
    SC_LANG_DE,
    SC_LANG_FR,
    SC_LANG_SP,
    SC_LANG_IT,
    SC_LANG_NL,
    SC_LANG_ZH_S,
    SC_LANG_ZH_T,
    SC_LANG_KR,
} SCLanguage;

typedef u8 SCSoundMode;
enum SCSoundMode_et
{
	SC_SND_MONO,
	SC_SND_STEREO,
	SC_SND_SURROUND
};

typedef enum {
    SC_SENSOR_BAR_BOTTOM,
    SC_SENSOR_BAR_TOP
} SCSensorBarPos;

typedef struct SCIdleMode {
    u8 wc24;      // at 0x0
    u8 slotLight; // at 0x1
} SCIdleMode;

#define SC_MAX_DEV_ENTRY_FOR_STD 10
#define SC_MAX_DEV_ENTRY_FOR_SMP 6
#define SC_MAX_DEV_ENTRY (SC_MAX_DEV_ENTRY_FOR_STD + SC_MAX_DEV_ENTRY_FOR_SMP)

typedef struct SCDevInfo {
    char devName[20];      // at 0x00
    char at_0x14[1];
    char UNK_0x15[0xB];
    LINK_KEY linkKey;      // at 0x20
    char UNK_0x30[0x10];
} SCDevInfo;               // size 0x40

typedef struct SCBtDeviceInfo {
    u8 mac[6];     // at 0x0
    char name[64]; // at 0x6
} SCBtDeviceInfo; // size 0x46

typedef struct SCBtDeviceInfoArray {
    u8 numRemotes;                 // at 0x0
    SCBtDeviceInfo registered[SC_MAX_DEV_ENTRY_FOR_STD]; // at 0x1
    SCBtDeviceInfo active[SC_MAX_DEV_ENTRY_FOR_SMP];      // at 0x2BD
} SCBtDeviceInfoArray;

typedef struct SCBtDeviceInfoSingle {
    BD_ADDR bd_addr;
    u8 bd_name[64];
} SCBtDeviceInfoSingle;

typedef struct SCBtCmpDevInfoSingle {
    BD_ADDR bd_addr;
    u8 bd_name[64];
    u8 link_key[16];
} SCBtCmpDevInfoSingle;

typedef struct SCBtCmpDevInfoArray {
    u8 num;
    SCBtCmpDevInfoSingle info[SC_MAX_DEV_ENTRY_FOR_SMP];
} SCBtCmpDevInfoArray;

u8 SCGetAspectRatio(void);
s8 SCGetDisplayOffsetH(void);
u8 SCGetEuRgb60Mode(void);
BOOL SCGetIdleMode(SCIdleMode *mode);
u8 SCGetLanguage(void);
u8 SCGetProgressiveMode(void);
u8 SCGetScreenSaverMode(void);
SCSoundMode SCGetSoundMode(void);
u32 SCGetCounterBias(void);
BOOL SCGetBtDeviceInfoArray(SCBtDeviceInfoArray *info);
BOOL SCSetBtDeviceInfoArray(const SCBtDeviceInfoArray *info);
BOOL SCGetBtCmpDevInfoArray(SCBtCmpDevInfoArray *info);
BOOL SCSetBtCmpDevInfoArray(const SCBtCmpDevInfoArray *info);
u32 SCGetBtDpdSensibility(void);
BOOL SCGetMplsMoviePlay(void);
u8 SCGetWpadMotorMode(void);
BOOL SCSetWpadMotorMode(u8 mode);
u8 SCGetWpadSensorBarPosition(void);
u8 SCGetWpadSpeakerVolume(void);
BOOL SCSetWpadSpeakerVolume(u8 vol);

#ifdef __cplusplus
}
#endif
#endif
