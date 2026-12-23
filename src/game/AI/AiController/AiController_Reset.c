#include <nitro/types.h>
typedef struct {
    u8 pad0[4];
    void *owner;
    u8 pad8[0x44 - 8];
    s32 f44;
    u32 f48;
    u8 pad4c[4];
    u32 f50;
    u8 pad54[0xc];
    u32 f60;
} UnkStruct_0201ad08;
void Racer_ApplyInputs(void *self, u32 *p1, u8 a2, u8 a3, u8 a4, u8 a5, u8 a6, u8 a7, u8 a8, u8 a9, u8 a10);

#pragma thumb on
void AiController_Reset(UnkStruct_0201ad08 *p) {
    u32 v;
    p->f48 = 0;
    p->f44 = -1;
    p->f60 = 0;
    p->f50 = 0;
    v = 0;
    Racer_ApplyInputs(p->owner, &v, 1, 0, 0, 0, 0, 0, 0, 0, 0);
}
#pragma thumb reset
