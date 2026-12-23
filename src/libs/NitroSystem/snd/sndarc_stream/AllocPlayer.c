#include <nitro/types.h>
#include <w46/strm.h>

#pragma thumb on

void NNS_SndStrmHandleRelease(UnkStrm_02127200 **handle);
void ForceStopStrm_sndarc_stream(UnkStrm_02127200 *e);

UnkStrm_02127200 *AllocPlayer(UnkStrm_02127200 **handle, int idx, s32 prio) {
    UnkStrm_02127200 *e;
    if (*handle != 0) {
        NNS_SndStrmHandleRelease(handle);
    }
    e = &sStrmPlayer[idx];
    if (e->buf == 0) {
        return 0;
    }
    if (e->b0) {
        if (prio < e->prio) {
            return 0;
        }
        ForceStopStrm_sndarc_stream(e);
    }
    e->prio = prio;
    e->b0 = 1;
    e->handle = handle;
    *handle = e;
    return e;
}

#pragma thumb reset
