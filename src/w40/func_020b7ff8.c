#include <nitro/types.h>

typedef struct {
    u8 pad[0x38];
    u16 mss;
    u16 win;
} UnkStruct_Tcb;

typedef struct {
    u8 pad[4];
    struct { u8 pad[0xa4]; UnkStruct_Tcb *tcb; } *sock;
} UnkStruct_02129724;

typedef struct {
    u8 pad[0x24];
    s32 mtu;
} UnkStruct_02121be0;

extern UnkStruct_02129724 data_02129724;
extern UnkStruct_02121be0 data_02121be0;
u32 func_020d83fc(void);
void func_020d8410(u32 e);

#pragma thumb on

static inline s32 GetUnit(UnkStruct_Tcb *tcb) {
    if (tcb != NULL) {
        if (tcb->win != 0 && tcb->mss != 0) {
            s32 n = tcb->win;
            s32 m = tcb->mss;
            s32 lim = data_02121be0.mtu;
            if (n > m) {
                n = m;
            }
            if (n > lim) {
                n = lim;
            }
            return n * 2;
        } else {
            return data_02121be0.mtu * 2;
        }
    }
    return data_02121be0.mtu * 2;
}

s32 func_020b7ff8(s32 size) {
    UnkStruct_Tcb *tcb = data_02129724.sock->tcb;
    u32 e = func_020d83fc();
    s32 unit = GetUnit(tcb);

    func_020d8410(e);
    if (unit > 0) {
        s32 q = size / unit;
        if (q > 0) {
            return unit * q;
        }
    }
    return size;
}

#pragma thumb reset
