#ifndef W44_SNDFILE_H
#define W44_SNDFILE_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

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

BOOL FS_ConvertPathToFileID(W44FileID *id, const char *path);
void FS_InitFile(void *file);
BOOL FS_OpenFileFast(void *file, W44FileID id);
BOOL FS_OpenFileEx(void *file, const char *path, u32 mode);
BOOL SndArc_ReadHeaders(W44StrmFile *p, u32 a, u32 b);

#ifdef __cplusplus
}
#endif

#endif
