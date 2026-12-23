#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

extern u8 data_0210eee4[];
void MI_CpuCopy8(const void *src, void *dst, u32 size);
s32 memcmp(const void *a, const void *b, u32 n);

u16 DWCi_GetTransHeaderType(const void *buf) {
    W33Hdr hdr;
    MI_CpuCopy8(buf, &hdr, 8);
    if (memcmp(hdr.tag, data_0210eee4, 2) == 0) {
        return hdr.type;
    }
    return 0;
}

#pragma thumb reset
