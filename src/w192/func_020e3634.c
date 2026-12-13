#include <nitro/types.h>

typedef struct {
    const u8 *p;
    s32 eof;
} UnkSrc_020e3634;

#pragma thumb on
int func_020e3634(UnkSrc_020e3634 *src, int c, int action) {
    u8 ch;

    switch (action) {
    case 0:
        ch = *src->p;
        if (ch == 0) {
            src->eof = 1;
            return -1;
        }
        src->p++;
        return ch;
    case 1:
        if (src->eof == 0) {
            src->p--;
        } else {
            src->eof = 0;
        }
        return c;
    case 2:
        return src->eof;
    }
    return 0;
}
#pragma thumb reset
