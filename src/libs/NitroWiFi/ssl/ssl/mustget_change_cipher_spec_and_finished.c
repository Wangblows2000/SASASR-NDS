/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 parse_record();

s32 mustget_change_cipher_spec_and_finished(s32 p0) {
    s32 t0 = parse_record();
    if (t0 != 7) {
        return 1;
    }
    s32 t1 = parse_record(p0);
    if (t1 != 6) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
