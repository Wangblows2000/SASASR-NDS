#include <nitro/types.h>

typedef struct {
    u32 fileId;
    u16 waveArc[4];
} UnkBankInfo_020c7a6c;

typedef struct {
    u32 fileId : 24;
    u32 flags : 8;
} UnkWaveInfo_020c7a6c;

UnkBankInfo_020c7a6c *func_020c7590(s32 no);
void *func_020c7c48(u32 fileId, void *heap, s32 a);
void *func_020c7804(u32 fileId);
UnkWaveInfo_020c7a6c *func_020c75dc(s32 no);
s32 func_020c7b44(s32 no, u32 flags, void *heap, s32 a, void **pWave);
BOOL func_020c7efc(void *wave, void *bank, s32 idx, u32 fileId, void *heap);
void func_020d98e4(void *bank, s32 idx, void *wave);

#pragma thumb on
s32 func_020c7a6c(s32 no, u32 flags, void *heap, s32 a, void **pOut)
{
    UnkBankInfo_020c7a6c *info;
    void *bank;
    s32 i;

    info = func_020c7590(no);
    if (info == NULL) {
        return 4;
    }
    if (flags & 2) {
        bank = func_020c7c48(info->fileId, heap, a);
        if (bank == NULL) {
            return 8;
        }
    } else {
        bank = func_020c7804(info->fileId);
    }
    for (i = 0; i < 4; i++) {
        UnkWaveInfo_020c7a6c *wi;
        void *wave;
        s32 ret;
        if (info->waveArc[i] == 0xffff) {
            continue;
        }
        wi = func_020c75dc(info->waveArc[i]);
        if (wi == NULL) {
            return 5;
        }
        ret = func_020c7b44(info->waveArc[i], flags, heap, a, &wave);
        if (ret != 0) {
            return ret;
        }
        if ((wi->flags & 1) && (flags & 4)) {
            if (!func_020c7efc(wave, bank, i, wi->fileId, heap)) {
                return 9;
            }
        }
        if (bank != NULL && wave != NULL) {
            func_020d98e4(bank, i, wave);
        }
    }
    if (pOut != NULL) {
        *pOut = bank;
    }
    return 0;
}
#pragma thumb reset
