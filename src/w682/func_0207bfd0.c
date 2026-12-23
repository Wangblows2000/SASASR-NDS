// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    void *(*alloc)(u32 size);
    u8 pad8[4];
    u32 xc;
    u32 x10;
    u8 pad14[0x30 - 0x14];
    void *x30;
    u8 pad34[4];
    s32 x38;
    u8 pad3c[0x64 - 0x3c];
    s32 x64;
    u8 pad68[0x74 - 0x68];
    s32 x74;
    s32 x78;
    u32 x7c;
} UnkStruct_0211ecf0;

typedef struct {
    u8 pad0[8];
    u32 x8;
    u32 xc;
    u32 x10;
} UnkStruct_0210d514;

extern UnkStruct_0211ecf0 data_0211ecf0;
extern UnkStruct_0210d514 data_0210d514;
extern u8 data_0211ed9c[];
typedef struct { u32 w[0xe8 / 4]; } UnkStruct_0211ee5c;
extern UnkStruct_0211ee5c data_0211ee5c;

s32 func_0207913c(u32 a);
s32 func_020d6af8(void);
void func_020d6b04(void *thread, void (*func)(void *), void *arg, void *stack, u32 stackSize, u32 prio);
void func_020d6da8(void *thread);
u32 func_0207bf18(void);
void func_0207c198(void);
void func_0207a57c(void *arg);

s32 func_0207bfd0(u32 prio, u32 a1, u32 a2, void *(*alloc)(u32 size), u32 a4, u32 stackSize) {
    s32 r;

    if (data_0211ecf0.x38 >= 1 && data_0211ecf0.x38 <= 5) {
        return -10;
    }
    /* Volatile accesses: the target keeps these two stores in source order. */
    *(volatile u32 *)&data_0210d514.x10 = a1;
    *(volatile s32 *)&data_0211ecf0.x38 = 7;
    data_0211ecf0.x7c = a2;
    data_0211ecf0.alloc = alloc;
    data_0211ecf0.xc = a4;
    data_0210d514.x8 = stackSize;
    r = func_0207913c(a1);
    data_0211ecf0.x74 = 1;
    if (r < 0) {
        data_0211ecf0.x78 = r;
        return r;
    }
    data_0211ecf0.x30 = data_0211ecf0.alloc(data_0210d514.x8);
    if (data_0211ecf0.x30 == NULL) {
        data_0211ecf0.x78 = -1;
        return -1;
    }
    if (func_020d6af8() != 1) {
        data_0211ecf0.x78 = -9;
        return -9;
    }
    func_020d6b04(data_0211ed9c, func_0207a57c, NULL,
                  (u8 *)data_0211ecf0.x30 + (data_0210d514.x8 & ~7), data_0210d514.x8, prio);
    data_0211ecf0.x38 = 1;
    data_0210d514.xc = func_0207bf18() + 60000;
    data_0211ecf0.x10 = 0;
    __clear(&data_0211ee5c, sizeof(data_0211ee5c));
    func_0207c198();
    func_020d6da8(data_0211ed9c);
    data_0211ecf0.x64 = 1;
    return 1;
}

#pragma thumb reset
