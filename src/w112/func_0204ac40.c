#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u8 f4[8]; } UnkEnt_0204ac40;
typedef struct {
    u8 pad[0x85c];
    UnkEnt_0204ac40 arr1[16];
} UnkStruct_0204ac40;
extern u8 data_0210afd8[];
void func_0206c61c(void *, void *);
void func_0204ac40(UnkStruct_0204ac40 *o) {
    s32 i;
    for (i = 0; i < 16; i++) {
        UnkEnt_0204ac40 *e = &o->arr1[i];
        if (e->f0 != 0) {
            e->f0 = 0;
            func_0206c61c(e->f4, data_0210afd8);
        }
    }
}
#pragma thumb reset
