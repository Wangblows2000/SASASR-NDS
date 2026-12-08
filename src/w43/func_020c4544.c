#include <nitro/types.h>

#pragma thumb on

typedef struct UnkPair_020c4544 {
    u16 code;
    u16 index;
} UnkPair_020c4544;

typedef struct UnkScan_020c4544 {
    u16 num;
    UnkPair_020c4544 pairs[1];
} UnkScan_020c4544;

typedef struct UnkCMap_020c4544 {
    u16 start;
    u16 end;
    u16 type;
    u16 pad6;
    u32 next;
    union {
        u16 table[1];
        UnkScan_020c4544 scan;
    };
} UnkCMap_020c4544;

u16 func_020c4544(const UnkCMap_020c4544 *m, u16 c) {
    u16 idx = 0xffff;
    switch (m->type) {
    case 0:
        idx = m->table[0] + (c - m->start);
        break;
    case 1:
        idx = m->table[c - m->start];
        break;
    case 2: {
        const UnkScan_020c4544 *scan = &m->scan;
        const UnkPair_020c4544 *lo = scan->pairs;
        const UnkPair_020c4544 *hi = &scan->pairs[scan->num - 1];
        while (lo <= hi) {
            const UnkPair_020c4544 *mid = lo + (hi - lo) / 2;
            if (mid->code < c) {
                lo = mid + 1;
            } else if (c < mid->code) {
                hi = mid - 1;
            } else {
                idx = mid->index;
                break;
            }
        }
        break;
    }
    }
    return idx;
}

#pragma thumb reset
