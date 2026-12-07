#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u8 f10[8]; } UnkEnt_0204b314;
typedef struct { u8 pad[0xc]; u32 n; } UnkCnt_0204b314;
extern UnkCnt_0204b314 data_02118480;
extern UnkEnt_0204b314 data_021184f0[];
void func_0206c61c(void *, void *);
BOOL func_0204b314(u32 a, u32 b, u32 c, void *v, u32 e) {
    data_021184f0[data_02118480.n].f0 = e;
    data_021184f0[data_02118480.n].f4 = a;
    data_021184f0[data_02118480.n].f8 = b;
    data_021184f0[data_02118480.n].fc = c;
    func_0206c61c(data_021184f0[data_02118480.n].f10, v);
    data_02118480.n++;
    return TRUE;
}
#pragma thumb reset
