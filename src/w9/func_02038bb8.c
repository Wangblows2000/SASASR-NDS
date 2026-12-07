#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02038bb8 {
    u8 unk0[0x18];
    s32 frame;
} UnkStruct_02038bb8;

extern UnkStruct_02038bb8 *data_027e0098;
extern u8 data_027e0000[];
extern void *data_021151c4;
extern void *data_021145f8;
extern void *data_021145f4;
extern void *data_02118474;

extern void func_0203c34c(void *p);
extern void func_0200b3ec(void *p);
extern void func_0200aad0(void *p);
extern void func_02006d1c(void);
extern void func_02018134(void);
extern void func_0203ebdc(void);
extern void func_020d8478(u32 n);
extern void func_02067848(void);
extern void func_0204a04c(void *p);

void func_02038bb8(void) {
    data_027e0098->frame++;
    if (data_021151c4 != 0) func_0203c34c(data_021151c4);
    if (data_021145f8 != 0) func_0200b3ec(data_021145f8);
    if (data_021145f4 != 0) func_0200aad0(data_021145f4);
    func_02006d1c();
    func_02018134();
    func_0203ebdc();
    while ((s32)*(vu16 *)0x04000006 <= 0xc1) {
        func_020d8478(0x188);
    }
    func_02067848();
    if (data_02118474 != 0) func_0204a04c(data_02118474);
    *(u32 *)((u8 *)data_027e0000 + 0x3ff8) = *(u32 *)((u8 *)data_027e0000 + 0x3ff8) | 1;
}

#pragma thumb reset
