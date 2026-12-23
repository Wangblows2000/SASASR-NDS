#include <nitro/types.h>

typedef struct {
    u8 blk[3][0x40];
    u8 c0;
    u8 c1;
} UnkStruct_020415a8_sub;

typedef struct {
    void *heap;
    u32 f4;
    UnkStruct_020415a8_sub *tab[4];
    u8 f18[0x40];
    u8 f58[0x18];
    u8 f70[0x60];
    u32 fd0;
    u8 fd4;
    u8 fd5;
    u8 pad_d6[2];
    u32 fd8;
    u8 fdc[0xf8 - 0xdc];
    void *ff8;
    u32 ffc;
    u32 f100;
    u8 pad_104[0x110 - 0x104];
    u8 f110[0x20];
    u8 f130[8];
    u8 f138[8];
    u32 f140;
    u32 f144;
    u8 f148[0x10];
    u8 f158[0x140];
    u8 f298[0x140];
    u8 f3d8[0x10];
    u32 f3e8;
    u8 f3ec;
    u8 pad_3ed[3];
    u32 f3f0;
    u8 f3f4;
    u8 pad_3f5[3];
    void *f3f8;
    u8 pad_3fc[0x408 - 0x3fc];
    u32 f408;
    u32 f40c;
    u32 f410;
    u32 f414;
    u32 f418;
    u32 f41c[4];
    u32 f42c[4];
    u32 f43c;
    u64 f440[4];
    u32 f460;
    u32 f464;
    u32 f468;
    u8 f46c;
} UnkStruct_020415a8;

void *NetHeap_Alloc(void *heap, u32 size, u16 tag);
void MI_CpuFill8(void *dst, s32 v, u32 n);
void MIi_CpuClear16(u32 v, void *dst, u32 n);
void NetPacketQueue_Init(void *p, void *buf, u32 a, u32 b, u32 c);
void NetInfoRequests_ctor(void *p);

#pragma thumb on

UnkStruct_020415a8 *NetSession_ctor(UnkStruct_020415a8 *o, void *heap, u32 b)
{
    u32 i;
    u32 j;
    UnkStruct_020415a8_sub *s;

    o->heap = heap;
    o->fd0 = 0;
    o->fd4 = 0;
    o->fd5 = 0;
    o->fd8 = 0;
    o->f4 = b;
    o->ffc = 0;
    o->f3e8 = 0;
    o->f3ec = 0;
    o->f3f0 = 0;
    o->f3f4 = 1;
    o->f408 = 0;
    o->f40c = 0;
    o->f410 = 0;
    o->f414 = 0;
    o->f418 = 0;
    o->f43c = 0;
    for (j = 0; j < 4; j++) {
        o->f440[j] = 0;
    }
    o->f464 = 0;
    o->f460 = 0;
    o->f468 = 0;
    o->f46c = 0;
    for (i = 0; i < 4; i++) {
        o->tab[i] = (UnkStruct_020415a8_sub *)NetHeap_Alloc(o->heap, 0xc2, (u16)(i + 0x28));
        s = o->tab[i];
        for (j = 0; j < 3; j++) {
            MI_CpuFill8(s->blk[j], 0, 0x40);
        }
        s->c0 = 0;
        s->c1 = 0;
        o->f41c[i] = 0;
        o->f42c[i] = 0;
        o->f100 = 0;
    }
    MIi_CpuClear16(0, o->f58, 0x18);
    MI_CpuFill8(o->f70, 0, 0x60);
    MI_CpuFill8(o->f3d8, 0, 0x10);
    MI_CpuFill8(o->f18, 0, 0x40);
    o->ff8 = NetHeap_Alloc(o->heap, 0x2200, 0x3f);
    NetPacketQueue_Init(o->fdc, o->ff8, 0x2000, 0x200, 1);
    MI_CpuFill8(o->f110, 0, 0x20);
    MI_CpuFill8(o->f130, 0, 8);
    MI_CpuFill8(o->f138, 0, 8);
    o->f140 = 0;
    o->f144 = 0;
    MI_CpuFill8(o->f148, 0, 0x10);
    MI_CpuFill8(o->f158, 0, 0x140);
    MI_CpuFill8(o->f298, 0, 0x140);
    o->f3f8 = NetHeap_Alloc(o->heap, 0x1c, 0x40);
    NetInfoRequests_ctor(o->f3f8);
    return o;
}

#pragma thumb reset
