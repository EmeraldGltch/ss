#ifndef RVL_SDK_WPAD_MEMORY_H
#define RVL_SDK_WPAD_MEMORY_H

#include "common.h"
#include "rvl/OS/OSTime.h"
#include "rvl/WPAD/WPAD.h"


/*******************************************************************************
 * macros
 */

#define WM_MEM_ADDR(addr_) ((addr_) & 0xffff)
#define WM_EXT_REG_ADDR(type_, addr_) (((addr_) & 0xffff) | ((WPAD_EXT_REG_##type_) << 16) | (1 << 26))

/*******************************************************************************
 * types
 */

#ifdef __cplusplus
extern "C" {
#endif

typedef u8 WPADExtRegType;
enum WPADExtRegType_et {
    WPAD_EXT_REG_SPEAKER = 0xa2,
    WPAD_EXT_REG_EXTENSION = 0xa4,
    WPAD_EXT_REG_MOTION_PLUS = 0xa6,
    WPAD_EXT_REG_DPD = 0xb0,
};

// https://wiibrew.org/wiki/Wiimote#EEPROM_Memory

/*******************************************************************************
 * functions
 */

void WPADiClearMemBlock(WPADChannel chan);

WPADResult
WPADWriteExtReg(WPADChannel chan, const void *data, u16 length, WPADExtRegType extReg, u16 address, WPADCallback cb);

#ifdef __cplusplus
}
#endif

#endif // RVL_SDK_WPAD_MEMORY_H
