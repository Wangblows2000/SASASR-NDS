#include <nitro/types.h>

#pragma thumb on

typedef struct {
    vu8 b0;
    vu8 mask;
    vu8 busy;
    vu8 slot;
    vu32 f4;
    vu32 time;
    vu32 flags;
    vu32 state;
} State_0203ff20;

typedef struct {
    u32 f0;
    vu32 f4;
    s32 type;
    u8 fc[4];
    u8 f10[4];
} Msg_0203ff20;

extern State_0203ff20 data_02117614;
extern void *data_02114d7c;
extern void *data_027e018c;

void func_0201f7bc(void *p, u8 n);
void func_0201f920(void *p);
void func_02043154(void *p);
s32 func_02041fa4(void);
void func_020d5208(const void *src, void *dst, u32 n);
void func_02040088(u32 a, u32 b);
s32 func_02042fb8(void *p);
void func_02042fb4(void *p);
void func_02042ecc(void *p);
void func_02046c24(void);
void func_020484c4(void);

void func_0203ff20(void *unused, Msg_0203ff20 *m)
{

    switch (m->type) {
    case 11: {
        u8 n = m->fc[0];
        func_0201f7bc(data_02114d7c, n);
        if (data_02117614.busy == 0) {
            func_02043154(data_027e018c);
            if (func_02041fa4() == 0) {
                data_02117614.state = 2;
                data_02117614.time = *(vu32 *)0x02fffc3c;
                data_02117614.flags |= 6;
            } else {
                data_02117614.state = 1;
                data_02117614.time = *(vu32 *)0x02fffc3c;
                data_02117614.flags |= 2;
            }
            data_02117614.slot = n;
            data_02117614.mask |= (u8)(1 << n);
        }
        break;
    }
    case 10:
        func_0201f920(data_02114d7c);
        if (data_02117614.busy != 0) {
            return;
        }
        data_02117614.state = 3;
        data_02117614.time = *(vu32 *)0x02fffc3c;
        data_02117614.flags |= 7;
        return;
    case 13: {
        u32 a;
        u32 b;
        func_0201f920(data_02114d7c);
        func_020d5208(m->fc, &a, 4);
        func_020d5208(m->f10, &b, 4);
        func_02040088(a, b);
        data_02117614.state = 4;
        data_02117614.time = *(vu32 *)0x02fffc3c;
        data_02117614.flags |= 8;
        return;
    }
    case 15:
        func_0201f920(data_02114d7c);
        switch (func_02042fb8(data_027e018c)) {
        case 0:
            break;
        case 2:
            func_02042fb4(data_027e018c);
            func_02046c24();
            data_02117614.state = 5;
            data_02117614.time = *(vu32 *)0x02fffc3c;
            data_02117614.flags |= 0x10;
            return;
        case 1:
            func_02042ecc(data_027e018c);
            func_020484c4();
            data_02117614.state = 5;
            data_02117614.time = *(vu32 *)0x02fffc3c;
            data_02117614.flags |= 0x10;
            break;
        case 3:
            break;
        }
        break;
    }
}

#pragma thumb reset
