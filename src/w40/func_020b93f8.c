#include <nitro/types.h>

typedef struct {
    u8 pad[0x10];
    u32 netmask;
} UnkStruct_02121dd8;

extern UnkStruct_02121dd8 data_02121dd8;
BOOL func_020b93b0(u32 addr);

#pragma thumb on

BOOL func_020b93f8(u32 addr) {
    BOOL r = FALSE;

    if (func_020b93b0(addr)) {
        u32 host = ~data_02121dd8.netmask;
        if (host == (host & addr)) {
            r = TRUE;
        }
    }
    return r;
}

#pragma thumb reset
