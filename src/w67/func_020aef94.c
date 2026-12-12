#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkAddr_020aef94;

typedef struct {
    s32 sock;
    u8 pad04[0x24];
    s32 f28;
    u8 pad2c[0x14];
    s32 f40;
} UnkStruct_020aef94;

void func_020af2dc(void **data, s32 *len);
BOOL func_0209bfd0(s32 sock);
s32 func_0209bdd8(s32 sock, void *data, s32 len, s32 flags, void *to, s32 tolen);
s32 func_0209be4c(s32 sock);
BOOL func_020ae304(UnkStruct_020aef94 *o, u32 addr, u16 port);
BOOL func_020ae394(UnkStruct_020aef94 *o, u32 addr, u16 port, s32 x);
void func_020af16c(UnkStruct_020aef94 *o);
void *func_020aec04(UnkStruct_020aef94 *o, u32 addr, u16 port);
BOOL func_020ad0c0(UnkStruct_020aef94 *o, void *peer, u32 addr, u16 port, s32 a, void *data, s32 len, s32 b);

static inline void clr8(void *p) {
    ((u32 *)p)[0] = 0;
    ((u32 *)p)[1] = 0;
}

#define NTOHS(x) ((u16)((u8)((x) >> 8) | (((x) << 8) & 0xff00)))

BOOL func_020aef94(UnkStruct_020aef94 *o, u32 addr, u16 port, void *data, s32 len) {
    s32 r;

    func_020af2dc(&data, &len);
    if (o->f40 != 3 && !func_0209bfd0(o->sock)) {
        return TRUE;
    }
    {
    UnkAddr_020aef94 sa = {0};
    sa.family = 2;
    sa.addr = addr;
    sa.port = NTOHS(port);
    r = func_0209bdd8(o->sock, data, len, 0, &sa, 8);
    }
    if (r == -1) {
        r = func_0209be4c(o->sock);
        if (r == -15) {
            if (!func_020ae304(o, addr, port)) {
                return FALSE;
            }
        } else if (r == -23) {
            if (!func_020ae394(o, addr, port, 1)) {
                return FALSE;
            }
        } else if (r == -42 || r == -6) {
            return TRUE;
        } else if (r == -42 || r == -6) {
            return TRUE;
        } else if (r != -35) {
            func_020af16c(o);
            return FALSE;
        }
    } else if (o->f28) {
        if (!func_020ad0c0(o, func_020aec04(o, addr, port), addr, port, 0, data, len, 1)) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
