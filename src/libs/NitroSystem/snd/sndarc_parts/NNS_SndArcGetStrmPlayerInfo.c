#include <nitro/types.h>

typedef struct {
    void *arc;
    u32 id;
} W44FileID;

typedef struct {
    u32 ofs;
    u32 size;
    void *data;
    u32 padc;
} W44FatEntry;

typedef struct {
    u8 pad0[8];
    u32 count;
    W44FatEntry entries[1];
} W44Fat;

typedef struct {
    u32 count;
    u32 ofs[1];
} W44OfsTable;

typedef struct {
    u8 pad0[8];
    u32 seqOfs;
    u32 bankOfs;
    u32 waveOfs;
    u32 playerOfs;
    u32 groupOfs;
    u32 player2Ofs;
    u32 strmOfs;
    u32 f24Ofs;
} W44Symb;

typedef struct {
    u8 pad0[0x10];
    u32 infoOfs;
    u8 pad14[4];
    u32 symbOfs;
    u8 pad1c[4];
    u32 fatOfs;
    u8 pad24[0xc];
    u32 opened;
    u8 file[0x48];
    W44FileID fileId;
    u32 f84;
    u32 f88;
    u32 f8c;
    W44Fat *fat;
    void *info;
    W44Symb *symb;
    u32 f9c;
} W44StrmFile;

extern W44StrmFile *sCurrent;

static inline void *W44_Ofs(const void *base, u32 ofs) {
    if (ofs == 0) {
        return NULL;
    }
    return (u8 *)base + ofs;
}

#pragma thumb on

const char *NNS_SndArcGetStrmPlayerInfo(int idx) {
    W44StrmFile *arc = sCurrent;
    W44OfsTable *tbl = (W44OfsTable *)W44_Ofs(arc->symb, arc->symb->strmOfs);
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
