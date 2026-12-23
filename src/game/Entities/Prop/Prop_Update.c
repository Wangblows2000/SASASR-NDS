// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0201f654 {
    u8 pad0[0x10];
    struct { u32 f0; u32 f4; } *f10;
};

struct UnkStruct_0201f654 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(s32);
    u8 pad4[0x3c];
    UnkObj_0201f654 *f40;
    u8 pad44[0x10];
    u8 f54;
    u8 pad55[3];
    s32 f58;
    s32 f5c;
    u8 pad60[4];
    s32 f64;
};

extern "C" {

extern u8 gRenderList[];

s32 Entity_GetTrackSection(void *);
void AnimPlayer_SetFrame(void *, s32);
void Model_UpdateAnims(void *);

void Prop_Update(UnkStruct_0201f654 *p) {
    if (Entity_GetTrackSection(p) != -1 && (*(u8 **)gRenderList + Entity_GetTrackSection(p))[0x2018] == 0) {
        if (p->f5c != 0) {
            AnimPlayer_SetFrame(p->f40->f10, p->f58);
        }
        p->f64 = p->f58;
    }
    if (p->f54 != 0 && p->f40->f10->f4 == 1) {
        p->v14(0);
    }
    Model_UpdateAnims(p->f40);
}

}

#pragma thumb reset
