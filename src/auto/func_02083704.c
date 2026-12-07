/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0207e150();
extern u8 data_02120304[];
void func_02083764();
s32 func_0207f11c();
s32 func_02089e50();
void func_02083a50();
void func_0208388c();

void func_02083704(void) {
    s32 t0 = func_0207e150();
    if (t0 == 0) {
        s32 t1 = *(u8 *)((u8 *)*(u32 *)data_02120304 + 0x15);
        if (t1 == 0) {
            func_0207f11c((u32)func_02083764);
            return;
        }
        if (t1 == 2) {
            func_02089e50(6, 3, 1, -1, 0);
            func_0207f11c((u32)func_02083a50);
            return;
        }
        func_02089e50(0x47, 2, 1, -1, 0);
        func_0207f11c((u32)func_0208388c);
    }
}

#pragma thumb reset
