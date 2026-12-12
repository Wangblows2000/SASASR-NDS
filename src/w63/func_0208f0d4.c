#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u32 f4;
} UnkStruct_02120414;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} UnkCfg_0208f0d4;

extern UnkStruct_02120414 data_02120414;

BOOL func_02075744(void);
s32 func_0208f4dc(s32 mode, u32 size, u32 a, void *p, UnkCfg_0208f0d4 *cfg);
void func_0208f3e8(s32 v);

s32 func_0208f0d4(s32 mode, u32 size, void *p, UnkCfg_0208f0d4 *cfg) {
    s32 r;

    if (func_02075744()) {
        return 1;
    }
    if (data_02120414.state != 1 && data_02120414.state != 4) {
        return 10;
    }
    if (size > 1000 || cfg == 0) {
        return 2;
    }
    switch (mode) {
    case 0:
        if (cfg->f0 != 8) {
            return 2;
        }
        if (cfg->f4 != 0 && cfg->f4 != 1) {
            return 2;
        }
        break;
    case 1:
        if (cfg->f0 != 12) {
            return 2;
        }
        if (cfg->f4 != 0 && cfg->f4 != 1) {
            return 2;
        }
        if (cfg->f8 > 30 || cfg->f8 == 0) {
            return 2;
        }
        break;
    case 2:
    case 4:
    case 5:
        if (cfg->f0 != 12) {
            return 2;
        }
        if (cfg->f4 != 0 && cfg->f4 != 1) {
            return 2;
        }
        if (cfg->f8 > 30 || cfg->f8 <= 1) {
            return 2;
        }
        break;
    case 3:
        if (cfg->f0 != 0x10c) {
            return 2;
        }
        if (cfg->f4 != 0 && cfg->f4 != 1) {
            return 2;
        }
        if (cfg->f8 > 65 || cfg->f8 <= 1) {
            return 2;
        }
        break;
    }
    r = func_0208f4dc(mode, size, data_02120414.f4, p, cfg);
    switch (r) {
    case 3:
        return 11;
    case 2:
        return 12;
    }
    data_02120414.state = 3;
    func_0208f3e8(-1);
    return 0;
}

#pragma thumb reset
