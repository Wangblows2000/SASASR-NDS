#include <nitro/types.h>

#pragma thumb on

typedef struct UnkEnt_020fe290 {
    u32 unk0;
    u32 unk4;
} UnkEnt_020fe290;

extern UnkEnt_020fe290 data_020fe290[];
extern vu16 *data_020fe358[];
void func_020c31cc(const UnkEnt_020fe290 *e);
void func_020c3200(const UnkEnt_020fe290 *e);
u32 func_020d00ac(void);

void func_020c33e8(s32 bg, u32 size, u32 color, u32 scrBase, u32 chrBase) {
    vu16 *reg;
    u32 sub = bg & 3;
    BOOL ext = FALSE;
    if (bg <= 3) {
        u32 mode = func_020d00ac();
        if (mode != 0x20 && mode != 0x10 && mode != 0x60) {
            ext = TRUE;
        }
        func_020c31cc(&data_020fe290[sub]);
    } else {
        func_020c3200(&data_020fe290[sub]);
    }
    reg = data_020fe358[bg];
    *reg = (u16)((size << 14) | (scrBase << 8) | (chrBase << 2) | (ext << 13) | (color << 7)) | (*reg & 0x43);
}

#pragma thumb reset
