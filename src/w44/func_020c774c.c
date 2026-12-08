#include <nitro/types.h>
#include <w44/sndfile.h>

#pragma thumb on

BOOL func_020cb444(void *file, s32 ofs, u32 origin);
int func_020cb45c(void *file, void *dst, s32 len);

int func_020c774c(u32 idx, u8 *dst, int size, u32 ofs) {
    W44StrmFile *arc = data_02126df4;
    W44FatEntry *e;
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
        if (!func_020cb444(arc->file, e->ofs + ofs, 0)) {
            return -1;
        }
        r = func_020cb45c(arc->file, dst, n);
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
