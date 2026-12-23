#include <nitro/types.h>

typedef struct {
    u32 fileId;
    u16 waveArc[4];
} UnkBankInfo_020c7a6c;

typedef struct {
    u32 fileId : 24;
    u32 flags : 8;
} UnkWaveInfo_020c7a6c;

UnkBankInfo_020c7a6c *NNS_SndArcGetBankInfo(s32 no);
void *LoadBank(u32 fileId, void *heap, s32 a);
void *NNS_SndArcGetFileAddress(u32 fileId);
UnkWaveInfo_020c7a6c *NNS_SndArcGetWaveArcInfo(s32 no);
s32 NNSi_SndArcLoadWaveArc(s32 no, u32 flags, void *heap, s32 a, void **pWave);
BOOL LoadSingleWaves(void *wave, void *bank, s32 idx, u32 fileId, void *heap);
void SND_AssignWaveArc(void *bank, s32 idx, void *wave);

#pragma thumb on
s32 NNSi_SndArcLoadBank(s32 no, u32 flags, void *heap, s32 a, void **pOut)
{
    UnkBankInfo_020c7a6c *info;
    void *bank;
    s32 i;

    info = NNS_SndArcGetBankInfo(no);
    if (info == NULL) {
        return 4;
    }
    if (flags & 2) {
        bank = LoadBank(info->fileId, heap, a);
        if (bank == NULL) {
            return 8;
        }
    } else {
        bank = NNS_SndArcGetFileAddress(info->fileId);
    }
    for (i = 0; i < 4; i++) {
        UnkWaveInfo_020c7a6c *wi;
        void *wave;
        s32 ret;
        if (info->waveArc[i] == 0xffff) {
            continue;
        }
        wi = NNS_SndArcGetWaveArcInfo(info->waveArc[i]);
        if (wi == NULL) {
            return 5;
        }
        ret = NNSi_SndArcLoadWaveArc(info->waveArc[i], flags, heap, a, &wave);
        if (ret != 0) {
            return ret;
        }
        if ((wi->flags & 1) && (flags & 4)) {
            if (!LoadSingleWaves(wave, bank, i, wi->fileId, heap)) {
                return 9;
            }
        }
        if (bank != NULL && wave != NULL) {
            SND_AssignWaveArc(bank, i, wave);
        }
    }
    if (pOut != NULL) {
        *pOut = bank;
    }
    return 0;
}
#pragma thumb reset
