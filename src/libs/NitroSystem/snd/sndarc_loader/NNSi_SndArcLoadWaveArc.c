#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 fileId : 24;
    u32 flags : 8;
} UnkBankInfo_020c7b44;

UnkBankInfo_020c7b44 *NNS_SndArcGetWaveArcInfo(int idx);
void *LoadWaveArcTable(u32 fileId, void *heap, u32 b);
void *LoadWaveArc(u32 fileId, void *heap, u32 b);
void *NNS_SndArcGetFileAddress(u32 fileId);

int NNSi_SndArcLoadWaveArc(int idx, u32 flags, void *heap, u32 b, void **out) {
    UnkBankInfo_020c7b44 *info = NNS_SndArcGetWaveArcInfo(idx);
    void *data;
    if (info == NULL) {
        return 5;
    }
    if (flags & 4) {
        if (info->flags & 1) {
            data = LoadWaveArcTable(info->fileId, heap, b);
        } else {
            data = LoadWaveArc(info->fileId, heap, b);
        }
        if (data == NULL) {
            return 9;
        }
    } else {
        data = NNS_SndArcGetFileAddress(info->fileId);
    }
    if (out != NULL) {
        *out = data;
    }
    return 0;
}

#pragma thumb reset
