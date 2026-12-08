#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

extern u8 data_0210eee4[];
void func_020d5208(const void *src, void *dst, u32 size);
s32 func_020e1324(const void *a, const void *b, u32 n);

u16 func_0209a424(const void *buf) {
    W33Hdr hdr;
    func_020d5208(buf, &hdr, 8);
    if (func_020e1324(hdr.tag, data_0210eee4, 2) == 0) {
        return hdr.type;
    }
    return 0;
}

#pragma thumb reset
