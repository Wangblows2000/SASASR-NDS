#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    s32 state;
    s32 next;
    s32 fc;
    s32 f10;
    u8 b14;
    u8 b15;
    u8 b16;
    u8 b17;
    s32 f18;
} Ctx_020405dc;

extern void *data_027e018c;
extern s32 data_02108048;
extern s32 data_02108044;

s32 func_0204316c(void *p);
s32 func_02048c4c(void);
void *func_02042fb4(void *p);
void func_02042ecc(void *p);
BOOL func_020456b8(void *p, u32 *a, void *b, u32 *c, u8 *d, u8 *e);
void func_0204561c(void *p, s32 v);
void func_02040508(u32 x);
void *func_02040510(u32 a, u32 b, u32 c);
void func_02048a1c(u32 d, void (*cb)(u32), void *(*alloc)(u32, u32, u32), void *arg);
void func_02048978(u32 d, void (*cb)(u32), void *(*alloc)(u32, u32, u32), void *arg, u32 e, u32 f, u32 g);
void func_020471a0(void);
void func_02048cdc(u32 x);
s32 func_02048cac(void);
void func_02048c58(void);
void func_02048c74(void);
void func_02048cc4(s32 x);

void func_020405dc(Ctx_020405dc *p)
{
    switch (p->state) {
    case 0:
        break;
    case 1:
        if (p->b16 != 0) {
            p->state = 4;
            p->next = 0;
        } else {
            p->state = 4;
            p->next = 5;
        }
        break;
    case 2: {
        s32 v = p->fc;
        if (v == func_0204316c(data_027e018c)) {
            p->state = p->next;
            p->next = 0;
            break;
        }
        if (data_02108048 == v) {
            func_0204316c(data_027e018c);
        }
        data_02108048 = p->fc;
        data_02108044 = func_0204316c(data_027e018c);
        break;
    }
    case 3:
        if (p->f10 == func_02048c4c()) {
            p->state = p->next;
            p->next = 0;
        }
        break;
    case 4:
        if (p->b16 == 0 && func_0204316c(data_027e018c) == 2) {
            u8 b[0x70];
            u32 c;
            u32 a;
            u8 d[2];
            if (func_020456b8(func_02042fb4(data_027e018c), &a, b, &c, &d[0], &d[1])) {
                func_0204561c(func_02042fb4(data_027e018c), c);
                func_02048a1c(5, func_02040508, func_02040510, p);
                p->state = 3;
                p->next = 5;
                p->f10 = 2;
            }
        }
        if (p->b16 != 0 && p->b14 != 0) {
            func_02042ecc(data_027e018c);
            func_020471a0();
            p->f18 = 0x100;
            func_02048978(5, func_02040508, func_02040510, p, 0x100, 0, 1);
            func_02048cdc(0);
            p->state = 5;
            p->next = 0;
        }
        break;
    case 5:
        if (p->b16 != 0) {
            s32 v;
            func_02048cac();
            func_02048c58();
            func_02048c74();
            v = p->f18;
            if (v != func_02048cac()) {
                func_02048cc4(v);
            }
        }
        break;
    case 6:
        if (func_0204316c(data_027e018c) == 4) {
            p->state = p->next;
            p->next = 0;
        }
        break;
    }
}

#pragma thumb reset
