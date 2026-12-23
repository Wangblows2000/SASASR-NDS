// cc: 2.0/sp2p3
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkSrc_02060234 {
    u8 *f0;
};

struct UnkEnt_02060234 {
    u8 *src;
    u32 arg;
    u8 pad8[0x14f8 - 8];
};

struct UnkStruct_02060234 {
    u8 pad0[0x1c];
    u16 f1c;
    u16 f1e;
    u8 pad20[0x34 - 0x20];
    UnkSrc_02060234 *f34;
    u8 pad38[0x58 - 0x38];
    UnkEnt_02060234 *f58;
    u8 pad5c[0xc4 - 0x5c];
    u32 fc4;
    u32 fc8;
    u32 fcc;
};

extern "C" {

u32 arm_020eda8c(UnkEnt_02060234 *e);
void arm_020ee44c(UnkEnt_02060234 *e);

BOOL ModsDecoder_DecodeAudioBlock(UnkStruct_02060234 *p, u32 a) {
    if (p->fc8 == p->fc4) {
        return FALSE;
    }
    if (p->f1c == 0) {
        return FALSE;
    }
    if (p->f1c == 1) {
        p->f58[p->fcc].src = p->f34->f0;
        p->f58[p->fcc].arg = a;
        p->f34->f0 += arm_020eda8c(&p->f58[p->fcc]);
    } else {
        p->f58[p->fcc].src = p->f34->f0;
        p->f58[p->fcc].arg = a;
        arm_020ee44c(&p->f58[p->fcc]);
        p->f34->f0 += 0x28;
    }
    if (++p->fcc == p->f1e) {
        p->fcc = 0;
    }
    p->fc8++;
    return TRUE;
}

}
