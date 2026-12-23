/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 FS_WaitAsync();

void ModsFileStream_WaitAsync(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x10) == 1) {
        FS_WaitAsync(*(u32 *)((u8 *)p0 + 0xc));
    }
    *(u8 *)((u8 *)p0 + 0x10) = 0;
}
