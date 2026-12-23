#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 **addrList; } UnkStruct_020af374;

UnkStruct_020af374 *getlocalhost(void);
BOOL IsPrivateIP(s32 *);

u32 GetLocalIP_NATify(void) {
    s32 i;
    UnkStruct_020af374 *h;
    u32 addr = 0;
    s32 *e;
    h = getlocalhost();
    if (h == NULL) return addr;
    for (i = 0;; i++) {
        e = h->addrList[i];
        if (e == NULL) break;
        if (*e != 0x0100007f) {
            addr = *e;
            if (IsPrivateIP(e)) return addr;
        }
    }
    return addr;
}

#pragma thumb reset
