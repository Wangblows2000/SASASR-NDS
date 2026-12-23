#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkSockAddr_020b180c;

typedef struct {
    UnkSockAddr_020b180c sa;
    u32 id;
    u32 time;
} UnkEntry_020b180c;

typedef struct {
    u8 pad[0x114];
    UnkEntry_020b180c tab[200];
} UnkStruct_020b180c;

BOOL qr2_check_ip_verify(UnkStruct_020b180c *c, UnkSockAddr_020b180c *sa, u32 id) {
    s32 i;
    for (i = 0; i < 200; i++) {
        if (sa->addr == c->tab[i].sa.addr && sa->port == c->tab[i].sa.port && id == c->tab[i].id) {
            c->tab[i].sa.addr = 0;
            c->tab[i].sa.port = 0;
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset
