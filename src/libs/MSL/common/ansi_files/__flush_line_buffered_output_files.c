#include <w192/msl.h>

s32 fflush(W192File *f);

#pragma thumb on
s32 __flush_line_buffered_output_files(void) {
    s32 result = 0;
    int i = 1;
    W192File *p = &__files[0];

    do {
        if (p->mode.file_kind != 0 && (p->mode.buffer_mode & 1) && p->state.io_state == 1) {
            if (fflush(p) != 0) {
                result = -1;
            }
        }
        if (i < 3) {
            p = &__files[i++];
        } else {
            p = NULL;
        }
    } while (p != NULL);
    return result;
}
#pragma thumb reset
