#include <nitro/types.h>

#pragma thumb on

u32 func_020d00b8(u32 mask) {
    u32 size = 0;
    if (mask & 0x001) {
        size += 0x20000;
    }
    if (mask & 0x002) {
        size += 0x20000;
    }
    if (mask & 0x004) {
        size += 0x20000;
    }
    if (mask & 0x008) {
        size += 0x20000;
    }
    if (mask & 0x010) {
        size += 0x10000;
    }
    if (mask & 0x020) {
        size += 0x4000;
    }
    if (mask & 0x040) {
        size += 0x4000;
    }
    if (mask & 0x080) {
        size += 0x8000;
    }
    if (mask & 0x100) {
        size += 0x4000;
    }
    return size;
}

#pragma thumb reset
