// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkHash_020362ec {
    u32 v;
    UnkHash_020362ec() {}
    UnkHash_020362ec(const UnkHash_020362ec &o) : v(o.v) {}
    bool operator==(const UnkHash_020362ec &o) const { return v == o.v; }
};

struct UnkItem_020362ec {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual UnkHash_020362ec v4();
};

struct UnkArg_020362ec {
    u8 pad0[0x50];
    UnkItem_020362ec *f50;
};

struct UnkStruct_020362ec;

struct UnkMgrObj_020362ec {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(UnkStruct_020362ec *, UnkArg_020362ec *);
};

struct UnkMgr_020362ec {
    u8 pad0[0x60];
    UnkMgrObj_020362ec *f60;
};

struct UnkStruct_020362ec {
    u8 pad0[0x49];
    u8 f49;
    u8 pad4a[0x138 - 0x4a];
    u32 f138;
};

extern "C" {

extern UnkMgr_020362ec *gRace;
extern u32 sRacerTypeHashGuard;
extern UnkHash_020362ec sRacerTypeHash;
extern char data_02106008[];

u32 NameHash_FromString(UnkHash_020362ec *h, const char *s);
void Trap_Destroy(UnkStruct_020362ec *, UnkItem_020362ec *);

BOOL Trap_OnProjectileHit(UnkStruct_020362ec *o, UnkArg_020362ec *a)
{
    if (o->f49 != 0 && o->f138 <= 1) {
    gRace->f60->v17(o, a);
    if (!(sRacerTypeHashGuard & 1)) {
        sRacerTypeHash.v = NameHash_FromString(&sRacerTypeHash, data_02106008);
        sRacerTypeHashGuard |= 1;
    }
    {
        UnkHash_020362ec hs = sRacerTypeHash;
        Trap_Destroy(o, a->f50->v4() == hs ? a->f50 : 0);
    }
    return TRUE;
    }
    return FALSE;
}

}

#pragma thumb reset
