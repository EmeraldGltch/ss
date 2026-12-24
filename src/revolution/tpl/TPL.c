#include <rvl/tpl.h>
#include <rvl/os.h>

void TPLBind(TPLPalette* ptr) {
    u16 i;

    if (ptr->version != 2142000) {
        OSPanic(__FILE__, 0x19, "invalid version number for texture palette");
    }

    ptr->descriptors = (TPLDescriptor*)(((u32)(ptr->descriptors)) + ((u32)ptr));

    for (i = 0; i < ptr->numImages; i++) {
        if (ptr->descriptors[i].texHeader) {
            ptr->descriptors[i].texHeader = (TPLHeader*)(((u32)(ptr->descriptors[i].texHeader)) + ((u32)ptr));

            if (!ptr->descriptors[i].texHeader->unpacked) {
                ptr->descriptors[i].texHeader->data = (char*)((u32)(ptr->descriptors[i].texHeader->data) + (u32)ptr);
                ptr->descriptors[i].texHeader->unpacked = 1;
            }
        }

        if (ptr->descriptors[i].clutHeader) {
            ptr->descriptors[i].clutHeader = (TPLClutHeader*)((u32)(ptr->descriptors[i].clutHeader) + (u32)ptr);

            if (!ptr->descriptors[i].clutHeader->unpacked) {
                ptr->descriptors[i].clutHeader->data = (char*)((u32)(ptr->descriptors[i].clutHeader->data) + (u32)ptr);
                ptr->descriptors[i].clutHeader->unpacked = 1;
            }
        }
    }
}

TPLDescriptor* TPLGet(TPLPalette* ptr, u32 id) {
    id %= ptr->numImages;
    return &ptr->descriptors[id];
}
