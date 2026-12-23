#include <nitro/types.h>
#include "base.h"

typedef struct NNSSndArcFileInfo NNSSndArcFileInfo;
typedef struct W44Fat_NNS_SndArcReadFile W44Fat_NNS_SndArcReadFile;
typedef struct W44FileID W44FileID;
typedef struct W44StrmFile_NNS_SndArcReadFile W44StrmFile_NNS_SndArcReadFile;
typedef struct W44Symb W44Symb;

struct NNSSndArcFileInfo {
    /* 000 */ u32 offset;  /* from the start of the archive */
    /* 004 */ u32 size;
    /* 008 */ void *mem;  /* address when loaded, else null */
    /* 00c */ u32 unk_c;  /* no access */
};

struct W44FileID {
    void *arc;
    u32 id;
};

struct W44Symb {
    u8 pad0[8];
    u32 seqOfs;
    u32 bankOfs;
    u32 waveOfs;
    u32 playerOfs;
    u32 groupOfs;
    u32 player2Ofs;
    u32 strmOfs;
    u32 f24Ofs;
};

struct W44Fat_NNS_SndArcReadFile {
    u8 pad0[8];
    u32 count;
    NNSSndArcFileInfo entries[1];
};

struct W44StrmFile_NNS_SndArcReadFile {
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
    W44Fat_NNS_SndArcReadFile *fat;
    void *info;
    W44Symb *symb;
    u32 f9c;
};

extern W44StrmFile_NNS_SndArcReadFile *sCurrent;

#pragma thumb on

BOOL FS_SeekFile(void *file, s32 ofs, u32 origin);
int FS_ReadFile(void *file, void *dst, s32 len);

int NNS_SndArcReadFile(u32 idx, u8 *dst, int size, u32 ofs) {
    W44StrmFile_NNS_SndArcReadFile *arc = sCurrent;
    NNSSndArcFileInfo *e;
    int chunk;
    int total;
    if (idx >= arc->fat->count) {
        return -1;
    }
    e = &arc->fat->entries[idx];
    chunk = arc->f9c;
    if (chunk == 0) {
        chunk = size;
    }
    for (total = 0; total < size;) {
        int n = size - total;
        int r;
        if (n > chunk) {
            n = chunk;
        }
        if (n > e->size - ofs) {
            n = e->size - ofs;
        }
        if (n == 0) {
            break;
        }
        if (!FS_SeekFile(arc->file, e->offset + ofs, 0)) {
            return -1;
        }
        r = FS_ReadFile(arc->file, dst, n);
        if (r < 0) {
            return r;
        }
        total += r;
        ofs += r;
        dst += r;
    }
    return total;
}

#pragma thumb reset
