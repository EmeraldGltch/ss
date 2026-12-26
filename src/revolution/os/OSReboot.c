#include <rvl/os.h>

static void* SaveEnd;
static void* SaveStart;

void __OSReboot(u32 resetCode, u32 bootDol) {
    OSContext exceptionContext;
    char* argvToPass;

	OSDisableInterrupts();
    OSSetArenaLo((void*)0x81280000);
    OSSetArenaHi((void*)0x812f0000);
    argvToPass = NULL;
    __OSNextPartitionType = *(u32*)0x80003194;
    __OSBootDol(bootDol, resetCode | 0x80000000, (const char**)&argvToPass);
}

void OSGetSaveRegion(void** start, void** end) {
    *start = SaveStart;
    *end = SaveEnd;
}
