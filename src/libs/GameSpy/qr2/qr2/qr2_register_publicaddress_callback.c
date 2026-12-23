/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02112994[];
s32 gsDebugFormat();
extern u8 current_rec[];

void qr2_register_publicaddress_callback(s32 p0, s32 p1) {
    gsDebugFormat(3, 4, 0x40, data_02112994);
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)current_rec;
    }
    *(u32 *)(v0 + 0xa8) = p1;
}

#pragma thumb reset
