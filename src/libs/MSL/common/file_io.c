#include <nitro/types.h>
#include "libs/MSL/common/file_io.h"
#include "libs/MSL/common/ansi_files.h"
#include "libs/MSL/common/buffer_io.h"

#pragma thumb on

s32 fclose(W192File_fclose *f) {
    s32 flush_result;
    s32 close_result;

    if (f == NULL) {
        return -1;
    }
    if (f->mode.file_kind == 0) {
        return 0;
    }
    flush_result = fflush((W192File_fflush *)f);
    close_result = f->close_proc(f->handle);
    f->mode.file_kind = 0;
    f->handle = 0;
    if (f->state.free_buffer) {
        return -1;
    }
    return (flush_result || close_result) ? -1 : 0;
}

s32 fflush(W192File_fflush *f) {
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
    if (__flush_buffer((W192File___flush_buffer *)f, NULL) != 0) {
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

