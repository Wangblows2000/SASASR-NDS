#include <nitro/types.h>
#include <w5/ent40.h>

typedef struct {
    u8 f0[0x30];
    u8 f30[0x18];
    u8 f48[3];
} UnkSub_02015e34;

typedef struct {
    u8 pad0[0x126];
    UnkSub_02015e34 f126;
} UnkG_02015e34;

void memset(void *dst, s32 val, u32 size);

static inline void Clear(void *p, u8 v, u32 n)
{
    u8 *q;
    u32 c;
    q = (u8 *)p;
    c = n;
    do {
        *q++ = v;
    } while (--c != 0);
}

typedef struct {
    u8 pad0[0x118];
    u8 f118[2];
    u16 f11a;
    u8 f11c;
    u8 f11d;
    u8 f11e;
    u8 f11f;
    u8 f120;
    u8 f121;
    u8 f122;
    u8 f123;
    u8 f124;
    u8 pad125[0x174 - 0x125];
    u8 f174[0x26c - 0x174];
    UnkStruct_Ent40 f26c;
    u8 pad5cc[0x1411 - 0x5cc];
    u8 f1411;
    u8 f1412;
} UnkObj_02015e34;

extern UnkG_02015e34 *gGameData;

void MIi_CpuClearFast(u32 v, void *dst, u32 size);
void SaveData_Reset(void *p);
void DWC_CreateUserData(UnkStruct_Ent40 *p);
u64 DWC_CreateFriendKey(UnkStruct_Ent40 *p);
BOOL DWCi_Acc_IsMutualBuddy(UnkStruct_Ent40_e *e);
void DWCi_Acc_ClearBuddyFlags(UnkStruct_Ent40_e *e);
void DWC_ClearDirtyFlag(UnkStruct_Ent40 *p);

#pragma thumb on
#pragma opt_propagation off

void GameData_ResetLicenseData(UnkObj_02015e34 *o)
{
    UnkG_02015e34 *g;
    UnkSub_02015e34 *s;
    u8 *t;
    u8 z;
    u32 i;

    z = 0;
    o->f1411 = z;
    o->f1412 = z;
    MIi_CpuClearFast(0, o->f118, 0x9b4);
    o->f11a = 2;
    SaveData_Reset(o->f174);
    g = gGameData;
    s = &g->f126;
    memset(s, 0, 0x30);
    Clear(s->f30, z, sizeof(s->f30));
    t = s->f48;
    t[0] = 0;
    t[1] = 0;
    t[2] = 0;
    o->f11d = 0;
    o->f11c = 1;
    o->f11e = 10;
    o->f11f = 10;
    o->f121 = 3;
    o->f120 = 6;
    o->f122 = 0;
    o->f123 = 1;
    o->f124 = 1;
    DWC_CreateUserData(&o->f26c);
    o->f26c.v = DWC_CreateFriendKey(&o->f26c);
    i = 0;
    do {
        if (DWC_IsValidFriendData(&o->f26c.e[i]) && DWCi_Acc_IsMutualBuddy(&o->f26c.e[i])) {
            DWCi_Acc_ClearBuddyFlags(&o->f26c.e[i]);
        }
    } while (++i < 0x40);
    DWC_ClearDirtyFlag(&o->f26c);
}

#pragma thumb reset
