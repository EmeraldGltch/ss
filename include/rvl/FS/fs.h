#ifndef RVL_SDK_FS_H
#define RVL_SDK_FS_H
#include "common.h"
#include "rvl/IPC.h" // IWYU pragma: export


#ifdef __cplusplus
extern "C" {
#endif

#define FS_MAX_PATH 64
#define ISFS_INODE_NAMELEN 12

#define ISFS_ERROR_OK 0
#define ISFS_ERROR_INVALID (-101)
#define ISFS_ERROR_ACCESS (-102)
#define ISFS_ERROR_CORRUPT (-103)
#define ISFS_ERROR_NOTREADY (-104)
#define ISFS_ERROR_EXISTS (-105)
#define ISFS_ERROR_NOEXISTS (-106)
#define ISFS_ERROR_MAXFILES (-107)
#define ISFS_ERROR_MAXBLOCKS (-108)
#define ISFS_ERROR_MAXFD (-109)
#define ISFS_ERROR_MAXDEPTH (-110)
#define ISFS_ERROR_OPENFD (-111)
#define ISFS_ERROR_ECC_CRIT (-114)
#define ISFS_ERROR_NOTEMPTY (-115)
#define ISFS_ERROR_HMAC (-116)
#define ISFS_ERROR_UNKNOWN (-117)
#define ISFS_ERROR_BUSY (-118)
#define ISFS_ERROR_SHUTDOWN (-119)

typedef s32 ISFSError;
typedef void (*ISFSCallback)(IOSError result, void *arg);

typedef struct FSStats {
    char UNK_0x0[0x1C];
} FSStats;


// Could be more fields, but not larger than 32B
typedef struct FSFileStats {
    union {
        u32 length; // at 0x0
        u32 size;
    };
    union {
        u32 position; // at 0x4
        u32 offset;
    };
} FSFileStats ALIGN_DECL(32);

typedef struct ISFSPathAttrArgs {
    IOSUid ownerId;         // at 0x0
    IOSGid groupId;         // at 0x4
    char path[FS_MAX_PATH]; // at 0x6
    u8 ownerAccess;         // at 0x46
    u8 groupAccess;         // at 0x47
    u8 othersAccess;        // at 0x48
    u8 attr;                // at 0x49
} ISFSPathAttrArgs;

typedef struct ISFSPathsArgs {
    u8 path1[FS_MAX_PATH]; // at 0x0
    u8 path2[FS_MAX_PATH]; // at 0x40
} ISFSPathsArgs;


s32 ISFS_OpenLib(void);
s32 ISFS_CreateDir(const u8 *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm);
s32 ISFS_CreateDirAsync(
    const u8 *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm, ISFSCallback callback, void *callbackArg
);
s32 ISFS_ReadDir(const u8 *path, u8 *filesOut, u32 *fileCountOut);
s32 ISFS_ReadDirAsync(const u8 *path, u8 *filesOut, u32 *fileCountOut, ISFSCallback callback, void *callbackArg);
s32 ISFS_GetAttr(
    const u8 *path, IOSUid *ownerIdOut, IOSGid *groupIdOut, u32 *attrOut, u32 *ownerPermOut, u32 *groupPermOut,
    u32 *otherPermOut
);
s32 ISFS_GetAttrAsync(
    const u8 *path, IOSUid *ownerIdOut, IOSGid *groupIdOut, u32 *attrOut, u32 *ownerPermOut, u32 *groupPermOut,
    u32 *otherPermOut, ISFSCallback callback, void *callbackArg
);
s32 ISFS_Delete(const u8 *path);
s32 ISFS_DeleteAsync(const u8 *path, ISFSCallback callback, void *callbackArg);
s32 ISFS_Rename(const u8 *from, const u8 *to);
s32 ISFS_RenameAsync(const u8 *from, const u8 *to, ISFSCallback callback, void *callbackArg);
s32 ISFS_GetUsage(const u8 *path, u32 *blockCountOut, u32 *fileCountOut);
s32 ISFS_CreateFile(const u8 *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm);
s32 ISFS_CreateFileAsync(
    const u8 *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm, ISFSCallback callback, void *callbackArg
);
IOSFd ISFS_Open(const u8 *path, u32 mode);
IOSFd ISFS_OpenAsync(const u8 *path, u32 mode, ISFSCallback callback, void *callbackArg);
s32 ISFS_GetFileStats(IOSFd fd, FSFileStats *statsOut);
s32 ISFS_GetFileStatsAsync(IOSFd fd, FSFileStats *statsOut, ISFSCallback callback, void *callbackArg);
s32 ISFS_Seek(IOSFd fd, s32 offset, u32 mode);
s32 ISFS_SeekAsync(IOSFd fd, s32 offset, u32 mode, ISFSCallback callback, void *callbackArg);
s32 ISFS_Read(s32 fd, u8 *dst, u32 len);
s32 ISFS_ReadAsync(IOSFd fd, u8 *dst, u32 len, ISFSCallback callback, void *callbackArg);
s32 ISFS_Write(IOSFd fd, const u8 *src, u32 len);
s32 ISFS_WriteAsync(IOSFd fd, const u8 *src, u32 len, ISFSCallback callback, void *callbackArg);
s32 ISFS_Close(IOSFd fd);
s32 ISFS_CloseAsync(IOSFd fd, ISFSCallback callback, void *callbackArg);
s32 ISFS_ShutdownAsync(ISFSCallback callback, void *callbackArg);

#ifdef __cplusplus
}
#endif
#endif
