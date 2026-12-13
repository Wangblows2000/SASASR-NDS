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

BOOL func_020cb444(void *file, s32 ofs, s32 origin);
s32 func_020cb45c(void *file, void *buf, s32 size);
void *func_020c794c(void *heap, u32 size, void (*cb)(void *), void *arg, u32 a);
void func_020c7868(void *arg);
void func_020c7870(void *arg);
void func_020c7878(void *arg);

#pragma thumb on
BOOL func_020c7328(UnkArc_020c7328 *arc, void *heap, BOOL loadSymb)
{
    s32 n;
    if (!func_020cb444(arc->file, 0, 0)) {
        return FALSE;
    }
    if (func_020cb45c(arc->file, arc, 0x30) != 0x30) {
        return FALSE;
    }
    if (heap != NULL) {
        arc->fat = func_020c794c(heap, arc->fatSize, func_020c7868, arc, 0);
        if (arc->fat == NULL) {
            return FALSE;
        }
        if (!func_020cb444(arc->file, arc->fatOfs, 0)) {
            return FALSE;
        }
        n = func_020cb45c(arc->file, arc->fat, arc->fatSize);
        if (n != arc->fatSize) {
            return FALSE;
        }
        arc->info = func_020c794c(heap, arc->infoSize, func_020c7870, arc, 0);
        if (arc->info == NULL) {
            return FALSE;
        }
        if (!func_020cb444(arc->file, arc->infoOfs, 0)) {
            return FALSE;
        }
        n = func_020cb45c(arc->file, arc->info, arc->infoSize);
        if (n != arc->infoSize) {
            return FALSE;
        }
        if (loadSymb && arc->symbSize != 0) {
            arc->symb = func_020c794c(heap, arc->symbSize, func_020c7878, arc, 0);
            if (arc->symb == NULL) {
                return FALSE;
            }
            if (!func_020cb444(arc->file, arc->symbOfs, 0)) {
                return FALSE;
            }
            n = func_020cb45c(arc->file, arc->symb, arc->symbSize);
        if (n != arc->symbSize) {
                return FALSE;
            }
        }
    }
    return TRUE;
}
#pragma thumb reset
