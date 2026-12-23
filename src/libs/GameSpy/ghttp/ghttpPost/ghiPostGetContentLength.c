/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ghiPostGetHasFilesContentLength();
s32 ghiPostGetNoFilesContentLength();

s32 ghiPostGetContentLength(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x160);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = *(u32 *)((u8 *)t0 + 0xc);
    if (t1 != 0) {
        s32 t2 = ghiPostGetHasFilesContentLength(p0, t1);
        return t2;
    }
    s32 t3 = ghiPostGetNoFilesContentLength();
    return t3;
}

#pragma thumb reset
