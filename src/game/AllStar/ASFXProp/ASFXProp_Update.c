// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[8];
    s32 f10;
} UnkSub2_0203b6e8;

typedef struct {
    u8 pad0[0x10];
    UnkSub2_0203b6e8 *f10;
} UnkSub_0203b6e8;

struct UnkStruct_0203b6e8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14(int);
    u8 pad4[0x3c];
    UnkSub_0203b6e8 *f40;
    u8 pad44[0x18];
    void *f5c;
    u8 pad60[0x34];
    u32 f94;
};

extern "C" {
void ASFXProp_SetState(UnkStruct_0203b6e8 *, int);
void Model_UpdateAnims(UnkSub_0203b6e8 *);

void ASFXProp_Update(UnkStruct_0203b6e8 *p) {
    UnkSub2_0203b6e8 *s = p->f40->f10;
    if (s->f10 == 2 && s->f4 == 1) {
        switch (p->f94) {
        case 0:
        case 1:
            if (p->f5c != NULL) {
                break;
            }
            p->v14(0);
            break;
        case 3:
        case 4:
            ASFXProp_SetState(p, 2);
            break;
        case 2:
        default:
            p->v14(0);
            break;
        }
    }
    Model_UpdateAnims(p->f40);
}
}

#pragma thumb reset
