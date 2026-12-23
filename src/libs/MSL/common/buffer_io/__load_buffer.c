#include <w192/msl.h>

void __prep_buffer(W192File *f);
void __convert_to_newlines(u8 *buf, u32 *len);

#pragma thumb on
s32 __load_buffer(W192File *f, u32 *loaded, s32 alignment) {
    s32 ioresult;

    __prep_buffer(f);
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
        __convert_to_newlines(f->buffer, &f->buffer_len);
    }
    return 0;
}
#pragma thumb reset
