#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkSockAddr_020b185c;

typedef struct {
    UnkSockAddr_020b185c sa;
    u32 id;
    u32 time;
} UnkEntry_020b185c;

typedef struct {
    u8 pad[0x114];
    UnkEntry_020b185c tab[200];
} UnkStruct_020b185c;

u32 current_time(void);

void qr2_expire_ip_verify(UnkStruct_020b185c *c) {
    s32 i = 0;
    u32 now = current_time();
    for (; i < 200; i++) {
        if (c->tab[i].sa.addr != 0 && now - c->tab[i].time > 4000) {
            c->tab[i].sa.addr = 0;
        }
    }
}

#pragma thumb reset
