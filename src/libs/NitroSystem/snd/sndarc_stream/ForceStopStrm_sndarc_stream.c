#include <nitro/types.h>
#include <w46/strm.h>

#pragma thumb on

extern u8 data_021288b8[];
extern u8 *sState_sndarc_stream[];
void OS_LockMutex(void *m);
void OS_UnlockMutex(void *m);
void NNS_SndStrmStop(UnkStrm_02127200 *e);
void ShutdownPlayer_sndarc_stream(UnkStrm_02127200 *e);

void ForceStopStrm_sndarc_stream(UnkStrm_02127200 *e) {
    OS_LockMutex(data_021288b8);
    if (sState_sndarc_stream[1] != 0) {
        OS_LockMutex(sState_sndarc_stream[1] + 0x10c8);
    }
    if (e->b1) {
        NNS_SndStrmStop(e);
    }
    if (e->b0) {
        e->cb(e);
    }
    ShutdownPlayer_sndarc_stream(e);
    OS_UnlockMutex(data_021288b8);
    if (sState_sndarc_stream[1] != 0) {
        OS_UnlockMutex(sState_sndarc_stream[1] + 0x10c8);
    }
}

#pragma thumb reset
