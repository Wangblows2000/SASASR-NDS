// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkNode_0205971c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual u16 v0c();       /* 0x30 */
    u8 pad4[0x38];
    s32 f3c;
    u8 pad40[0x30];
    u8 f70;
};

struct UnkObj_0205971c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10();
    virtual void v11();      /* 0x44 */
    virtual void v12();      /* 0x48 */
    virtual void v13();      /* 0x4c */
    virtual void v14();      /* 0x50 */
    u8 pad4[0x2c];
    UnkNode_0205971c *f30;
    u8 pad34[0x30];
    s32 f64;
    void *f68;
    u16 f6c;
    u8 pad6e[3];
    u8 f71;
    u8 f72;
    u8 pad73;
    u8 f74;
    u8 f75;
};

static inline void Chk_0205971c(UnkNode_0205971c *n, u8 *full) {
    if (n->f70 == 1) {
        *full = TRUE;
    }
}

static inline UnkNode_0205971c *Head_0205971c(UnkObj_0205971c *o) {
    return o->f30;
}

extern "C" {
s32 FX_Mul(s32 a, s32 b);
UnkNode_0205971c *iSAL1_Group_GetParent(UnkNode_0205971c *n);
u16 iSAL1_AudioManager_GetMasterAttenuation(void *p);
void iSAL1_AudioManager_GetMasterFrequency(s32 *out, void *p);

s32 iSAL1_PlaybackItem_UpdateFromGroups(UnkObj_0205971c *o) {
    u8 full = FALSE;
    u16 total = 0;
    s32 scale = 0x1000;
    UnkNode_0205971c *n;
    s32 tmp;
    s32 r;
    if ((n = Head_0205971c(o)) != NULL) {
        while (n != NULL) {
            Chk_0205971c(n, &full);
            total += n->v0c();
            scale = FX_Mul(scale, n->f3c);
            n = iSAL1_Group_GetParent(n);
        }
    }
    total += iSAL1_AudioManager_GetMasterAttenuation(o->f68);
    iSAL1_AudioManager_GetMasterFrequency(&tmp, o->f68);
    r = FX_Mul(scale, tmp);
    if (full == TRUE) {
        total = 10000;
    }
    if (total != o->f6c) {
        o->f6c = total;
        o->f71 = 1;
    }
    if (o->f64 != r) {
        o->f64 = r;
        o->f72 = 1;
    }
    if (o->f71) {
        o->v11();
    }
    if (o->f75) {
        o->v14();
    }
    if (o->f72) {
        o->v12();
    }
    if (o->f74) {
        o->v13();
    }
    return 0;
}
}

#pragma thumb reset
