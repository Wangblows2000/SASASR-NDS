#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v[3]; } UnkStruct_020fdd18;
extern const UnkStruct_020fdd18 data_020fdd18;
s32 func_0208cc0c(s32 a);
void func_0207f15c(u32 *a, u32 *b);
void func_02089e50(u32 a, s32 b, s32 c, s32 d, s32 e);
void func_0207f11c(u32 fn);
void func_02087800(void);

void func_020877a8(void) {
    UnkStruct_020fdd18 tab = data_020fdd18;
    u32 v;
    if (func_0208cc0c(1) == 0 && func_0208cc0c(0) == 0) {
        func_0207f15c(NULL, &v);
        func_02089e50(tab.v[v], 1, 1, -1, 0);
        func_0207f11c((u32)func_02087800);
    }
}

#pragma thumb reset
