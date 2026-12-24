#ifndef RVL_SDK_DVD_FS_H
#define RVL_SDK_DVD_FS_H
#include "common.h"
#include "rvl/DVD/dvd.h"
#include "rvl/OS.h" // IWYU pragma: export


#ifdef __cplusplus
extern "C" {
#endif

extern OSThreadQueue __DVDThreadQueue;
extern u32 __DVDLongFileNameFlag;

void __DVDFSInit(void);
s32 DVDConvertPathToEntrynum(const char *path);
BOOL DVDFastOpen(s32 entrynum, DVDFileInfo *info);
BOOL DVDOpen(const char *path, DVDFileInfo *info);
BOOL DVDClose(DVDFileInfo *info);
BOOL DVDGetCurrentDir(char *buffer, u32 maxlen);
BOOL DVDChangeDir(const char *dirName);
BOOL DVDReadAsyncPrio(DVDFileInfo *info, void *dst, s32 size, s32 offset, DVDAsyncCallback callback, s32 prio);
s32 DVDReadPrio(DVDFileInfo *info, void *dst, s32 size, s32 offset, s32 prio);
int DVDSeekAsyncPrio(DVDFileInfo *info, s32 offset, DVDAsyncCallback callback, s32 prio);
s32 DVDSeekPrio(DVDFileInfo *info, s32 offset, s32 prio);
s32 DVDGetFileInfoStatus(const DVDFileInfo *info);
BOOL DVDFastOpenDir(s32 entrynum, DVDDir *dir);
BOOL DVDOpenDir(const char *dirName, DVDDir *dir);
int DVDReadDir(DVDDir *dir, DVDDirEntry *dirent);
int DVDCloseDir(DVDDir *dir);
void DVDRewindDir(DVDDir *dir);
void *DVDGetFSTLocation(void);
s32 DVDGetTransferredSize(DVDFileInfo *info);
void DVDGetEntrynum(void);
void DVDGetEntryName(void);

#ifdef __cplusplus
}
#endif
#endif
