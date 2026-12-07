#include <nitro/types.h>

#pragma thumb on

#define REG_DB_DISPCNT (*(vu32 *)0x04001000)

typedef struct UnkStruct_02006ad4_Glob {
    u32 mode;
    fx32 m[4];
} UnkStruct_02006ad4_Glob;

typedef struct UnkStruct_02006ad4_State {
    u8 flag;
    u8 pad;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} UnkStruct_02006ad4_State;

typedef struct UnkStruct_02006ad4 {
    u8 unk0[0x24];
    u32 unk24;
} UnkStruct_02006ad4;

extern UnkStruct_02006ad4_Glob data_02103188;
extern fx32 data_0210318c[];
extern UnkStruct_02006ad4_State data_021145e8;

void func_0203d634(u32 a);
void func_0203f258(u32 a);
void func_020ce454(void *reg, fx32 *mtx, s32 a, s32 b, s32 c, s32 d);

static inline u32 GetPlane_02006ad4(void) {
    return (REG_DB_DISPCNT & 0x1f00) >> 8;
}

static inline void SetPlane_02006ad4(u32 plane) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (plane << 8);
}

UnkStruct_02006ad4 *func_02006ad4(UnkStruct_02006ad4 *self) {
    switch (data_02103188.mode) {
    case 0:
    case 1:
        break;
    case 2:
        SetPlane_02006ad4(GetPlane_02006ad4() & ~4);
        break;
    case 3:
        SetPlane_02006ad4(GetPlane_02006ad4() & ~8);
        break;
    }
    func_0203d634(self->unk24);
    func_0203f258(self->unk24);
    data_02103188.m[0] = 0x1000;
    data_02103188.m[1] = 0;
    data_02103188.m[2] = 0;
    data_02103188.m[3] = 0x1000;
    data_021145e8.unk2 = 0;
    data_021145e8.unk4 = 0;
    data_021145e8.unk6 = 0;
    data_021145e8.unk8 = 0;
    func_020ce454((void *)0x04001020, data_0210318c, 0, 0, 0, 0);
    data_021145e8.flag = 0;
    return self;
}

#pragma thumb reset
