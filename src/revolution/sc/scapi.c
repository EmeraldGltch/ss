#include <rvl/sc.h>

u8 SCGetAspectRatio(void) {
    u8 aspect;

    if (!SCFindU8Item(&aspect, SC_ITEM_IPL_AR)) {
        aspect = 0;
    } else {
        if (aspect != 1) {
            aspect = 0;
        }
    }

    return aspect;
}

s8 SCGetDisplayOffsetH(void) {
    s8 offset;

    if (!SCFindS8Item(&offset, SC_ITEM_IPL_DH)) {
        offset = 0;
    } else {
        if (offset < -32) {
            offset = -32;
        } else if (offset > 32) {
            offset = 32;
        }
    }

    offset &= ~1;
    return offset;
}

u8 SCGetEuRgb60Mode(void) {
    u8 mode;

    if (!SCFindU8Item(&mode, SC_ITEM_IPL_E60)) {
        mode = 0;
    } else {
        if (mode != 1) {
            mode = 0;
        }
    }

    return mode;
}

BOOL SCGetIdleMode(SCIdleMode* info) {
    return SCFindByteArrayItem(info, sizeof(*info), SC_ITEM_IPL_IDL);
}

u8 SCGetLanguage(void) {
    u8 lang;
    s8 area;

    if (!SCFindU8Item(&lang, SC_ITEM_IPL_LNG)) {
        area = SCGetProductArea();

        if (area == 0) {
            lang = SC_LANG_JP;
        } else {
            lang = SC_LANG_EN;
        }
    } else {
        if (lang > SC_LANG_KR) {
            lang = SC_LANG_EN;
        }
    }

    return lang;
}

u8 SCGetProgressiveMode(void) {
    u8 mode;

    if (!SCFindU8Item(&mode, SC_ITEM_IPL_PGS)) {
        mode = 0;
    } else {
        if (mode != 1) {
            mode = 0;
        }
    }

    return mode;
}

u8 SCGetScreenSaverMode(void) {
    u8 mode;

    if (!SCFindU8Item(&mode, SC_ITEM_IPL_SSV)) {
        mode = 1;
    } else {
        if (mode != 1) {
            mode = 0;
        }
    }

    return mode;
}

u8 SCGetSoundMode(void) {
    u8 mode;

    if (!SCFindU8Item(&mode, SC_ITEM_IPL_SND)) {
        mode = 1;
    } else {
        if (mode != 0 && mode != 1 && mode != 2) {
            mode = 1;
        }
    }

    return mode;
}

u32 SCGetCounterBias(void) {
    u32 bias;

    if (!SCFindU32Item(&bias, SC_ITEM_IPL_CB)) {
        bias = 189388800;
    }

    return bias;
}

BOOL SCGetBtDeviceInfoArray(SCBtDeviceInfoArray* info) {
    return SCFindByteArrayItem(info, sizeof(SCBtDeviceInfoArray), SC_ITEM_BT_DINF);
}

BOOL SCSetBtDeviceInfoArray(const SCBtDeviceInfoArray* info) {
    return SCReplaceByteArrayItem(info, sizeof(SCBtDeviceInfoArray), SC_ITEM_BT_DINF);
}

BOOL SCGetBtCmpDevInfoArray(SCBtCmpDevInfoArray* info) {
    return SCFindByteArrayItem(info, sizeof(SCBtCmpDevInfoArray), SC_ITEM_ID_BT_CMPDEV_INFO);
}

BOOL SCSetBtCmpDevInfoArray(const SCBtCmpDevInfoArray* info) {
    return SCReplaceByteArrayItem(info, sizeof(SCBtCmpDevInfoArray), SC_ITEM_ID_BT_CMPDEV_INFO);
}

u32 SCGetBtDpdSensibility(void) {
    u32 sensibility;

    if (!SCFindU32Item(&sensibility, SC_ITEM_BT_SENS)) {
        sensibility = 2;
    } else {
        if (sensibility < 1) {
            sensibility = 1;
        } else if (sensibility > 5) {
            sensibility = 5;
        }
    }

    return sensibility;
}

BOOL SCGetMplsMoviePlay(void) {
    BOOL play;

    if (!SCFindBoolItem(&play, SC_ITEM_ID_MOTION_PLUS_MOVIE)) {
        play = FALSE;
    }

    return play;
}

u8 SCGetWpadMotorMode(void) {
    u8 mode;

    if (!SCFindU8Item(&mode, SC_ITEM_BT_MOT)) {
        mode = 1;
    } else {
        if (mode != 1) {
            mode = 0;
        }
    }

    return mode;
}

BOOL SCSetWpadMotorMode(u8 mode) {
    return SCReplaceU8Item(mode, SC_ITEM_BT_MOT);
}

u8 SCGetWpadSensorBarPosition(void) {
    u8 pos;

    if (!SCFindU8Item(&pos, SC_ITEM_BT_BAR)) {
        pos = 0;
    } else {
        if (pos != 1) {
            pos = 0;
        }
    }

    return pos;
}

u8 SCGetWpadSpeakerVolume(void) {
    u8 volume;

    if (!SCFindU8Item(&volume, SC_ITEM_BT_SPKV)) {
        volume = 0x59;
    } else {
        if (volume > 0x7F) {
            volume = 0x7F;
        }
    }

    return volume;
}

BOOL SCSetWpadSpeakerVolume(u8 volume) {
    return SCReplaceU8Item(volume, SC_ITEM_BT_SPKV);
}
