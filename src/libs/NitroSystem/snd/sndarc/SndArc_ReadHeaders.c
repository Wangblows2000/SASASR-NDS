#include <nitro/types.h>

typedef struct {
    u8 pad0[0x10];
    u32 symbOfs;
    s32 symbSize;
    u32 fatOfs;
    s32 fatSize;
    u32 infoOfs;
    s32 infoSize;
    u8 pad28[0xc];
    u8 file[0x5c];
    void *info;
    void *symb;
    void *fat;
} UnkArc_020c7328;

BOOL FS_SeekFile(void *file, s32 ofs, s32 origin);
s32 FS_ReadFile(void *file, void *buf, s32 size);
void *NNS_SndHeapAlloc(void *heap, u32 size, void (*cb)(void *), void *arg, u32 a);
void InfoDisposeCallback(void *arg);
void FatDisposeCallback(void *arg);
void SymbolDisposeCallback(void *arg);

#pragma thumb on
BOOL SndArc_ReadHeaders(UnkArc_020c7328 *arc, void *heap, BOOL loadSymb)
{
    s32 n;
    if (!FS_SeekFile(arc->file, 0, 0)) {
        return FALSE;
    }
    if (FS_ReadFile(arc->file, arc, 0x30) != 0x30) {
        return FALSE;
    }
    if (heap != NULL) {
        arc->fat = NNS_SndHeapAlloc(heap, arc->fatSize, InfoDisposeCallback, arc, 0);
        if (arc->fat == NULL) {
            return FALSE;
        }
        if (!FS_SeekFile(arc->file, arc->fatOfs, 0)) {
            return FALSE;
        }
        n = FS_ReadFile(arc->file, arc->fat, arc->fatSize);
        if (n != arc->fatSize) {
            return FALSE;
        }
        arc->info = NNS_SndHeapAlloc(heap, arc->infoSize, FatDisposeCallback, arc, 0);
        if (arc->info == NULL) {
            return FALSE;
        }
        if (!FS_SeekFile(arc->file, arc->infoOfs, 0)) {
            return FALSE;
        }
        n = FS_ReadFile(arc->file, arc->info, arc->infoSize);
        if (n != arc->infoSize) {
            return FALSE;
        }
        if (loadSymb && arc->symbSize != 0) {
            arc->symb = NNS_SndHeapAlloc(heap, arc->symbSize, SymbolDisposeCallback, arc, 0);
            if (arc->symb == NULL) {
                return FALSE;
            }
            if (!FS_SeekFile(arc->file, arc->symbOfs, 0)) {
                return FALSE;
            }
            n = FS_ReadFile(arc->file, arc->symb, arc->symbSize);
        if (n != arc->symbSize) {
                return FALSE;
            }
        }
    }
    return TRUE;
}
#pragma thumb reset
