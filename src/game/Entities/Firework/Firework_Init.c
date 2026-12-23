/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Entity_Init();
s32 _Znwm();
s32 FireworkQuad_ctor();
extern u8 gRenderList[];
s32 RenderList_Add();

s32 Firework_Init(u8 *p0) {
    Entity_Init();
    s32 t0 = _Znwm(0x28);
    s32 v1 = t0;
    if (t0 != 0) {
        s32 t2 = FireworkQuad_ctor(t0, v1);
        v1 = t2;
    }
    *(u32 *)((u8 *)p0 + 0x68) = v1;
    RenderList_Add(*(u32 *)gRenderList, v1, 1);
    return 1;
}

#pragma thumb reset
