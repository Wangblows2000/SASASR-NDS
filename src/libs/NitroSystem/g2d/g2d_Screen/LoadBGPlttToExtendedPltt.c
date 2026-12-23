#include <nitro/types.h>

typedef struct {
    u32 fmt;
    u32 unk4;
    u32 size;
    void *data;
} UnkPal_020c321c;

typedef struct {
    u16 num;
    u16 unk2;
    u16 *idx;
} UnkCmp_020c321c;

void DC_FlushRange(const void *addr, u32 size);
void GX_BeginLoadBGExtPltt(void);
void GX_EndLoadBGExtPltt(void);
void GX_LoadBGExtPltt(const void *src, u32 offset, u32 size);
void GXS_BeginLoadBGExtPltt(void);
void GXS_LoadBGExtPltt(const void *src, u32 offset, u32 size);
void GXS_EndLoadBGExtPltt(void);

#pragma thumb on
void LoadBGPlttToExtendedPltt(s32 slot, const UnkPal_020c321c *pal, const UnkCmp_020c321c *cmp)
{
    void (*begin)(void);
    void (*end)(void);
    void (*load)(const void *, u32, u32);
    u32 offset;
    s32 n;
    s32 i;
    u32 sz;

    offset = slot << 13;
    DC_FlushRange(pal->data, pal->size);
    if (slot <= 3) {
        begin = GX_BeginLoadBGExtPltt;
        end = GX_EndLoadBGExtPltt;
        load = GX_LoadBGExtPltt;
    } else {
        offset -= 0x8000;
        begin = GXS_BeginLoadBGExtPltt;
        end = GXS_EndLoadBGExtPltt;
        load = GXS_LoadBGExtPltt;
    }
    if (cmp != NULL) {
        switch (pal->fmt) {
        case 3:
            sz = 0x20;
            break;
        case 4:
            sz = 0x200;
            break;
        default:
            sz = 0;
            break;
        }
        n = cmp->num;
        for (i = 0; i < n; i++) {
            u32 idx = cmp->idx[i];
            const u8 *src = (u8 *)pal->data + sz * i;
            begin();
            load(src, offset + sz * idx, sz);
            end();
        }
    } else {
        begin();
        load(pal->data, offset, pal->size);
        end();
    }
}
#pragma thumb reset
