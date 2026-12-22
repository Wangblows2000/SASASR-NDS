#include <nitro/types.h>

typedef struct {
    s32 f0;
    u8 cb[8];
} UnkSlot_0204a19c;

typedef struct {
    u8 id;
    u8 pad1[3];
    void *bufs[2];
} UnkChan_0204a19c;

typedef struct {
    s32 f0;
    u8 pad4[0x784 - 4];
    u8 f784;
    u8 pad785[3];
    u32 f788;
    u8 pad78c;
    u8 f78d;
    u8 pad78e[7];
    u8 f795;
    u8 pad796[2];
    s32 f798;
    UnkSlot_0204a19c a[16];
    UnkSlot_0204a19c b[16];
    s32 f91c;
    UnkChan_0204a19c ch[4];
} UnkStruct_0204a19c;

extern void *data_027e018c;
extern u8 data_0210afd8[];

void func_020ea508(void *arr, s32 n, s32 size, void (*ctor)(void *), void (*dtor)(void *));
void func_0204a2e4(void *);
void func_0204a2ec(void *);
void *func_02038338(u32 size);
void func_020d5174(void *dst, u8 val, u32 n);
void *func_02043154(void *);
void func_02042724(void *, u32 ch, void *arg, void (*cb)(void));
void func_02042760(void *, s32 arg, void (*cb)(void));
void func_0204a154(void);
void func_0204a104(void);
void func_0206c61c(void *dst, void *src);

#pragma thumb on

UnkStruct_0204a19c *func_0204a19c(UnkStruct_0204a19c *o) {
    u32 i;
    s32 j;
    s32 k;

    func_020ea508(o->a, 16, sizeof(UnkSlot_0204a19c), func_0204a2e4, func_0204a2ec);
    func_020ea508(o->b, 16, sizeof(UnkSlot_0204a19c), func_0204a2e4, func_0204a2ec);
    o->f91c = 1;
    for (i = 0; i < 4; i++) {
        o->ch[i].id = i;
        o->ch[i].bufs[0] = NULL;
        for (k = 1; k < 2; k++) {
            o->ch[i].bufs[k] = func_02038338(0x18);
            func_020d5174(o->ch[i].bufs[k], 0, 4);
        }
        func_02042724(func_02043154(data_027e018c), i, &o->ch[i], func_0204a154);
    }
    o->f0 = 0;
    o->f784 = 1;
    o->f78d = 0;
    o->f798 = 0;
    for (j = 0; j < 16; j++) {
        /* the u32 cast keeps the two slot addresses from being shared */
        o->a[(u32)j].f0 = 0;
        func_0206c61c(o->a[j].cb, data_0210afd8);
        o->b[j].f0 = 0;
        func_0206c61c(o->b[j].cb, data_0210afd8);
    }
    func_02042760(func_02043154(data_027e018c), 0, func_0204a104);
    o->f788 = *(u32 *)0x02fffc3c;
    o->f795 = 1;
    return o;
}

#pragma thumb reset
