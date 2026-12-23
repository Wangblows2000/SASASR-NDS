#include <nitro/types.h>
#include <w46/strm.h>

#pragma thumb on

extern u8 data_021288b8[];
extern u8 *sState_sndarc_stream[];
void OS_LockMutex(void *m);
void OS_UnlockMutex(void *m);
void ForceStopStrm_sndarc_stream(UnkStrm_02127200 *e);
void NNS_SndStrmFreeChannel(UnkStrm_02127200 *e);

void ArcStrm_BufferDisposeCallback(void *buf, u32 a, UnkStrm_02127200 *e) {
    if (buf == e->buf) {
        OS_LockMutex(data_021288b8);
        if (sState_sndarc_stream[1] != 0) {
            OS_LockMutex(sState_sndarc_stream[1] + 0x10c8);
        }
        ForceStopStrm_sndarc_stream(e);
        e->buf = 0;
        e->size = 0;
        e->len = 0;
        if (e->n128 > 0) {
            NNS_SndStrmFreeChannel(e);
            e->n128 = 0;
        }
        OS_UnlockMutex(data_021288b8);
        if (sState_sndarc_stream[1] != 0) {
            OS_UnlockMutex(sState_sndarc_stream[1] + 0x10c8);
        }
    }
}

#pragma thumb reset
