#ifndef RVL_SDK_DVD_ID_UTILS_H
#define RVL_SDK_DVD_ID_UTILS_H
#include "common.h"
#include "rvl/DVD/dvd.h"

#ifdef __cplusplus
extern "C" {
#endif

int DVDCompareDiskID(const DVDDiskID *id1, const DVDDiskID *id2);
DVDDiskID *DVDGenerateDiskID(DVDDiskID *id, const char *game, const char *company, u8 diskNum, u8 version);

#ifdef __cplusplus
}
#endif
#endif
