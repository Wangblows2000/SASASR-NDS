#include <nitro/types.h>
#include <w46/strm.h>

#pragma thumb on

void func_020c8384(UnkStrm_02127200 **handle);
void func_020c8808(UnkStrm_02127200 *e);

UnkStrm_02127200 *func_020c8530(UnkStrm_02127200 **handle, int idx, s32 prio) {
    UnkStrm_02127200 *e;
    if (*handle != 0) {
        func_020c8384(handle);
    }
    e = &data_02127200[idx];
    if (e->buf == 0) {
        return 0;
    }
    if (e->b0) {
        if (prio < e->prio) {
            return 0;
        }
        func_020c8808(e);
    }
    e->prio = prio;
    e->b0 = 1;
    e->handle = handle;
    *handle = e;
    return e;
}

#pragma thumb reset
