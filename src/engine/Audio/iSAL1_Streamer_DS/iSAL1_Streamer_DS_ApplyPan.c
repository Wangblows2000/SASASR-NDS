// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkVal_0205a998 { s32 v; };

struct UnkObj_0205a998 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void v9(UnkVal_0205a998 *a);
};

struct UnkStruct_0205a998_sub {
    u8 pad0[0x48];
    u32 f48;
    u8 pad4c[0x54 - 0x4c];
    u16 f54;
};

struct UnkStruct_0205a998 {
    u8 pad0[0x34];
    UnkStruct_0205a998_sub *f34;
    u8 pad38[0x60 - 0x38];
    s32 f60;
    u8 pad64[0x8c - 0x64];
    UnkObj_0205a998 *f8c[2];
};

extern "C" s32 iSAL1_Streamer_DS_ApplyPan(UnkStruct_0205a998 *p) {
    s32 i;
    if (p->f34 == NULL) {
        return 1;
    }
    if (p->f34->f48 == 0) {
        return 1;
    }
    if (p->f34->f54 == 0) {
        return 1;
    }
    for (i = 0; i < p->f34->f54; i++) {
        if (p->f8c[i] != NULL) {
            if (i == 0) {
                if (p->f34->f54 == 1) {
                    UnkVal_0205a998 a;
                    a.v = p->f60;
                    p->f8c[i]->v9(&a);
                } else {
                    UnkVal_0205a998 b;
                    b.v = -0x1000;
                    p->f8c[i]->v9(&b);
                }
            } else {
                UnkVal_0205a998 c;
                c.v = 0x1000;
                p->f8c[i]->v9(&c);
            }
        }
    }
    return 0;
}

#pragma thumb reset
