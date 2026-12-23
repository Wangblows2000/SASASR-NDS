#include <w192/msl.h>

#pragma thumb on
void __prep_buffer(W192File *f) {
    f->buffer_ptr = f->buffer;
    f->buffer_len = f->buffer_size - (f->position & f->buffer_alignment);
    f->buffer_pos = f->position;
}
#pragma thumb reset
