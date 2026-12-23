#include <nitro/types.h>

u8 *CARD_GetOwnRomHeader(void);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void MI_CpuFill8(void *dst, s32 v, u32 n);
void FS_SeekFile(void *f, u32 off, u32 whence);
void FS_ReadFile(void *f, void *dst, u32 n);

#pragma thumb on

u32 WFSi_ReadRomDevice(u8 *p, void *dst, u32 off, u32 n) {
    if (off < 8) {
        u8 *b = CARD_GetOwnRomHeader();
        u32 max = 0x160 - off;
        if (n > max) {
            n = max;
        }
        MI_CpuCopy8(b + off, dst, n);
    } else {
        if (off < 0x8000) {
            u32 lim = 0x8000 - off;
            u32 k = n;
            if (n > lim) {
                k = lim;
            }
            MI_CpuFill8(dst, 0, n);
            off += k;
            n -= k;
        }
        if (n != 0) {
            FS_SeekFile(p + 0x10, off, 0);
            FS_ReadFile(p + 0x10, dst, n);
        }
    }
    return n;
}

#pragma thumb reset
