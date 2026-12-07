/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117844[];
s32 func_02043748();
s32 func_020d83fc();
s32 func_020d8410();

void func_020465a0(u8 *p0) {
    s32 t0 = *(u32 *)data_02117844;
    func_02043748((*(u32 *)data_02117844 + 0x3194), *(u32 *)((u8 *)p0 + 0x14));
    s32 t1 = *(u16 *)((u8 *)p0 + 0xa);
    if (t1 == 4) {
        s32 t2 = func_020d83fc(t1);
        s32 t3 = (*(u32 *)((u8 *)t0 + 0x3f08) - 0x1);
        *(u32 *)((u8 *)t0 + 0x3f08) = t3;
        func_020d8410(t2, 0x3f08, t3);
    }
}

#pragma thumb reset
