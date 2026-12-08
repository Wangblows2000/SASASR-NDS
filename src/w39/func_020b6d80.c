#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x20];
    void *f20;
} UnkCfg_020b6d80;

typedef struct {
    u8 pad0[0xc];
    u32 fc;
} UnkState_020b6d80;

extern UnkCfg_020b6d80 *data_021136cc;
extern u8 data_02113708[];
extern UnkState_020b6d80 data_02121bd0;

int func_020b6f10(void *p);
u32 func_020b7110(void *p);

int func_020b6d80(void) {
    int r = func_020b6f10(data_021136cc->f20);
    if (r >= 0) {
        data_02121bd0.fc = func_020b7110(data_02113708);
    }
    return r;
}

#pragma thumb reset
