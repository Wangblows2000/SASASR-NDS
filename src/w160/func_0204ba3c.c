#include <nitro/types.h>
#pragma thumb on
typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; } UnkEnt_0204ba3c;
typedef struct { u8 pad[0x50]; s32 f50; s32 f54; } UnkG_0204ba3c;
extern UnkG_0204ba3c data_02118480;
extern UnkEnt_0204ba3c data_021184c8[1];
extern u8 data_02118c80[];
BOOL func_020655c8(void *, s32);
void func_02065740(void *, s32 *);
static inline void Clr(void *g, UnkEnt_0204ba3c *e) {
    func_02065740(g, &e->fc);
    e->fc = 0; e->f0 = 0; e->f4 = 0; e->f8 = 0;
}
void func_0204ba3c(s32 x) {
    s32 i;
    if ((x == 3 || x == data_02118480.f50) && data_02118480.f54 != 0) {
        if (func_020655c8(data_02118c80, data_02118480.f54)) {
            for (i = 0; i < 1; i++) {
                UnkEnt_0204ba3c *e = &data_021184c8[i];
                func_02065740(data_02118c80, &e->fc);
                e->fc = 0;
                e->f0 = 0;
                e->f4 = 0;
                e->f8 = 0;
            }
        }
    }
}
#pragma thumb reset
