/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_GetMemory();
s32 DWC_Netcheck_GetError();
s32 DWCi_AC_ToPublicApType();
s32 DWC_Netcheck_GetReturnCode();
s32 DWC_Netcheck_Destroy();
extern u8 CPSNoIpReason[];

s32 DWCi_AC_WaitForNetcheck(s32 p0) {
    s32 t0 = DWCi_AC_GetMemory(1);
    s32 t1 = DWC_Netcheck_GetError();
    if (t1 != 0) {
        s32 t2 = DWCi_AC_ToPublicApType(*(u8 *)((u8 *)p0 + 0xd0d));
        s32 t3 = *(u8 *)((u8 *)t0 + 0x15);
        if (t3 == t2) {
            s32 t4 = DWC_Netcheck_GetReturnCode(t2, t3);
            *(u32 *)((u8 *)t0 + 0x10) = t4;
        }
        DWC_Netcheck_Destroy();
        if (t1 != 0xb) {
            *(u8 *)((u8 *)((s32)p0 + (*(u8 *)((u8 *)p0 + 0xd13) << 2)) + 0x444) = 1;
            s32 t5 = *(u8 *)((u8 *)t0 + 0xb);
            if (*(u32 *)CPSNoIpReason == 4) {
                *(u8 *)((u8 *)t0 + 0xb) = (0x10 | (t5 & ~0xf0));
            } else {
                *(u8 *)((u8 *)t0 + 0xb) = (t5 & ~0xf0);
            }
            return 0xb;
        }
        return 0xf;
    }
    return 0xe;
}

#pragma thumb reset
