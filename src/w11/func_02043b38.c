#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 type : 8;
    u32 f8 : 4;
    u32 f12 : 4;
    u32 size : 16;
} UnkHdr_02043b38;

typedef struct {
    u16 f0;
    u16 size;
    UnkHdr_02043b38 hdr;
    u8 data[1];
} UnkMsg_02043b38;

UnkMsg_02043b38 *func_020434d8(u8 *o, u32 size, u32 b);
u32 func_02041f94(void *p);
u32 func_02041fa4(void *p);
void func_020d5208(const void *src, void *dst, u32 n);
BOOL func_02043520(u8 *o, void *msg, s32 max);

void func_02043b38(u8 *o, const void *src, u32 len, s32 max)
{
    UnkMsg_02043b38 *m = func_020434d8(o, 0xc, len + 4);
    UnkHdr_02043b38 *h = &m->hdr;
    h->type = 0x37;
    h->size = len + 4;
    h->f8 = func_02041f94(*(void **)(o + 4));
    h->f12 = func_02041fa4(*(void **)(o + 4));
    func_020d5208(src, h + 1, len);
    func_02043520(o, m, max);
}

#pragma thumb reset
