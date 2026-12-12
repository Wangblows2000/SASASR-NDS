#include <nitro/types.h>

typedef struct {
    u8 a;
    u8 b;
    u8 c;
} UnkMsg3_0204f634;

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    u32 e;
} UnkMsg8_0204f634;

typedef struct {
    s32 type;
    u32 val;
} UnkPkt_0204f634;

typedef struct {
    u8 pad0[0xc];
    UnkPkt_0204f634 *pkt;
    s32 len;
} UnkArg_0204f634;

extern void *data_027e018c;
s32 func_02042fb8(void *);
void *func_02043154(void *);
void func_02041810(void *);
void *func_02042ec8(void *);
void func_02043a40(void *, UnkMsg3_0204f634 *);
void func_02043a14(void *, UnkMsg8_0204f634 *);
void func_02043a68(void *, UnkMsg8_0204f634 *);
void func_02043a94(void *, u32 *);

#pragma thumb on
void func_0204f634(void *o, UnkArg_0204f634 *arg) {
    UnkMsg3_0204f634 m0;
    UnkMsg8_0204f634 m1;
    UnkMsg8_0204f634 m2;
    u32 m3;
    UnkPkt_0204f634 *pkt;

    if (func_02042fb8(data_027e018c) != 3) {
        return;
    }
    pkt = arg->pkt;
    switch (pkt->type) {
    case 0:
        m0.a = 4;
        m0.b = 2;
        m0.c = 0xb4;
        func_02041810(func_02043154(data_027e018c));
        func_02043a40(func_02042ec8(data_027e018c), &m0);
        break;
    case 1:
    case 2:
    case 3:
        m1.a = 4;
        m1.b = 2;
        m1.c = 0xb4;
        m1.d = 0;
        m1.e = 0;
        func_02041810(func_02043154(data_027e018c));
        func_02043a14(func_02042ec8(data_027e018c), &m1);
        break;
    case 4:
        m2.a = 4;
        m2.b = 2;
        m2.c = 0xb4;
        m2.d = 0;
        m2.e = 0;
        func_02041810(func_02043154(data_027e018c));
        func_02043a68(func_02042ec8(data_027e018c), &m2);
        break;
    case 5:
        if (arg->len > 1) {
            m3 = pkt->val;
            func_02041810(func_02043154(data_027e018c));
            func_02043a94(func_02042ec8(data_027e018c), &m3);
        }
        break;
    }
}
#pragma thumb reset
