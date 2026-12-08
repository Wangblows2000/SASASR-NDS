#include <nitro/types.h>
BOOL func_02068184(const s32 *m) {
    if (m[0] == 0x1000 && m[1] == 0 && m[3] == 0 && m[4] == 0x1000) {
        return TRUE;
    }
    return FALSE;
}
