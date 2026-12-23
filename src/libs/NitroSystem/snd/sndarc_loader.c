#include <nitro/types.h>
#include "libs/NitroSystem/snd/sndarc_loader.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/snd/snd_bank.h"
#include "libs/NitroSystem/snd/snd_heap.h"
#include "libs/NitroSystem/snd/sndarc.h"

typedef struct UnkBankInfo_020c7a6c UnkBankInfo_020c7a6c;
typedef struct UnkSeqInfo_020c7a1c UnkSeqInfo_020c7a1c;

struct UnkBankInfo_020c7a6c {
    u32 fileId;
    u16 waveArc[4];
};

struct UnkSeqInfo_020c7a1c {
    u32 fileId;
    u16 bank;
};

#pragma thumb on

s32 NNS_SndArcLoadSeq(s32 p0, s32 p1) {
    s32 t0 = NNSi_SndArcLoadSeq(p0, 0xff, (void *)p1, 1, 0);
    s32 v1 = 1;
    if (t0 != 0) {
        v1 = 0;
    }
    return v1;
}

int NNSi_SndArcLoadSeq(int idx, u32 flags, void *heap, u32 b, void **out) {
    UnkSeqInfo_020c7a1c *info = (UnkSeqInfo_020c7a1c *)NNS_SndArcGetSeqInfo(idx);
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
        data = (void *)LoadSeq(info->fileId, (s32)heap, b);
        if (data == NULL) {
            return 6;
        }
    } else {
        data = (void *)NNS_SndArcGetFileAddress(info->fileId);
    }
    if (out != NULL) {
        *out = data;
    }
    return 0;
}

s32 NNSi_SndArcLoadBank(s32 no, u32 flags, void *heap, s32 a, void **pOut)
{
    UnkBankInfo_020c7a6c *info;
    void *bank;
    s32 i;

    info = (UnkBankInfo_020c7a6c *)NNS_SndArcGetBankInfo(no);
    if (info == NULL) {
        return 4;
    }
    if (flags & 2) {
        bank = (void *)LoadBank(info->fileId, (s32)heap, a);
        if (bank == NULL) {
            return 8;
        }
    } else {
        bank = (void *)NNS_SndArcGetFileAddress(info->fileId);
    }
    for (i = 0; i < 4; i++) {
        NNSSndArcWaveArcInfo *wi;
        void *wave;
        s32 ret;
        if (info->waveArc[i] == 0xffff) {
            continue;
        }
        wi = (NNSSndArcWaveArcInfo *)NNS_SndArcGetWaveArcInfo(info->waveArc[i]);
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

int NNSi_SndArcLoadWaveArc(int idx, u32 flags, void *heap, u32 b, void **out) {
    NNSSndArcWaveArcInfo *info = (NNSSndArcWaveArcInfo *)NNS_SndArcGetWaveArcInfo(idx);
    void *data;
    if (info == NULL) {
        return 5;
    }
    if (flags & 4) {
        if (info->flags & 1) {
            data = LoadWaveArcTable(info->fileId, heap, b);
        } else {
            data = (void *)LoadWaveArc(info->fileId, (s32)heap, b);
        }
        if (data == NULL) {
            return 9;
        }
    } else {
        data = (void *)NNS_SndArcGetFileAddress(info->fileId);
    }
    if (out != NULL) {
        *out = data;
    }
    return 0;
}

void *NNSi_SndArcLoadFile(u32 idx, void (*cb)(void *, u32, u32, u32), u32 arg0, u32 arg1, void *heap) {
    u32 size = NNS_SndArcGetFileSize(idx);
    void *p;
    if (size == 0) {
        return NULL;
    }
    if (heap == NULL) {
        return NULL;
    }
    p = NNS_SndHeapAlloc(heap, size + 0x20, cb, arg0, arg1);
    if (p == NULL) {
        return NULL;
    }
    if (NNS_SndArcReadFile(idx, p, size, 0) != size) {
        return NULL;
    }
    DC_StoreRange(p, size);
    return p;
}

s32 LoadSeq(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)())NNS_SndArcGetFileAddress)();
    s32 v1 = t0;
    if (t0 == 0) {
        s32 v2;
        if ((s32)p2 != 0) {
            s32 t3 = NNS_SndArcGetCurrent();
            v2 = t3;
        } else {
            v2 = 0;
        }
        s32 t4 = (s32)NNSi_SndArcLoadFile(p0, (u32)SeqDisposeCallback, v2, p0, (void *)p1);
        if ((s32)p2 != 0) {
            if (t4 != 0) {
                NNS_SndArcSetFileAddress(p0, t4);
            }
        }
        v1 = t4;
    }
    return v1;
}

s32 LoadBank(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)())NNS_SndArcGetFileAddress)();
    s32 v1 = t0;
    if (t0 == 0) {
        s32 v2;
        if ((s32)p2 != 0) {
            s32 t3 = NNS_SndArcGetCurrent();
            v2 = t3;
        } else {
            v2 = 0;
        }
        s32 t4 = (s32)NNSi_SndArcLoadFile(p0, (u32)BankDisposeCallback, v2, p0, (void *)p1);
        if ((s32)p2 != 0) {
            if (t4 != 0) {
                NNS_SndArcSetFileAddress(p0, t4);
            }
        }
        v1 = t4;
    }
    return v1;
}

s32 LoadWaveArc(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)())NNS_SndArcGetFileAddress)();
    s32 v1 = t0;
    if (t0 == 0) {
        s32 v2;
        if ((s32)p2 != 0) {
            s32 t3 = NNS_SndArcGetCurrent();
            v2 = t3;
        } else {
            v2 = 0;
        }
        s32 t4 = (s32)NNSi_SndArcLoadFile(p0, (u32)WaveArcDisposeCallback, v2, p0, (void *)p1);
        if ((s32)p2 != 0) {
            if (t4 != 0) {
                NNS_SndArcSetFileAddress(p0, t4);
            }
        }
        v1 = t4;
    }
    return v1;
}

#pragma thumb reset

