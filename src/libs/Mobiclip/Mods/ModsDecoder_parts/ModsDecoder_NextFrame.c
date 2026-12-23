// cc: 2.0/sp2p3
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "libs/Mobiclip/Mods/ModsDecoder.h"

struct UnkObj_0205fe58 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual u32 v4(u8 *buf, u32 size);
    virtual void v5();
};

struct UnkStruct_0205fe58_ModsDecoder_NextFrame {
    UnkObj_0205fe58 *f0;
    u8 pad4[0xc - 4];
    u32 fc;
    u8 pad10[0x1e - 0x10];
    u16 f1e;
    u8 pad20[0x34 - 0x20];
    ModsPictureContext *f34;
    u8 pad38[0x5c - 0x38];
    void **f5c;
    void **f60;
    u8 pad64[0x70 - 0x64];
    u8 *f70[2];
    u32 f78[2];
    u32 f80[2];
    u32 f88[2];
    s32 f90;
    u8 pad94[0x98 - 0x94];
    u32 f98;
    u8 pad9c[0xa8 - 0x9c];
    s32 fa8[6];
    u8 padc0[0xc4 - 0xc0];
    u32 fc4;
};

extern "C" {

BOOL ModsDecoder_NextFrame(UnkStruct_0205fe58_ModsDecoder_NextFrame *p) {
    s32 old;
    s32 i;
    u32 w;
    if (p->f98 == p->fc) {
        return FALSE;
    }
    p->f98++;
    old = p->f90;
    p->f90 = (old + 1) % 2;
    p->f0->v5();
    w = *(u32 *)(p->f70[p->f90] + (p->f80[p->f90] + p->f78[p->f90]));
    p->f78[old] = w >> 14;
    p->f88[old] = w & 0x3fff;
    p->f34->src = p->f70[p->f90] + p->f80[p->f90];
    if (p->f98 < p->fc) {
        p->f80[old] = p->f0->v4(p->f70[old], p->f78[old] + 4);
    }
    for (i = 0; i < 6; i++) {
        p->f34->lumaRefs[i] = (u8 *)p->f5c[p->fa8[i]];
        p->f34->chromaRefs[i] = (u8 *)p->f60[p->fa8[i]];
    }
    p->fc4 = p->f1e * p->f88[p->f90];
    return TRUE;
}

}
