#include <rvl/dsp.h>

void __DSP_debug_printf(const char* fmt, ...) {}

static DSPTask* __DSPGetCurrentTask(void) {
    return __DSP_curr_task;
}
