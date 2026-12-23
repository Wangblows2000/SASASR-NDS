#include <nitro/types.h>
#include "libs/MSL/common/wchar_io.h"

#pragma thumb on

int fwide(UnkFile_020e49b8 *f, int mode) {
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
