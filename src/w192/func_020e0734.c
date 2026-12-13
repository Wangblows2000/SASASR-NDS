#include <w192/msl.h>

s32 func_020e0d48(W192File *f);

#pragma thumb on
s32 func_020e0734(void) {
    s32 result = 0;
    int i = 1;
    W192File *p = &data_02113d18[0];

    do {
        if (p->mode.file_kind != 0 && (p->mode.buffer_mode & 1) && p->state.io_state == 1) {
            if (func_020e0d48(p) != 0) {
                result = -1;
            }
        }
        if (i < 3) {
            p = &data_02113d18[i++];
        } else {
            p = NULL;
        }
    } while (p != NULL);
    return result;
}
#pragma thumb reset
