#include <nitro/types.h>

typedef struct {
    u8 pad[0x10];
    u32 netmask;
} UnkStruct_02121dd8;

extern UnkStruct_02121dd8 wfailed;
BOOL ip_islocal(u32 addr);

#pragma thumb on

BOOL is_broadcast(u32 addr) {
    BOOL r = FALSE;

    if (ip_islocal(addr)) {
        u32 host = ~wfailed.netmask;
        if (host == (host & addr)) {
            r = TRUE;
        }
    }
    return r;
}

#pragma thumb reset
