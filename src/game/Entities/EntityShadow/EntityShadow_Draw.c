#include <nitro/types.h>

#pragma thumb on

typedef struct { s32 x, y, z; } Vec_0203c608;

typedef struct {
    u8 pad0[0x2c];
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
} UnkStruct_027e011c_0203c608;

typedef struct {
    u8 pad0[4];
    u32 f4;
} UnkCnt_0203c608;

typedef struct {
    u8 pad0[4];
    s32 f4;
    s32 f8;
} UnkStruct_021151c8_0203c608;

typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[0xb];
    Vec_0203c608 f10;
    Vec_0203c608 f1c;
    u8 f28[0x24];
    u16 f4c;
    u8 pad4e[2];
    u32 f50;
} UnkStruct_0203c608;

extern UnkStruct_027e011c_0203c608 data_027e011c;
extern u8 data_027e0124[];
extern UnkCnt_0203c608 *gDisplay;
extern void *GXi_DmaId;
extern UnkStruct_021151c8_0203c608 sShadowResources;

void MI_Copy36B(void *, void *);
void G3dState_Flush(void);
void NNS_G3dGeFlushBuffer(void);
void MI_SendGXCommand(void *, s32, s32);

static inline void setA(Vec_0203c608 *v) {
    s32 *a = (s32 *)v;
    s32 y = a[1], z = a[2], x = a[0];
    data_027e011c.f38 = x >> 3;
    data_027e011c.f3c = y >> 3;
    data_027e011c.f40 = z >> 3;
}

static inline void setB(Vec_0203c608 *v) {
    s32 *a = (s32 *)v;
    s32 y = a[1], z = a[2], x = a[0];
    data_027e011c.f2c = x >> 3;
    data_027e011c.f30 = y >> 3;
    data_027e011c.f34 = z >> 3;
}

static inline void PolyAttr(int light, int polyMode, int cullMode, int polygonID, int alpha, int misc) {
    *(vu32 *)0x040004a4 = (u32)(light | (polyMode << 4) | (cullMode << 6) | misc | (polygonID << 24) | (alpha << 16));
}

void EntityShadow_Draw(UnkStruct_0203c608 *p) {
    u32 id;
    UnkCnt_0203c608 *c;
    u32 n;
    if (p->f50 != 0 && p->f4 != 0) {
        setA(&p->f1c);
        MI_Copy36B(p->f28, data_027e0124);
        setB(&p->f10);
        G3dState_Flush();
        NNS_G3dGeFlushBuffer();
        id = p->f50;
        c = gDisplay;
        n = c->f4 + 1;
        c->f4 = n;
        PolyAttr(0, 0, 3, n % 63, id, 0x8000);
        *(vu32 *)0x040004c4 = 0x8000;
        *(vu32 *)0x040004c0 = 0x8000 | p->f4c;
        MI_SendGXCommand(GXi_DmaId, sShadowResources.f8, sShadowResources.f4);
    }
}

#pragma thumb reset
