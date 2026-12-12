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

void func_020d752c(const void *addr, u32 size);
void func_020cf374(void);
void func_020cf420(void);
void func_020cf3d4(const void *src, u32 offset, u32 size);
void func_020cf44c(void);
void func_020cf45c(const void *src, u32 offset, u32 size);
void func_020cf4a0(void);

#pragma thumb on
void func_020c321c(s32 slot, const UnkPal_020c321c *pal, const UnkCmp_020c321c *cmp)
{
    void (*begin)(void);
    void (*end)(void);
    void (*load)(const void *, u32, u32);
    u32 offset;
    s32 n;
    s32 i;
    u32 sz;

    offset = slot << 13;
    func_020d752c(pal->data, pal->size);
    if (slot <= 3) {
        begin = func_020cf374;
        end = func_020cf420;
        load = func_020cf3d4;
    } else {
        offset -= 0x8000;
        begin = func_020cf44c;
        end = func_020cf4a0;
        load = func_020cf45c;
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
