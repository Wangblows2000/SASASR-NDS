#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_0200fa28;

typedef struct {
    u8 pad0[0x2c];
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
} UnkStruct_027e011c_0200fa28;

typedef struct {
    u8 pad0[4];
    u32 f4;
} UnkCnt_0200fa28;

typedef struct {
    void *src;
    u8 pad4[4];
    u32 size;
} UnkDma_0200fa28;

typedef struct {
    u8 pad0[0x10];
    Vec_0200fa28 pos;
    u16 f1c;
    u8 pad1e[2];
    s32 f20;
    s32 f24;
} UnkStruct_0200fa28;

extern UnkStruct_027e011c_0200fa28 data_027e011c;
extern UnkCnt_0200fa28 *gDisplay;
extern u8 data_027e0124[];
extern u8 gCameraBasis[];
extern u32 GXi_DmaId;
extern UnkDma_0200fa28 sFireworkResources;

void MI_Copy36B(void *a, void *b);
void G3dState_Flush(void);
void NNS_G3dGeFlushBuffer(void);
void MI_SendGXCommand(u32 ch, const void *src, u32 size);

static inline void Set(u32 *d, u32 v)
{
    *d = v;
}

static inline void PolyAttr(s32 light, s32 mode, s32 cull, s32 id, s32 alpha, s32 misc)
{
    *(vu32 *)0x040004a4 = light | (mode << 4) | (cull << 6) | misc | (id << 24) | (alpha << 16);
}

#pragma thumb on
void FireworkQuad_Draw(UnkStruct_0200fa28 *o)
{
    if (o->f20 != 0) {
        Vec_0200fa28 s;
        s32 sc = o->f24;
        Set((u32 *)&s.x, sc);
        Set((u32 *)&s.y, sc);
        Set((u32 *)&s.z, sc);
        data_027e011c.f38 = s.x >> 3;
        data_027e011c.f3c = s.y >> 3;
        data_027e011c.f40 = s.z >> 3;
        MI_Copy36B(gCameraBasis, data_027e0124);
        {
            Vec_0200fa28 *p = &o->pos;
            s32 y = p->y;
            s32 z = p->z;
            data_027e011c.f2c = o->pos.x >> 3;
            data_027e011c.f30 = y >> 3;
            data_027e011c.f34 = z >> 3;
        }
        G3dState_Flush();
        NNS_G3dGeFlushBuffer();
        {
            s32 alpha = o->f20;
            UnkCnt_0200fa28 *c = gDisplay;
            u32 n = c->f4 + 1;
            c->f4 = n;
            PolyAttr(0, 0, 3, n % 63, alpha, 0x8000);
        }
        *(vu32 *)0x040004c4 = 0x8000;
        *(vu32 *)0x040004c0 = 0x8000 | o->f1c;
        MI_SendGXCommand(GXi_DmaId, sFireworkResources.src, sFireworkResources.size);
    }
}
#pragma thumb reset
