#include <nitro/types.h>
#pragma thumb on
extern u8 *data_027e006c;
extern u8 *data_027e0074[];
extern void *data_027e018c;
s32 func_0202c57c(u8 *);
void *func_02043154(void *);
u32 func_02042834(void *);
void func_02029940(u8 *, u32);
void func_0202b428(u8 *, s32, s32);
void func_02024024(void) {
    s32 i;
    for (i = 0; i < *(s32 *)(data_027e006c + 0x774); i++) {
        u8 *e = data_027e0074[i];
        if (e != NULL && func_0202c57c(e) && e[0xace] == 0) {
            u32 t = *(volatile u32 *)0x02fffc3c;
            t -= func_02042834(func_02043154(data_027e018c));
            func_02029940(e, t - *(u32 *)(e + 0xaa8));
            func_0202b428(e, 1, 1);
            e[0x810] = 0;
            e[0xace] = 1;
        }
    }
}
#pragma thumb reset
