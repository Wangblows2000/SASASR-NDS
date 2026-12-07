#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0203b0dc {
    void *unk0;
    u8 unk4[0x18];
    u8 unk1c;
} UnkStruct_0203b0dc;

extern void func_02037fe0(s32 id);
extern void func_02037ff8(void);
extern void *func_02038328(u32 size);
extern void *func_0204aee0(void *p);
extern void *func_0204a024(void *p);
extern void func_02065f14(s32 a);
extern void func_02060d0c(void);
extern void func_02039084(void *p);
extern void func_02065868(void *p);
extern void func_0203b304(UnkStruct_0203b0dc *self);
extern void func_0204ab0c(void *p);
extern s32 data_0211bb34;
extern void *data_027e0098;
extern void *data_02118474;
extern u8 data_02118c80[];
extern void *data_02118478;

void func_0203b0dc(UnkStruct_0203b0dc *self) {
    void *p;
    func_02037fe0(2);
    p = func_02038328(8);
    if (p != 0) p = func_0204aee0(p);
    self->unk0 = p;
    func_02037ff8();
    func_02065f14(0);
    data_0211bb34 = -0x5a000;
    func_02060d0c();
    func_02039084(data_027e0098);
    func_02037fe0(2);
    p = func_02038328(0x1c);
    if (p != 0) p = func_0204a024(p);
    data_02118474 = p;
    func_02037ff8();
    func_02037fe0(0);
    func_02065868(data_02118c80);
    func_02037ff8();
    func_0203b304(self);
    if (data_02118478 != 0) func_0204ab0c(data_02118478);
    self->unk1c = 1;
}

#pragma thumb reset
