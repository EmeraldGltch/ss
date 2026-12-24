#ifndef RVL_SDK_IPC_CLT_H
#define RVL_SDK_IPC_CLT_H
#include "common.h"
#include "rvl/OS.h" // IWYU pragma: export


#ifdef __cplusplus
extern "C" {
#endif

/**
 * Documentation from:
 * https://wiibrew.org/wiki/IOS
 * https://wiibrew.org/wiki/IOS/Resource_request
 * http://wiibrew.org/wiki/IPC_(SDK)
 */

typedef enum {
    IPC_RESULT_FATAL_ERROR = -119,
    IPC_RESULT_BUSY,
    IPC_RESULT_NOTEMPTY = -115,
    IPC_RESULT_ECC_CRIT,
    IPC_RESULT_OPENFD = -111,
    IPC_RESULT_MAXFD = -109,
    IPC_RESULT_MAXBLOCKS,
    IPC_RESULT_MAXFILES,
    IPC_RESULT_NOEXISTS,
    IPC_RESULT_EXISTS,
    IPC_RESULT_CORRUPT = -103,
    IPC_RESULT_ACCESS,
    IPC_RESULT_INVALID,

    IPC_RESULT_ALLOC_FAILED = -22,
    IPC_RESULT_ECC_CRIT_INTERNAL = -12,
    IPC_RESULT_BUSY_INTERNAL = -8,
    IPC_RESULT_NOEXISTS_INTERNAL = -6,
    IPC_RESULT_CONN_MAX_INTERNAL = -5,
    IPC_RESULT_INVALID_INTERNAL = -4,
    IPC_RESULT_EXISTS_INTERNAL = -2,
    IPC_RESULT_ACCESS_INTERNAL = -1,

    IPC_RESULT_OK = 0
} IPCResult;

typedef s32 IOSFd;
typedef s32 IOSError;
typedef u32 IOSUid;
typedef u16 IOSGid;
typedef s32 IOSHeapId;

#define IOS_ERROR_OK 0
#define IOS_ERROR_ACCESS (-1)
#define IOS_ERROR_EXISTS (-2)
#define IOS_ERROR_INTR (-3)
#define IOS_ERROR_INVALID (-4)
#define IOS_ERROR_MAX (-5)
#define IOS_ERROR_NOEXISTS (-6)
#define IOS_ERROR_QEMPTY (-7)
#define IOS_ERROR_QFULL (-8)
#define IOS_ERROR_UNKNOWN (-9)
#define IOS_ERROR_NOTREADY (-10)
#define IOS_ERROR_ECC (-11)
#define IOS_ERROR_ECC_CRIT (-12)
#define IOS_ERROR_BADBLOCK (-13)
#define IOS_ERROR_INVALID_OBJTYPE (-14)
#define IOS_ERROR_INVALID_RNG (-15)
#define IOS_ERROR_INVALID_FLAG (-16)
#define IOS_ERROR_INVALID_FORMAT (-17)
#define IOS_ERROR_INVALID_VERSION (-18)
#define IOS_ERROR_INVALID_SIGNER (-19)
#define IOS_ERROR_FAIL_CHECKVALUE (-20)
#define IOS_ERROR_FAIL_INTERNAL (-21)
#define IOS_ERROR_FAIL_ALLOC (-22)
#define IOS_ERROR_INVALID_SIZE (-23)

typedef enum {
    IPC_REQ_NONE,
    IPC_REQ_OPEN,
    IPC_REQ_CLOSE,
    IPC_REQ_READ,
    IPC_REQ_WRITE,
    IPC_REQ_SEEK,
    IPC_REQ_IOCTL,
    IPC_REQ_IOCTLV
} IPCRequestType;

typedef enum {
    IPC_OPEN_NONE = 0,
    IPC_OPEN_READ = (1 << 0),
    IPC_OPEN_WRITE = (1 << 1),
    IPC_OPEN_RW = IPC_OPEN_READ | IPC_OPEN_WRITE
} IPCOpenMode;

typedef enum {
    IPC_SEEK_BEG,
    IPC_SEEK_CUR,
    IPC_SEEK_END,
} IPCSeekMode;

typedef s32 (*IPCAsyncCallback)(s32 result, void *arg);

typedef struct IPCIOVector {
    void *base; // at 0x0
    u32 length; // at 0x4
} IPCIOVector;


typedef struct IPCOpenArgs {
    const char *path; // at 0x0
    IPCOpenMode mode; // at 0x4
} IPCOpenArgs;

typedef struct IPCReadWriteArgs {
    void *data; // at 0x0
    u32 length; // at 0x4
} IPCReadWriteArgs;

typedef struct IPCSeekArgs {
    s32 offset;       // at 0x0
    IPCSeekMode mode; // at 0x4
} IPCSeekArgs;

typedef struct IPCIoctlArgs {
    s32 type;    // at 0x0
    void *in;    // at 0x4
    s32 inSize;  // at 0x8
    void *out;   // at 0xC
    s32 outSize; // at 0x10
} IPCIoctlArgs;

typedef struct IPCIoctlvArgs {
    s32 type;             // at 0x0
    u32 inCount;          // at 0x4
    u32 outCount;         // at 0x8
    IPCIOVector *vectors; // at 0xC
} IPCIoctlvArgs;

typedef struct IPCRequest {
    IPCRequestType type; // at 0x0
    s32 ret;             // at 0x4
    s32 fd;              // at 0x8
    union {
        IPCOpenArgs open;
        IPCReadWriteArgs rw;
        IPCSeekArgs seek;
        IPCIoctlArgs ioctl;
        IPCIoctlvArgs ioctlv;
    }; // at 0xC
} IPCRequest;

typedef struct IPCRequestEx {
    IPCRequest base;           // at 0x0
    IPCAsyncCallback callback; // at 0x20
    void *callbackArg;         // at 0x24
    BOOL reboot;               // at 0x28
    OSThreadQueue queue;       // at 0x2C
    char padding[64 - 0x34];
} IPCRequestEx;

IOSError IPCCltInit(void);
IOSError IPCCltReInit(void);
IOSError IOS_OpenAsync(const char *path, u32 flags, IPCAsyncCallback callback, void *callbackArg);
IOSError IOS_Open(const char *path, u32 flags);
IOSError IOS_CloseAsync(IOSFd fd, IPCAsyncCallback callback, void *callbackArg);
IOSError IOS_Close(IOSFd fd);
IOSError IOS_ReadAsync(IOSFd fd, void *buf, u32 len, IPCAsyncCallback callback, void *callbackArg);
IOSError IOS_Read(IOSFd fd, void *buf, u32 len);
IOSError IOS_WriteAsync(IOSFd fd, void *buf, u32 len, IPCAsyncCallback callback, void *callbackArg);
IOSError IOS_Write(IOSFd fd, void *buf, u32 len);
IOSError IOS_SeekAsync(IOSFd fd, s32 offset, u32 whence, IPCAsyncCallback callback, void *callbackArg);
IOSError IOS_Seek(IOSFd fd, s32 offset, u32 whence);
IOSError IOS_IoctlAsync(
    IOSFd fd, s32 cmd, void *input, u32 inputLen, void *output, u32 outputLen, IPCAsyncCallback callback,
    void *callbackArg
);
IOSError IOS_Ioctl(IOSFd fd, s32 cmd, void *input, u32 inputLen, void *output, u32 outputLen);
IOSError IOS_IoctlvAsync(
    IOSFd fd, s32 cmd, u32 readCount, u32 writeCount, IPCIOVector *vectors, IPCAsyncCallback callback, void *callbackArg
);
IOSError IOS_Ioctlv(IOSFd fd, s32 cmd, u32 readCount, u32 writeCount, IPCIOVector *vectors);
IOSError IOS_IoctlvReboot(IOSFd fd, s32 cmd, u32 readCount, u32 writeCount, IPCIOVector *vectors);

#ifdef __cplusplus
}
#endif
#endif
