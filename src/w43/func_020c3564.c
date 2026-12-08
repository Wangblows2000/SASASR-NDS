#include <nitro/types.h>

#pragma thumb on

typedef struct UnkEnt_020c31a0 {
    u16 w;
    u16 h;
    u16 size;
} UnkEnt_020c31a0;

extern const UnkEnt_020c31a0 data_020fe248[];
extern u32 data_021260fc;
const UnkEnt_020c31a0 *func_020c31a0(const UnkEnt_020c31a0 *tab, s32 w, s32 h);
void func_020c34b8(s32 bg, u32 size, u32 area, u32 scrBase, u32 chrBase);

void func_020c3564(s32 bg, s32 w, s32 h, u32 scrBase, u32 chrBase) {
    func_020c34b8(bg, func_020c31a0(data_020fe248, w, h)->size, data_021260fc, scrBase, chrBase);
}

#pragma thumb reset
