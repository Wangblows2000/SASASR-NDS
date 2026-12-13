#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 **addrList; } UnkStruct_020af374;

UnkStruct_020af374 *func_0209bff0(void);
BOOL func_0209c044(s32 *);

u32 func_020af374(void) {
    s32 i;
    UnkStruct_020af374 *h;
    u32 addr = 0;
    s32 *e;
    h = func_0209bff0();
    if (h == NULL) return addr;
    for (i = 0;; i++) {
        e = h->addrList[i];
        if (e == NULL) break;
        if (*e != 0x0100007f) {
            addr = *e;
            if (func_0209c044(e)) return addr;
        }
    }
    return addr;
}

#pragma thumb reset
