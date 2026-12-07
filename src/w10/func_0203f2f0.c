#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 next;
    u16 size;
} UnkBlk_0203f2f0;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u32 f8;
    u32 fc;
    UnkBlk_0203f2f0 tab[1];
} UnkStruct_0203f2f0;

u32 func_020cda5c(u32, u32);

void func_0203f2f0(UnkStruct_0203f2f0 *p, u32 size) {
    u32 n;
    u16 m;
    p->f0 = size >> 10;
    p->f2 = 0;
    if (p->f0 > 0x80) {
        p->f0 = 0x100;
        p->f2 = 8;
    } else if (p->f0 > 0x40) {
        p->f0 = 0x80;
        p->f2 = 7;
    } else if (p->f0 > 0x20) {
        p->f0 = 0x40;
        p->f2 = 6;
    } else {
        p->f0 = 0x20;
        p->f2 = 5;
    }
    n = func_020cda5c(size, p->f0);
    if (n > 0x400) {
        n = 0x400;
    }
    m = n;
    p->tab[0].next = m;
    p->tab[0].size = m;
    p->tab[n].next = m;
    p->tab[n].size = 0;
    p->f4 = 0;
    p->f6 = m;
    p->f8 = size;
    p->fc = 0;
}

#pragma thumb reset
