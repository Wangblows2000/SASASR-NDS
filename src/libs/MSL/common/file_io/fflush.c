#include <w192/msl.h>

s32 __flush_all(void);
s32 __flush_buffer(W192File *f, u32 *flushed);

#pragma thumb on
s32 fflush(W192File *f) {
    if (f == NULL) {
        return __flush_all();
    }
    if (f->error || f->mode.file_kind == 0) {
        return -1;
    }
    if (f->mode.io_mode == 1) {
        return 0;
    }
    if (f->state.io_state >= 3) {
        f->state.io_state = 2;
    }
    if (f->state.io_state == 2) {
        f->buffer_len = 0;
    }
    if (f->state.io_state != 1) {
        f->state.io_state = 0;
        return 0;
    }
    if (__flush_buffer(f, NULL) != 0) {
        f->error = 1;
        f->buffer_len = 0;
        return -1;
    }
    f->state.io_state = 0;
    f->position = 0;
    f->buffer_len = 0;
    return 0;
}
#pragma thumb reset
