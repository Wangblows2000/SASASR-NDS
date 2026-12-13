#include <w192/msl.h>

s32 func_020e0d48(W192File *f);

#pragma thumb on
s32 func_020e0cf8(W192File *f) {
    s32 flush_result;
    s32 close_result;

    if (f == NULL) {
        return -1;
    }
    if (f->mode.file_kind == 0) {
        return 0;
    }
    flush_result = func_020e0d48(f);
    close_result = f->close_proc(f->handle);
    f->mode.file_kind = 0;
    f->handle = 0;
    if (f->state.free_buffer) {
        return -1;
    }
    return (flush_result || close_result) ? -1 : 0;
}
#pragma thumb reset
