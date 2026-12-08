#include <nitro/types.h>

#pragma thumb on

extern u32 data_02124164;
extern u32 data_02124168;
BOOL func_020c0bc8(void *mgr, void *p1, u32 *addr, u32 size, u32 align);
BOOL func_020c0ce8(void *mgr, void *p1, u32 addr, u32 size);

u32 func_020c0fd8(u32 size, u32 is4pltt) {
    u32 sz;
    u32 addr;
    BOOL ok;
    if (size == 0) {
        sz = 8;
    } else {
        sz = (size + 7) & ~7;
    }
    if (sz >= 0x7fff8) return 0;
    if (is4pltt) {
        ok = func_020c0bc8(&data_02124164, &data_02124168, &addr, sz, 8);
        if (addr + sz > 0x10000) {
            func_020c0ce8(&data_02124164, &data_02124168, addr, sz);
            return 0;
        }
    } else {
        ok = func_020c0bc8(&data_02124164, &data_02124168, &addr, sz, 0x10);
    }
    if (ok) {
        return ((sz >> 3) << 16) | ((addr << 13) >> 16);
    }
    return 0;
}

#pragma thumb reset
