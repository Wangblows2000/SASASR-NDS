#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 _0;
    u32 _4_0 : 7;
    u32 kind : 3;
    u32 orient : 2;
    u32 _4_c : 20;
} UnkFile_020e49b8;

int func_020e49b8(UnkFile_020e49b8 *f, int mode) {
    if (f == 0 || f->kind == 0) {
        return 0;
    }
    int r;
    switch (f->orient) {
    case 0:
        if (mode > 0) {
            f->orient = 2;
        } else if (mode < 0) {
            f->orient = 1;
        }
        r = mode;
        break;
    case 2:
        r = 1;
        break;
    case 1:
        r = -1;
        break;
    }
    return r;
}

#pragma thumb reset
