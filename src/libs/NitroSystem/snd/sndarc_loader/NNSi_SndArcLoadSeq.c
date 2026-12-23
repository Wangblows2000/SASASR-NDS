#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 fileId;
    u16 bank;
} UnkSeqInfo_020c7a1c;

UnkSeqInfo_020c7a1c *NNS_SndArcGetSeqInfo(int idx);
int NNSi_SndArcLoadBank(u32 bank, u32 flags, void *heap, u32 b, u32 c);
void *LoadSeq(u32 fileId, void *heap, u32 b);
void *NNS_SndArcGetFileAddress(u32 fileId);

int NNSi_SndArcLoadSeq(int idx, u32 flags, void *heap, u32 b, void **out) {
    UnkSeqInfo_020c7a1c *info = NNS_SndArcGetSeqInfo(idx);
    int ret;
    void *data;
    if (info == NULL) {
        return 2;
    }
    ret = NNSi_SndArcLoadBank(info->bank, flags, heap, b, 0);
    if (ret != 0) {
        return ret;
    }
    if (flags & 1) {
        data = LoadSeq(info->fileId, heap, b);
        if (data == NULL) {
            return 6;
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
