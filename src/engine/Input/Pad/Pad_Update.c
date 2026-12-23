#include <nitro/types.h>

typedef struct {
    s32 a;      /* 0x00 */
    s32 b;      /* 0x04 */
    s32 r;      /* 0x08 */
    s32 l;      /* 0x0c */
    s32 start;  /* 0x10 */
    s32 select; /* 0x14 */
    s32 x;      /* 0x18 */
    s32 y;      /* 0x1c */
    s32 debug;  /* 0x20 */
    s32 left;   /* 0x24 */
    s32 right;  /* 0x28 */
    s32 up;     /* 0x2c */
    s32 down;   /* 0x30 */
    u8 pad34[0x48 - 0x34];
    s32 frames; /* 0x48 */
    u8 pad4c;
    u8 locked;  /* 0x4d */
} UnkStruct_02036fdc;

void Pad_UpdateTouch(UnkStruct_02036fdc *p);
void Pad_UpdateLid(UnkStruct_02036fdc *p);

#pragma thumb on

u16 Pad_Update(UnkStruct_02036fdc *p)
{
    u16 keys;

    Pad_UpdateTouch(p);
    p->frames++;
    keys = (u16)(((*(vu16 *)0x04000130 | *(vu16 *)0x02ffffa8) ^ 0x2fff) & 0x2fff);
    keys = (u16)(keys & ~((keys & 0x40) << 1) & ~((keys & 0x20) >> 1));
    if (p->locked) {
        keys = 0;
    }
    p->a = (keys & 0x1) ? p->a + 1 : 0;
    p->b = (keys & 0x2) ? p->b + 1 : 0;
    p->r = (keys & 0x400) ? p->r + 1 : 0;
    p->l = (keys & 0x800) ? p->l + 1 : 0;
    p->start = (keys & 0x8) ? p->start + 1 : 0;
    p->select = (keys & 0x4) ? p->select + 1 : 0;
    p->x = (keys & 0x200) ? p->x + 1 : 0;
    p->y = (keys & 0x100) ? p->y + 1 : 0;
    p->left = (keys & 0x20) ? p->left + 1 : 0;
    p->right = (keys & 0x10) ? p->right + 1 : 0;
    p->up = (keys & 0x40) ? p->up + 1 : 0;
    p->down = (keys & 0x80) ? p->down + 1 : 0;
    p->debug = (keys & 0x2000) ? p->debug + 1 : 0;
    Pad_UpdateLid(p);
    return keys;
}

#pragma thumb reset
