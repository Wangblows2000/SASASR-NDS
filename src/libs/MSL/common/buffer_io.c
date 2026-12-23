#include <nitro/types.h>
#include "libs/MSL/common/buffer_io.h"

#pragma thumb on

void __convert_from_newlines(void) {
}

void __convert_to_newlines(void) {
}

void __prep_buffer(W192File___prep_buffer *f) {
    f->buffer_ptr = f->buffer;
    f->buffer_len = f->buffer_size - (f->position & f->buffer_alignment);
    f->buffer_pos = f->position;
}

s32 __load_buffer(W192File___load_buffer *f, u32 *loaded, s32 alignment) {
    s32 ioresult;

    __prep_buffer((W192File___prep_buffer *)f);
    if (alignment == 1) {
        f->buffer_len = f->buffer_size;
    }
    ioresult = f->read_proc(f->handle, f->buffer, &f->buffer_len, f->ref_con);
    if (ioresult == 2) {
        f->buffer_len = 0;
    }
    if (loaded != NULL) {
        *loaded = f->buffer_len;
    }
    if (ioresult != 0) {
        return ioresult;
    }
    f->position += f->buffer_len;
    if (!f->mode.binary_io) {
        ((void (*)(u8 *, u32 *))__convert_to_newlines)(f->buffer, &f->buffer_len);
    }
    return 0;
}

s32 __flush_buffer(W192File___flush_buffer *f, u32 *flushed) {
    s32 ioresult;
    u32 len;

    len = f->buffer_ptr - f->buffer;
    if (len != 0) {
        f->buffer_len = len;
        if (!f->mode.binary_io) {
            ((void (*)(u8 *, u32 *))__convert_from_newlines)(f->buffer, &f->buffer_len);
        }
        ioresult = f->write_proc(f->handle, f->buffer, &f->buffer_len, f->ref_con);
        if (flushed != NULL) {
            *flushed = f->buffer_len;
        }
        if (ioresult != 0) {
            return ioresult;
        }
        f->position += f->buffer_len;
    }
    __prep_buffer((W192File___prep_buffer *)f);
    return 0;
}
#pragma thumb reset

