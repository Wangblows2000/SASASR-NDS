#include <nitro/types.h>

#pragma thumb on

typedef struct UnkEnt_020fe218 {
    u32 unk0;
    u32 unk4;
} UnkEnt_020fe218;

extern UnkEnt_020fe218 data_020fe218[];
extern vu16 *data_020fe358[];
void func_020c31cc(const UnkEnt_020fe218 *e);
void func_020c3200(const UnkEnt_020fe218 *e);

void func_020c34b8(s32 bg, u32 size, u32 area, u32 scrBase, u32 chrBase) {
    vu16 *reg;
    if (bg <= 3) {
        func_020c31cc(&data_020fe218[bg - 2]);
    } else {
        func_020c3200(&data_020fe218[bg - 6]);
    }
    reg = data_020fe358[bg];
    *reg = (u16)((size << 14) | (scrBase << 8) | (chrBase << 2) | (area << 13)) | (*reg & 0x43);
}

#pragma thumb reset
