#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x16];
    u8 mac[6];
    u16 val;
} UnkEntry_0208aca8;

typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[0xa];
    UnkEntry_0208aca8 tab[1];
} UnkStruct_0208aca8;

extern UnkStruct_0208aca8 *sWork_mov_mbp;

static inline BOOL MacEq(const u8 *a, const u8 *b) {
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3] && a[4] == b[4] && a[5] == b[5];
}

u16 DWCi_MOV_MBP_GetPlayerNo(const u8 *mac) {
    UnkStruct_0208aca8 *p = sWork_mov_mbp;
    u16 bitmap = p->f2;
    u16 i;
    for (i = 1; i < 2; i++) {
        if ((1 << i) & bitmap) {
            int n = i - 1;
            const u8 *m = p->tab[n].mac;
            if (mac[0] == m[0] && mac[1] == m[1] &&
                mac[2] == m[2] && mac[3] == m[3] &&
                mac[4] == m[4] && mac[5] == m[5]) {
                return p->tab[n].val;
            }
        }
    }
    return 0;
}

#pragma thumb reset
