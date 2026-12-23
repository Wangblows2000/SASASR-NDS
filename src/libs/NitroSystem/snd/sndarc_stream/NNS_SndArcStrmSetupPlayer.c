#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x12c];
    u8 len;
    u8 pad12d;
    u8 name[6];
    void *buf;
    u32 size;
    u8 pad13c[0x17c - 0x13c];
} UnkStruct_02127200;

extern UnkStruct_02127200 sStrmPlayer[];
const u8 *NNS_SndArcGetStrmPlayerInfo(int idx);
void *NNS_SndHeapAlloc(void *h, u32 size, void (*cb)(void *, u32, u32, u32), u32 arg0, u32 arg1);
void ForceStopStrm_sndarc_stream(UnkStruct_02127200 *e);
void ArcStrm_BufferDisposeCallback(void *, u32, u32, u32);

BOOL NNS_SndArcStrmSetupPlayer(void *heap) {
    int i;
    for (i = 0; i < 4; i++) {
        UnkStruct_02127200 *e = &sStrmPlayer[i];
        const u8 *s = NNS_SndArcGetStrmPlayerInfo(i);
        if (s != 0) {
            int j;
            e->len = s[0];
            for (j = 0; j < s[0]; j++) {
                e->name[j] = s[1 + j];
            }
            if (heap != 0) {
                u32 size = e->len << 11;
                void *buf = NNS_SndHeapAlloc(heap, size, ArcStrm_BufferDisposeCallback, (u32)e, 0);
                if (buf == 0) {
                    return FALSE;
                }
                ForceStopStrm_sndarc_stream(e);
                e->buf = buf;
                e->size = size;
            }
        }
    }
    return TRUE;
}

#pragma thumb reset
