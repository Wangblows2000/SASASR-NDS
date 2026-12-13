#include <nitro/types.h>
#include <w29/snd36c.h>

#pragma thumb on

void func_0208971c(void *task);

void func_020896c4(void *task) {
    s32 y;
    s32 x;
    UnkStruct_0212036c *d = &data_0212036c;
    func_0208ca1c(d->f4[4], 0, &y, &x);
    y -= 8;
    if (y > 0x98) {
        func_0208c940(d->f4[4], -1, y, 0x21);
        return;
    }
    y = 0x98;
    func_0208c940(d->f4[4], -1, y, 0x21);
    func_0208e3c4(task, func_0208971c);
}

#pragma thumb reset
