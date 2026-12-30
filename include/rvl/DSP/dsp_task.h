#ifndef RVL_SDK_DSP_TASK_H
#define RVL_SDK_DSP_TASK_H
#include "common.h"
#ifdef __cplusplus
extern "C" {
#endif

// Forward declarations
typedef struct DSPTask;
typedef struct OSContext;

typedef enum {
    DSP_TASK_ACTIVE = (1 << 0),
    DSP_TASK_CANCELED = (1 << 1),
} DSPTaskFlags;

typedef enum {
    DSP_TASK_STATE_0,
    DSP_TASK_STATE_1,
    DSP_TASK_STATE_2,
    DSP_TASK_STATE_3,
} DSPTaskState;

typedef void (*DSPTaskCallback)(struct DSPTask *task);

typedef struct DSPTask {
    vu32 state; // at 0x0
    union {
        u32 prio; // at 0x4
        u32 priority;
    };
    vu32 flags; // at 0x8
    union {
        void *iramMmemAddr; // at 0xC
        void *iram_mmem_addr;
    };
    union {
        u32 iramMmemLen; // at 0x10
        u32 iram_length;
    };
    union {
        void *iramDspAddr; // at 0x14
        u32 iram_addr;
    };
    union {
        void *dram_mmem_addr; // at 0x18
        void *dramMmemAddr;
        u32 iramDspLen;
    };
    union {
        u32 dram_length; // at 0x1C
        u32 dramMmemLen;
    };
    union {
        u32 dram_addr; // at 0x20
        UNKWORD WORD_0x20;
    };
    union {
        u16 dsp_init_vector; // at 0x24
        u16 startVector;
    };
    union {
        u16 dsp_resume_vector; // at 0x26
        u16 resumeVector;
    };
    union {
        DSPTaskCallback init_cb; // at 0x28
        DSPTaskCallback initCallback;
    };
    union {
        DSPTaskCallback res_cb; // at 0x2C
        DSPTaskCallback resumeCallback;
    };
    union {
        DSPTaskCallback done_cb; // at 0x30
        DSPTaskCallback doneCallback;
    };
    union {
        DSPTaskCallback req_cb; // at 0x34
        DSPTaskCallback requestCallback;
    };
    struct DSPTask *next; // at 0x38
    struct DSPTask *prev; // at 0x3C
} DSPTask;


extern BOOL __DSP_rude_task_pending;
extern DSPTask *__DSP_rude_task;
extern DSPTask *__DSP_tmp_task;
extern DSPTask *__DSP_last_task;
extern DSPTask *__DSP_first_task;
extern DSPTask *__DSP_curr_task;

void __DSPHandler(s16 intr, struct OSContext *ctx);
void __DSP_exec_task(DSPTask *task1, DSPTask *task2);
void __DSP_boot_task(DSPTask *task);
void __DSP_insert_task(DSPTask *task);
void __DSP_add_task(DSPTask *task);
void __DSP_remove_task(DSPTask *task);
DSPTask *__DSPGetCurrentTask(void);

#ifdef __cplusplus
}
#endif
#endif
