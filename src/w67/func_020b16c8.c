#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkAddr_020b16c8;

typedef struct {
    UnkAddr_020b16c8 sa;
    u32 key;
    u32 time;
} UnkEntry_020b16c8;

typedef struct {
    u8 pad0[0x110];
    u8 flags;
    u8 pad111[3];
    UnkEntry_020b16c8 e[200];
} UnkStruct_020b16c8;

u32 func_0209c198(void);
void func_020b0ca4(s32 a, u32 key);
s32 func_020e2b34(void);

#define HTONL(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

BOOL func_020b16c8(UnkStruct_020b16c8 *c, s32 a1, UnkAddr_020b16c8 *from) {
    s32 i = 0;
    u32 now = func_0209c198();
    s32 slot = -1;
    s32 count = 0;

    if (!(c->flags & 0x80)) {
        func_020b0ca4(a1, 0);
        return TRUE;
    }
    for (; i < 200; i++) {
        if (slot == -1 && c->e[i].sa.addr == 0) {
            slot = i;
        }
        if (from->addr == c->e[i].sa.addr && from->port == c->e[i].sa.port) {
            count++;
        }
    }
    if (count > 5) {
        return FALSE;
    }
    if (slot == -1) {
        return FALSE;
    }
    c->e[slot].sa = *from;
    c->e[slot].key = HTONL((u32)((func_020e2b34() << 16) | func_020e2b34()));
    c->e[slot].time = now;
    func_020b0ca4(a1, c->e[slot].key);
    return TRUE;
}

#pragma thumb reset
