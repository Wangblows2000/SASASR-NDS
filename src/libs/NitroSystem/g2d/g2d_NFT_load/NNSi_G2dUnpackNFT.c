#include <nitro/types.h>

#pragma opt_dead_assignments off
#pragma thumb on

typedef struct {
    u32 kind;
    u32 size;
} UnkBlock_020c583c;

typedef struct {
    u8 pad0[0xc];
    u16 headerSize;
    u16 numBlocks;
} UnkHeader_020c583c;

typedef struct {
    u32 f0;
    u32 f4;
    u32 glyph;
    u32 width;
    u32 map;
} UnkInfo_020c583c;

typedef struct {
    u32 f0;
    u32 next;
} UnkWidth_020c583c;

typedef struct {
    u32 f0;
    u32 f4;
    u32 next;
} UnkMap_020c583c;

void NNSi_G2dUnpackNFT(UnkHeader_020c583c *h)
{
    UnkBlock_020c583c *blk;
    UnkInfo_020c583c *info;
    UnkWidth_020c583c *width;
    UnkMap_020c583c *map;
    int i;
    u32 unused = 0;    /* dead store; kept by opt_dead_assignments off, sets the register order */

    blk = (UnkBlock_020c583c *)((u8 *)h + h->headerSize);
    for (i = 0; i < h->numBlocks; i++) {
        switch (blk->kind) {
        case 0x46494e46:
            info = (UnkInfo_020c583c *)((u8 *)blk + 8);
            info->glyph += (u32)h;
            if (info->width != 0) {
                info->width += (u32)h;
            }
            if (info->map != 0) {
                info->map += (u32)h;
            }
            break;
        case 0x43574448:
            width = (UnkWidth_020c583c *)((u8 *)blk + 8);
            if (width->next != 0) {
                width->next += (u32)h;
            }
            break;
        case 0x434d4150:
            map = (UnkMap_020c583c *)((u8 *)blk + 8);
            if (map->next != 0) {
                map->next += (u32)h;
            }
            break;
        case 0x43474c50:
            break;
        }
        blk = (UnkBlock_020c583c *)((u8 *)blk + blk->size);
    }
}

#pragma thumb reset
