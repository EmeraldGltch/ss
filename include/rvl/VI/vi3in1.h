#ifndef RVL_SDK_VI_VI3IN1_H
#define RVL_SDK_VI_VI3IN1_H
#include "common.h"
#include "rvl/VI/vi.h"
#ifdef __cplusplus
extern "C" {
#endif

void __VISetVolume(u8 volumeL, u8 volumeR);
void __VISetYUVSEL(VIBool outsel);
void __VISetTiming(VITiming timing);
void __VISetFilter4EURGB60(VIBool enable);
void __VISetVBICtrl(VIBool cgms, VIBool wss, VIBool cc);
void __VISetCGMS(void);
void __VISetCGMSClear(void);
void __VISetWSS(void);
void __VISetClosedCaption(void);
void __VISetMacrovisionImm(VIMacroVisionObj *mparam);
void __VISetMacrovision(void);
void __VISetGammaImm(VIGammaObj *gamma);
void __VISetGamma1_0(void);
void __VISetGamma(void);
void __VISetTrapFilterImm(VIBool filter);
void __VISetTrapFilter(void);
void __VISetRGBOverDrive(void);
void VISetRGBModeImm(void);
void __VISetRGBModeImm(void);

void __VISetRevolutionModeSimple(void);

#ifdef __cplusplus
}
#endif
#endif
