#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[0xa];
    u8 tab[1][0x1e];
} UnkStruct_0208ac84;

extern UnkStruct_0208ac84 *data_0212037c;

void *func_0208ac84(int aid) {
    UnkStruct_0208ac84 *p = data_0212037c;
    if (p->f2 & (1 << aid)) {
        return p->tab[aid - 1];
    }
    return 0;
}

#pragma thumb reset
