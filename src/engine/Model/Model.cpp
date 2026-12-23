// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Model/Model.h"
#include "engine/Model/AnimPlayer.h"
#include "engine/Model/ModelData.h"
#include "engine/Model/TexAnim.h"
#include "game/types.h"

extern "C" void *_Znam(u32 size);
extern "C" void *_Znwm(u32 size);

#pragma thumb on
void *Model_Create(void *res, ...)
{
    void *p = _Znwm(0x88);
    if (p != NULL)
        p = Model_ctor((UnkStruct_020394b4 *)p, (ModelData **)&res, 1);
    return p;
}

void *Model_CreateWithLods(s32 p0, s32 p1) {
    s32 t0 = (s32)_Znwm(0x88);
    if (t0 != 0) {
        t0 = (s32)Model_ctor((UnkStruct_020394b4 *)t0, (ModelData **)p0, p1);
    }
    return (void *)t0;
}

extern "C" {
}

static inline void CopyV(s32 *d, s32 *s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

extern "C" UnkStruct_020394b4 *Model_ctor(UnkStruct_020394b4 *self, ModelData **res, s32 n) {
    VecFx32 v;
    s32 i;

    self->unk4 = 1;
    self->unk8 = -1;
    self->unkC = -1;
    self->unkE = 0;
    self->unkF = 1;
    self->unk10 = 0;
    /* derived vtable replaces the base one here */
    self->vtbl = Model_vtable;
    self->unk18 = 0;
    self->count = n;
    self->unk20 = 0;
    self->unk24 = 0;
    self->unk28 = 0;
    self->unk2C = 0;
    self->unk2D = 1;
    self->unk2E = 0;
    self->unk2F = 1;
    self->unk40 = 1;
    self->unk41 = 0;
    self->unk44 = 0x1000;
    self->unk4C = 0;
    self->unk4E = 0;
    v.x = 0xfff;
    v.y = 0;
    v.z = 0;
    CopyV((s32 *)&self->unk50, (s32 *)&v);
    self->unk5C = 0;
    self->unk60 = 0;
    self->unk64 = 0;
    self->unk68 = 0;
    self->unk74 = 0;
    self->unk78 = 0;
    self->unk7C = 0;
    self->unk80 = 0;
    self->unk84 = -1;
    self->ents = (ModelLod *)_Znam(n * 8);
    for (i = 0; i < self->count; i++) {
        self->ents[i].data = res[i];
        self->ents[i].data->unk_8++;
        self->ents[i].minDistance = 0;
    }
    self->unk34 = self->ents[0].data->centre;
    self->unk30 = self->ents[0].data->radius;
    self->unkE = 1;
    return self;
}

void Model_CreateAnimPlayer(u8 *p0) {
    s32 t0 = (s32)_Znwm(0xb4);
    s32 v1 = t0;
    if (t0 != 0) {
        s32 t2 = (s32)AnimPlayer_ctor((AnimPlayer *)v1, (u32)p0);
        v1 = t2;
    }
    *(u32 *)((u8 *)p0 + 0x10) = v1;
}

void Model_UpdateAnims(Model *self) {
    TexAnimState *a;
    if (self->animPlayer != 0) AnimPlayer_Update(self->animPlayer);
    a = self->texAnim;
    if (a != 0) {
        s32 f = a->frame + 0x800;
        if (f >= a->anim->data->unk_04 << 12) f = 0;
        a->frame = f;
    }
}

#pragma thumb reset

