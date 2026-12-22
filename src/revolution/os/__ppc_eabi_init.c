#include <rvl/os.h>

asm void __init_hardware(void) {
    nofralloc

    mfmsr r0
    ori r0, r0, 0x2000
    mtmsr r0
    mflr r31
    bl __OSPSInit
    bl __OSFPRInit
    bl __OSCacheInit
    mtlr r31
    blr
}

asm void __flush_cache(void* addr, size_t size) {
    nofralloc

    lis r5, 0xffff
    ori r5, r5, 0xfff1
    and r5, r5, r3
    subf r3, r5, r3
    add r4, r4, r3

    loop:
        dcbst r0, r5
        sync
        icbi r0, r5
        addic r5, r5, 0x8
        addic. r4, r4, -0x8
        bge loop

        isync
        blr
}

asm void __init_user(void) {
    fralloc

    bl __init_cpp

    frfree
    blr
}

void __init_cpp(void) {
    const VoidFunc* constructor;

    for (constructor = _ctors; *constructor; constructor++) {
        (*constructor)();
    }
}

void exit(int status) {
    const VoidFunc* destructor;

    for (destructor = _dtors; *destructor; destructor++) {
        (*destructor)();
    }

    PPCHalt();
}
