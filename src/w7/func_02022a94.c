#include <nitro/types.h>
#pragma thumb on
extern u8 data_02105434[];
extern void *data_02114600;
void func_0200ccac(void *, void *);
void func_0200d284(void *);
void func_020ea574(void *, s32, s32, void (*)(void *));
void func_02038344(void *);
u8 *func_02022a94(u8 *p) {
    *(u32 *)p = (u32)data_02105434;
    if (data_02114600 != NULL) {
        s32 n = *(s32 *)(p + 0xc);
        s32 i;
        if (n > 3) n = 3;
        for (i = 0; i < n; i++) {
            func_0200ccac(data_02114600, p + 0x220 + i * 0x14);
        }
    }
    func_020ea574(p + 0x220, 3, 0x14, func_0200d284);
    func_02038344(p);
    return p;
}
#pragma thumb reset
