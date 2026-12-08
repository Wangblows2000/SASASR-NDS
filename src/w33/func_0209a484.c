#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

u64 func_020d7dd8(void);

BOOL func_0209a484(u8 aid, u32 v) {
    if (data_02120d5c == NULL) {
        return FALSE;
    }
    data_02120d5c->conn[aid].unk2C = v;
    *(u64 *)data_02120d5c->conn[aid].time = func_020d7dd8();
    return TRUE;
}

#pragma thumb reset
