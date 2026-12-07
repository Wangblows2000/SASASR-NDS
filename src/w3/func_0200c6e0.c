// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u32 data_02103a14[];
extern u8 data_02118c0c[];

void func_02064e78(void *mgr, u32 id, u32 v, s32 n);
void func_02064c74(void *mgr, u32 id, u32 v);
void func_02064ac0(void *mgr, u32 id, u32 a, u32 b, s32 c, s32 d);

void func_0200c6e0(void *self, s32 n) {
    s32 idx = n - 1;
    func_02064e78(data_02118c0c, 0x8d273a4a, data_02103a14[idx], 1);
    func_02064c74(data_02118c0c, 0x8d273a4a, data_02103a14[idx]);
    func_02064ac0(data_02118c0c, 0x91081d04, 0x60b1fef3, 0x797fa9cc, 0, 1);
}

#pragma thumb reset
