// cc: dsi/1.1 (does not match 2.0/sp2p3)
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_0200780c {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void Update();
    u16 mask;
};

struct UnkStruct_0200780c {
    u8 pad[0x36];
    u16 mask;
    u8 pad38[0x40 - 0x38];
    s32 count;
    u32 pad44;
    UnkObj_0200780c **items;
};

extern "C" {
void ObjVram_unk_0203f56c(void);
void BgVram_unk_0203dd70(void);
}

#define REG_DISPCNT (*(vu32 *)0x04000000)
#define REG_DB_DISPCNT (*(vu32 *)0x04001000)
static inline u32 GetPlane(vu32 *r) { return (*r & 0x1f00) >> 8; }
static inline void SetPlane(vu32 *r, u32 v) { *r = (*r & ~0x1f00) | (v << 8); }

#pragma thumb on
extern "C" void Hud_EnableElements(UnkStruct_0200780c *s) {
    s32 i;
    for (i = 0; i < s->count; i++) {
        UnkObj_0200780c *o = s->items[i];
        o->Update();
        s->mask |= o->mask;
    }
    SetPlane(&REG_DB_DISPCNT, GetPlane(&REG_DB_DISPCNT) | 2);
    SetPlane(&REG_DB_DISPCNT, GetPlane(&REG_DB_DISPCNT) | 1);
    SetPlane(&REG_DISPCNT, GetPlane(&REG_DISPCNT) | 1);
    ObjVram_unk_0203f56c();
    BgVram_unk_0203dd70();
}
#pragma thumb reset
