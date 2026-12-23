#include <nitro/types.h>

typedef struct {
    u32 start;
    u32 size;
    u32 data;
} UnkStruct_020e96e0;

#pragma thumb on
UnkStruct_020e96e0 *Exception_FindIndexEntry(UnkStruct_020e96e0 *tab, int count, u32 addr) {
    int lo = 0;
    int hi = count - 1;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        UnkStruct_020e96e0 *e = &tab[mid];
        if (addr < e->start) {
            hi = mid - 1;
        } else if (addr <= e->start + (e->size & ~1)) {
            return e;
        } else {
            lo = mid + 1;
        }
    }
    return NULL;
}
#pragma thumb reset
