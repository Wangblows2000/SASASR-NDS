#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad[0x33]; u8 sack; u8 pad2[6]; u16 mss; } UnkStruct_020ba4dc;

void func_020ba4dc(u8 *tcp, UnkStruct_020ba4dc *c) {
    s32 n;
    u8 *p;
    u32 len;
    c->mss = 0x218;
    n = (s32)(tcp[12] & 0xf0) / 4 - 20;
    p = tcp + 20;
    while (n-- > 0) {
        switch (*p++) {
        case 0:
            return;
        case 1:
            break;
        case 2:
            if (n <= 2) return;
            if (*p != 4) return;
            n -= 3;
            c->mss = (p[1] << 8) | p[2];
            p += 3;
            break;
        case 4:
            if (n <= 0) return;
            if (*p != 2) return;
            c->sack = 1;
            p++;
            n--;
            break;
        default:
            if (n <= 0) return;
            len = *p;
            if (len < 2) return;
            len--;
            n -= len;
            p += len;
            break;
        }
    }
}

#pragma thumb reset
