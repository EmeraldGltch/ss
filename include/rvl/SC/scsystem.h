#ifndef RVL_SDK_SC_SCSYSTEM_H
#define RVL_SDK_SC_SCSYSTEM_H
#include "common.h"
#include "rvl/FS.h"   // IWYU pragma: export
#include "rvl/NAND.h" // IWYU pragma: export
#include "rvl/OS.h"   // IWYU pragma: export


#ifdef __cplusplus
extern "C" {
#endif

/**
 * SC/SYSCONF documentation from:
 * https://wiibrew.org/wiki//shared2/sys/SYSCONF
 */

typedef u32 SCStatus;
enum SCStatus_et
{
	SC_STATUS_OK,	/* name known from asserts */
	SC_STATUS_BUSY,
	SC_STATUS_FATAL,
	SC_STATUS_PARSE,
};

typedef enum {
    SC_CONF_FILE_SYSTEM,  //!< SYSCONF
    SC_CONF_FILE_PRODUCT, //!< setting.txt
    SC_CONF_FILE_MAX
} SCConfFile;

typedef enum {
    SC_ITEM_IPL_CB,
    SC_ITEM_IPL_AR,
    SC_ITEM_IPL_ARN,
    SC_ITEM_IPL_CD,
    SC_ITEM_IPL_CD2,
    SC_ITEM_IPL_DH,
    SC_ITEM_IPL_E60,
    SC_ITEM_IPL_EULA,
    SC_ITEM_IPL_FRC,
    SC_ITEM_IPL_IDL,
    SC_ITEM_IPL_INC,
    SC_ITEM_IPL_LNG,
    SC_ITEM_IPL_NIK,
    SC_ITEM_IPL_PC,
    SC_ITEM_IPL_PGS,
    SC_ITEM_IPL_SSV,
    SC_ITEM_IPL_SADR,
    SC_ITEM_IPL_SND,
    SC_ITEM_IPL_UPT,
    SC_ITEM_NET_CNF,
    SC_ITEM_NET_CTPC,
    SC_ITEM_NET_PROF,
    SC_ITEM_NET_WCPC,
    SC_ITEM_NET_WCFG,
    SC_ITEM_DEV_BTM,
    SC_ITEM_DEV_VIM,
    SC_ITEM_DEV_CTC,
    SC_ITEM_DEV_DSM,
    SC_ITEM_BT_DINF,
    SC_ITEM_ID_BT_CMPDEV_INFO,
    SC_ITEM_BT_SENS,
    SC_ITEM_BT_SPKV,
    SC_ITEM_BT_MOT,
    SC_ITEM_BT_BAR,
    SC_ITEM_DVD_CNF,
    SC_ITEM_WWW_RST,
    SC_ITEM_ID_MOTION_PLUS_MOVIE,
    SC_ITEM_ID_TEMPORARY_TITLE_ID,
    SC_ITEM_MAX
} SCItemID;


typedef enum {
    SC_ITEM_BIGARRAY = (1 << 5),
    SC_ITEM_SMALLARRAY = (2 << 5),
    SC_ITEM_BYTE = (3 << 5),
    SC_ITEM_SHORT = (4 << 5),
    SC_ITEM_LONG = (5 << 5),
    SC_ITEM_LONGLONG = (6 << 5),
    SC_ITEM_BOOL = (7 << 5)
} SCItemType;

typedef u8 SCType;

typedef void (*SCAsyncCallback)(NANDResult result);
typedef void (*SCFlushCallback)(SCStatus status);
typedef void (*SCReloadConfFileCallback)(s32 result);

typedef struct SCItem {
    union {
        u64 integer;
        char UNK_0x0[0x8];
    };
    union {
        u8 primType;
        u8 typeInteger;
    };
    union {
        u8 arrayType;
        u8 typeByteArray;
    };
    u8 pad_0xA[2];
    u32 nameLen; // at 0xC
    union {
        u32 dataLen;
        u32 dataSize;
    };
    const char *name; // at 0x14
    u8 *data;         // at 0x18
    union {
        u32 itemLen;
        u32 packedSize;
    };
} SCItem;

typedef struct SCControl {
    OSThreadQueue threadQueue; // at 0x0
    union {
        NANDFileInfo fileInfo; // at 0x8
        NANDFileInfo nandFileInfo;
    };
    union {
        NANDCommandBlock commandBlock; // at 0x94
        NANDCommandBlock nandCommandBlock;
    };
    union {
        u8 nandType;        // at 0x150
        NANDStatus nandStatus;
    } u;
    u8 nandStep;      // at 0x158
    u8 nandNeedClose; // at 0x159
    u8 reloadFileCount; // at 0x15A
    u8 pad_0x15B;
    SCReloadConfFileCallback reloadCallback; // at 0x15C
    s32 reloadResult;                        // at 0x160
    const char *reloadFileName[2];           // at 0x164
    u8 *reloadBufp[2];                       // at 0x16C
    u32 reloadSizeExpected[2];               // at 0x174
    u32 reloadedSize[2];                     // at 0x17C
    SCFlushCallback flushCallback;           // at 0x184
    s32 flushResult;                         // at 0x188
    u32 flushSize;                           // at 0x18C
} SCControl;

void SCInit(void);
SCStatus SCCheckStatus(void);
s32 SCReloadConfFileAsync(u8 *bufp, u32 bufSize, SCReloadConfFileCallback callback);

BOOL SCFindByteArrayItem(void *dst, u32 len, SCItemID id);
BOOL SCReplaceByteArrayItem(const void *src, u32 len, SCItemID id);

BOOL SCFindU8Item(u8 *dst, SCItemID id);
BOOL SCFindS8Item(s8 *dst, SCItemID id);
BOOL SCFindU32Item(u32 *dst, SCItemID id);
BOOL SCFindBoolItem(BOOL *dst, SCItemID id);

BOOL SCReplaceU8Item(u8 data, SCItemID id);

void SCFlushAsync(SCFlushCallback callback);

BOOL __SCIsDirty(void);
void __SCSetDirtyFlag(void);
void __SCClearDirtyFlag(void);

u8 *__SCGetConfBuf(void);
u32 __SCGetConfBufSize(void);

#ifdef __cplusplus
}
#endif
#endif
