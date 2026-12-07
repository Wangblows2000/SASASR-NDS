#include <nitro/types.h>

#pragma thumb on

extern u8 *data_027e006c;
extern u8 *data_027e0074[];
void func_0202b428(u8 *, s32, s32);
void func_0205e118(u32, s32, s32);

static inline void ResetA_02021354(void) {
    s32 i;
    for (i = 0; i < *(s32 *)(data_027e006c + 0x774); i++) {
        u8 *obj = data_027e0074[i];
        if (obj[0xacc] == 0) {
            func_0202b428(obj, 0, 1);
        }
    }
}

static inline void ResetB_02021354(void) {
    u8 *obj;
    s32 i;
    for (i = 0; i < *(s32 *)(data_027e006c + 0x774); i++) {
        obj = data_027e0074[i];
        if (obj[0xacc] == 0) {
            func_0202b428(obj, 0, 0);
            obj[0xace] = 1;
        }
    }
}

void func_02021354(void) {
    ResetA_02021354();
    ResetB_02021354();
    func_0205e118(0xc1489c3f, 0, 0);
}

#pragma thumb reset
