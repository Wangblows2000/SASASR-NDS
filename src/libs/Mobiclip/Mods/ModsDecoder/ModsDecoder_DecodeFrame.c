// cc: 2.0/sp2p3
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkOut_0205ff90 {
    u8 *f0;
    u8 pad4[0x3b4 - 4];
    u32 f3b4;
};

struct UnkStruct_0205ff90 {
    u8 pad0[8];
    s8 f8;
    s8 f9;
    u8 padA[0x34 - 0xa];
    UnkOut_0205ff90 *f34;
    u32 (*f38)(UnkOut_0205ff90 *o);
    u8 pad3c[0x64 - 0x3c];
    u32 *f64;
    u8 pad68[0x9c - 0x68];
    u32 f9c;
    u32 fa0;
    s32 fa4;
    s32 fa8[6];
    u8 padc0[0xc8 - 0xc0];
    u32 fc8;
    u32 fcc;
};

extern "C" {

BOOL ModsDecoder_DecodeFrame(UnkStruct_0205ff90 *p) {
    s32 skip;
    s32 i;
    if (p->f9c > p->fa0) {
        return FALSE;
    }
    skip = (*(u16 *)p->f34->f0 & 0x8000) ? 4 : 0;
    p->f34->f0 += p->f38(p->f34);
    if (p->f8 == 'N' && p->f9 == '3') {
        p->f34->f0 += skip;
    }
    p->f64[p->fa8[0]] = p->f34->f3b4;
    p->fc8 = 0;
    p->fcc = 0;
    for (i = 0; i < 6; i++) {
        if (++p->fa8[i] == p->fa4) {
            p->fa8[i] = 0;
        }
    }
    p->fa0++;
    return TRUE;
}

}
