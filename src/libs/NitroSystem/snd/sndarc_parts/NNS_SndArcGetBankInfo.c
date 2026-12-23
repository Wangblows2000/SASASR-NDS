#include <nitro/types.h>
#include "libs/NitroSystem/snd/sndarc.h"

static inline void *W44_Ofs(const void *base, u32 ofs) {
    if (ofs == 0) {
        return NULL;
    }
    return (u8 *)base + ofs;
}

#pragma thumb on

const char *NNS_SndArcGetBankInfo(int idx) {
    W44StrmFile_NNS_SndArcGetBankInfo *arc = sCurrent;
    W44OfsTable *tbl = (W44OfsTable *)W44_Ofs(arc->symb, arc->symb->waveOfs);
    if (tbl == NULL) {
        return NULL;
    }
    if (idx < 0) {
        return NULL;
    }
    if (idx >= tbl->count) {
        return NULL;
    }
    return (const char *)W44_Ofs(arc->symb, tbl->ofs[idx]);
}

#pragma thumb reset
