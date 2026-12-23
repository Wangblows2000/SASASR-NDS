// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkGlobal_02118c0c {
    u8 pad0[0x3c];
    u32 f3c;
};

struct UnkStruct_020632c8 {
    void *vtbl;
    u8 pad4[0x18 - 4];
    void *f18;
    u8 pad1c[0x24 - 0x1c];
    void *f24;
    u8 pad28[0x6c - 0x28];
    u32 f6c[4];
    u32 f7c[4];
    u32 f8c[4];
    u32 f9c[4];
    u32 fac[4];
    u8 fbc[4];
    u16 fc0;
    u8 padc2[2];
    u8 fc4;
    u8 padc5[3];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    void *fd0;
    void *fd4;
    void *fd8;
    u8 paddc[0xe0 - 0xdc];
    void *fe0;
    u8 pade4[0xe8 - 0xe4];
    void *fe8;
    void *fec;
    u32 ff0[1];
};

extern "C" {
extern UnkGlobal_02118c0c gUiSceneManager;
void *UiSceneManager_FindDrawLayer(UnkGlobal_02118c0c *g, u32 n);
}

#pragma thumb on
extern "C" void UiObject_InitState(UnkStruct_020632c8 *o, void *res) {
    s32 i;
    o->fd0 = res;
    o->b0 = 1;
    o->b5 = 0;
    o->b1 = 0;
    o->b2 = 0;
    o->fcf = 0;
    o->fd8 = 0;
    o->fc8 = 0;
    o->fe8 = 0;
    o->ff0[0] = gUiSceneManager.f3c;
    o->fec = UiSceneManager_FindDrawLayer(&gUiSceneManager, o->ff0[0]);
    o->fe0 = 0;
    for (i = 0; i < 4; i++) {
        o->f6c[i] = 0;
        o->f7c[i] = 0;
        o->f8c[i] = 0;
        o->fbc[i] = 0;
        o->f9c[i] = 0;
        o->fac[i] = 0;
    }
    o->fc0 = 0;
    o->fc4 = 0;
    o->f18 = o;
    o->f24 = o;
}
#pragma thumb reset
