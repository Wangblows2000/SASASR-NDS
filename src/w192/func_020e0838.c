#include <w192/msl.h>

void func_020e07d0(W192File *f);
void func_020e07c8(u8 *buf, u32 *len);

#pragma thumb on
s32 func_020e0838(W192File *f, u32 *flushed) {
    s32 ioresult;
    u32 len;

    len = f->buffer_ptr - f->buffer;
    if (len != 0) {
        f->buffer_len = len;
        if (!f->mode.binary_io) {
            func_020e07c8(f->buffer, &f->buffer_len);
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
    func_020e07d0(f);
    return 0;
}
#pragma thumb reset
