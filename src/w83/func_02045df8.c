#include <nitro/types.h>

typedef struct {
    u16 type;
    u8 data[0x7ce];
} UnkEvt_02045df8;

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[4];
    u32 fc;
    u8 pad10[0x31a8 - 0x10];
    u32 f31a8;
    u8 pad31ac[0x3f14 - 0x31ac];
    u8 f3f14;
    u8 f3f15;
    u8 f3f16;
    u8 pad3f17;
    u8 f3f18;
    u8 f3f19;
} UnkObj_02045df8;

void func_02042244(void *g);
void func_020d6ec8(u32 ms);
s32 func_020de6e8(UnkEvt_02045df8 *e);
s32 func_020df26c(void *cb);
s32 func_020deea4(void *cb, s32 a);
s32 func_020dedf8(void *cb);
s32 func_020deb2c(void *cb);
s32 func_020deadc(void *cb);
s32 func_020deba4(void *cb);
void func_02041254(s32 a);
void func_02040444(u32 q, s32 v);
void func_020d6df0(void);
void func_020d86f4(void);
void func_02043608(UnkObj_02045df8 *o, s32 a);
void func_020de0cc(void);
void func_02045fd0(void);
void func_02046048(void);
void func_020460c0(void);
void func_02046138(void);
void func_020461bc(void);
void func_02046240(void);

#pragma thumb on

static inline BOOL IsMode2_02045df8(void)
{
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void func_02045df8(UnkObj_02045df8 *o, s32 wait)
{
    UnkEvt_02045df8 evt;
    s32 r;
    s32 n;

    o->f3f18 = 0;
    func_02042244(o->f4);
    while (o->f3f19 != 0) {
        func_020d6ec8(0x10);
    }
    evt.type = 0;
    func_020de6e8(&evt);
    o->f3f14 = 1;
    while (evt.type != 0) {
        switch (evt.type) {
        case 10:
            r = func_020df26c(func_02045fd0);
            break;
        case 8:
            r = func_020deea4(func_02046048, 0);
            break;
        case 5:
            r = func_020dedf8(func_020460c0);
            break;
        case 2:
            r = func_020deb2c(func_02046138);
            break;
        case 1:
            r = func_020deadc(func_020461bc);
            break;
        case 0:
        case 3:
        case 4:
        case 6:
        case 7:
        case 9:
        default:
            r = func_020deba4(func_02046240);
            break;
        }
        if (r != 2) {
            if (o->f31a8 == 0) {
                switch (r) {
                case 0:
                case 2:
                case 5:
                case 7:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    break;
                default:
                    if (IsMode2_02045df8()) {
                        func_02041254(0);
                    }
                    func_02040444(o->fc, 0xf);
                    o->f31a8 = r;
                    break;
                }
            }
            n = 0;
            while (r == 8) {
                if (wait) {
                    func_020d6ec8(500);
                } else {
                    func_020d6df0();
                }
                r = func_020deba4(func_02046240);
                n++;
                if (n > 10 && !IsMode2_02045df8()) {
                    func_020d86f4();
                }
            }
            if (r != 2) {
                r = func_020deba4(func_02046240);
            }
        }
        if (r == 2) {
            func_02043608(o, wait);
        } else if (wait) {
            func_020d6ec8(0xa0);
        } else {
            func_020d6df0();
        }
        evt.type = 0;
        if (func_020de6e8(&evt) != 0) {
            break;
        }
    }
    if (evt.type == 0) {
        func_020de0cc();
        o->f3f16 = 0;
    }
    o->f3f15 = 1;
}

#pragma thumb reset
