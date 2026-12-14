#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 state;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
} UnkStruct_02040eb4;

extern u8 data_020ec838;
void func_02041008(void);
s32 func_020d4190(u16 a);
BOOL func_020408e8(UnkStruct_02040eb4 *p, void *data);
void func_020d86f4(void);
void func_020d2fe0(void (*cb)(void), s32 b);
s32 func_020d1300(u16 aid);
s32 func_020d1334(u16 aid, s32 a);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020d4270(u16 aid);
void func_020d4244(void);

static inline BOOL AllReady(UnkStruct_02040eb4 *p) {
    u16 aid;
    if (p->f2 == 0) {
        return FALSE;
    }
    for (aid = 1; aid < 16; aid++) {
        if (p->f2 & (1 << aid)) {
            if (func_020d1300(aid) == 0) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

static inline void Stop(UnkStruct_02040eb4 *p) {
    if (p->state == 6 || p->state == 0) {
        return;
    }
    if (p->state == 5) {
        p->state = 0;
    } else {
        p->state = 6;
        func_020d4244();
    }
}

BOOL func_02040eb4(UnkStruct_02040eb4 *p, u32 arg) {
    switch (p->state) {
    case 1:
        p->state = 2;
        if (func_020d4190(arg)) {
            p->state = 7;
        } else if (!func_020408e8(p, &data_020ec838)) {
            func_020d86f4();
        }
        func_020d2fe0(func_02041008, 0);
        break;
    case 3:
        if (AllReady(p)) {
            u16 pending = 0;
            u16 aid;
            for (aid = 1; aid < 16; aid++) {
                s32 bit = 1 << aid;
                if (p->fa & bit) {
                    if (func_020d1334(aid, 3) == 0) {
                        u16 mask = ~bit;
                        u32 e = func_020d83fc();
                        p->f2 &= mask;
                        p->f4 &= mask;
                        p->f6 &= mask;
                        p->f8 &= mask;
                        p->fa &= mask;
                        p->fc &= mask;
                        func_020d8410(e);
                        func_020d4270(aid);
                    } else {
                        pending |= (u16)bit;
                    }
                }
            }
            if (pending == 0) {
                p->state = 7;
            } else {
                p->state = 4;
            }
        }
        break;
    case 5:
        return FALSE;
    case 7:
        Stop(p);
        break;
    }
    return TRUE;
}

#pragma thumb reset
