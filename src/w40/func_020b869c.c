#include <nitro/types.h>

typedef struct {
    u8 pad[8];
    u8 state;
    u8 pad2[0xa3];
    volatile s16 flags;
    u8 pad3;
    s8 type;
} UnkStruct_Sock;

s32 func_020b899c(UnkStruct_Sock *s);
s32 func_020b8748(UnkStruct_Sock *s);
s32 func_020b7dd0(UnkStruct_Sock *s);
u32 func_020d83fc(void);
void func_020d8410(u32 e);

#pragma thumb on

static inline BOOL IsTcp(UnkStruct_Sock *s) {
    s8 t = s->type;
    BOOL r = TRUE;
    if (t != 0 && t != 4) {
        r = FALSE;
    }
    return r;
}

s32 func_020b869c(UnkStruct_Sock *s) {
    s32 r = 0;
    u32 e;

    if (func_020b899c(s)) {
        r |= 0x80;
    } else {
        if (s->flags & 0x40) {
            r |= 0x20;
        }
        if (s->type == 1 || (s->flags & 4)) {
            e = func_020d83fc();
            if (func_020b8748(s) > 0) {
                r |= 1;
            }
            if (func_020b7dd0(s) > 0) {
                r |= 8;
            }
            func_020d8410(e);
        }
        if (IsTcp(s)) {
            if ((s->flags & 4) && s->state != 4 && !(r & 1)) {
                s->flags &= ~6;
            }
            if (!(s->flags & 2) && !(s->flags & 4)) {
                r |= 0x40;
            }
        }
    }
    return r;
}

#pragma thumb reset
