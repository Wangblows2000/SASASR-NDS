// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_020104f0 {
    fx32 x;
    fx32 y;
    fx32 z;
    Vec_020104f0() {}
    Vec_020104f0(fx32 ax, fx32 ay, fx32 az) { x = ax; y = ay; z = az; }
    void operator=(const Vec_020104f0 &o) { x = o.x; y = o.y; z = o.z; }
};

struct Box_020104f0 {
    Vec_020104f0 a;
    Vec_020104f0 b;
    Box_020104f0() { a.x = 0; a.y = 0; a.z = 0; b.x = 0; b.y = 0; b.z = 0; }
};

struct Range_020104f0 {
    s32 lo;
    s32 hi;
};

struct Entry_020104f0 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[8];
};

struct Course_020104f0 {
    s32 f0;
    u8 pad4[8];
    Entry_020104f0 *fc;
};

struct UnkStruct_020104f0 {
    void *vt;
    s32 owner;
    Box_020104f0 f8;
    Box_020104f0 f20;
    s32 f38[10];
    Range_020104f0 f60[8];
    s32 fa0;
    s32 fa4;
    s32 fa8;
    s32 fac;
    s32 fb0;
};

extern "C" {
extern u8 ChaseCamera_vtable[];
extern Course_020104f0 *gTrackTable;
extern void *gTrack;
s32 Track_FindNearestPathNode(void *o, const Vec_020104f0 *v);
UnkStruct_020104f0 *ChaseCamera_ctor(UnkStruct_020104f0 *self);
}

#pragma thumb on

/* Base constructor: its owner store decides the register of the shared zero. */
static inline void InitBase_020104f0(UnkStruct_020104f0 *self)
{
    self->owner = 0;
    self->vt = ChaseCamera_vtable;
}

static inline void AddRange_020104f0(UnkStruct_020104f0 *self, const Vec_020104f0 &v, s32 a, s32 b)
{
    Course_020104f0 *c = gTrackTable;
    Entry_020104f0 *e = &c->fc[c->f0];
    if (e->f18 == a && e->f1c == b) {
        s32 r = Track_FindNearestPathNode(gTrack, &v);
        self->f60[self->fa0].lo = r - 3;
        self->f60[self->fa0].hi = r + 3;
        self->fa0++;
    }
}

UnkStruct_020104f0 *ChaseCamera_ctor(UnkStruct_020104f0 *self)
{
    InitBase_020104f0(self);
    self->fa8 = 0;
    self->fa4 = 0;
    self->fac = 0;
    self->fa0 = 0;
    self->f8 = Box_020104f0();
    self->f20 = Box_020104f0();
    self->f38[0] = 0;
    self->f38[1] = 0;
    self->f38[2] = 0;
    self->f38[3] = 0;
    self->f38[4] = 0;
    self->f38[5] = 0;
    self->f38[6] = 0;
    self->f38[7] = 0;
    self->f38[8] = 0;
    self->f38[9] = 0;
    AddRange_020104f0(self, Vec_020104f0(0xa000, (fx32)0xffff1000, 0x007c1000), 4, 2);
    AddRange_020104f0(self, Vec_020104f0((fx32)0xff672000, (fx32)0xffff0000, (fx32)0xff084000), 4, 2);
    AddRange_020104f0(self, Vec_020104f0((fx32)0xfece4000, 0x0057b000, 0x1b000), 4, 0);
    AddRange_020104f0(self, Vec_020104f0(0x00f68000, 0x00f2f000, (fx32)0xffff9000), 2, 2);
    AddRange_020104f0(self, Vec_020104f0(0x01a0b000, (fx32)0xffed1000, 0x022e9000), 2, 1);
    return self;
}

#pragma thumb reset
