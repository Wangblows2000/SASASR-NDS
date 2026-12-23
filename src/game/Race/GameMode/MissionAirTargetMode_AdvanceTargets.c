// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>
extern "C" {
#include "w13/rand.h"
}

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} Info_02022d3c;

struct Item_02022d3c {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void Start(s32 a);
    u8 pad4[0x40 - 4];
    Info_02022d3c *f40;
};

typedef struct {
    u8 pad[0x14];
} Slot_02022d3c;

typedef struct {
    u8 pad0[0xc];
    s32 n;
    u8 pad10[4];
    Item_02022d3c *tab[(0x214 - 0x14) / 4];
    s32 order[3];
    Slot_02022d3c slots[3];
} UnkStruct_02022d3c;

extern "C" {
extern UnkRand_w13 gRandom;
extern u8 data_02105d20[];
extern void *gMinimap;
void MinimapItem_Init(Slot_02022d3c *s, s32 a, Item_02022d3c *it, void *b);
void MinimapItem_SetCell(Slot_02022d3c *s, s32 i);
void Minimap_AddItem(void *mgr, Slot_02022d3c *s);
void MinimapItem_SetOwner(Slot_02022d3c *s, Item_02022d3c *it);
void MissionAirTargetMode_AdvanceTargets(UnkStruct_02022d3c *o, u8 reset);
}

#pragma thumb on

void MissionAirTargetMode_AdvanceTargets(UnkStruct_02022d3c *o, u8 reset)
{
    s32 n;
    s32 last;
    s32 m;
    s32 i;
    s32 j;
    BOOL dup;
    Item_02022d3c *it;

    n = o->n;
    if (n == 0) {
        return;
    }
    if (n > 3) {
        n = 3;
    }
    if (reset) {
        for (i = 0; i < 3; i++) {
            o->order[i] = -1;
        }
    }
    if (!reset) {
        o->tab[o->order[0]]->Start(0);
    }
    last = o->order[0];
    if (o->n <= 3) {
        last = -2;
    }
    m = n - 1;
    do {
        for (i = 0; i < n - 1; i++) {
            o->order[i] = o->order[i + 1];
        }
        do {
            o->order[(u32)m] = Rand32_w13(&gRandom, o->n);
            dup = last == o->order[(u32)m];
            for (j = 0; j < n - 1; j++) {
                if (o->order[j] == o->order[(u32)m]) {
                    dup = TRUE;
                    break;
                }
            }
        } while (dup);
    } while (o->order[0] == -1);
    for (i = 0; i < n; i++) {
        it = o->tab[o->order[i]];
        it->Start(1);
        it->f40->f18 = i;
    }
    if (reset) {
        for (i = 0; i < n; i++) {
            MinimapItem_Init(&o->slots[i], 5, o->tab[o->order[i]], data_02105d20);
            MinimapItem_SetCell(&o->slots[i], i);
            Minimap_AddItem(gMinimap, &o->slots[i]);
        }
    } else {
        for (i = 0; i < n; i++) {
            MinimapItem_SetOwner(&o->slots[i], o->tab[o->order[i]]);
        }
    }
}
#pragma thumb reset
