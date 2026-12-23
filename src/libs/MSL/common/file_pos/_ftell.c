#include <w192/msl.h>

extern s32 errno;

#pragma thumb on
u32 _ftell(W192File *f) {
    u32 pos;
    u8 kind = f->mode.file_kind;
    u32 state;

    if ((u8)(kind + 0xff) > 1 || f->error) {
        errno = 0x28;
        return -1;
    }
    state = f->state.io_state;
    if (state == 0) {
        return f->position;
    }
    pos = f->buffer_pos + (f->buffer_ptr - f->buffer);
    if (state >= 3) {
        pos -= state - 2;
    }
    return pos;
}
#pragma thumb reset
