#include <nitro/types.h>

#pragma thumb on

extern u8 *data_027e006c;
extern u8 *data_027e0074[];
BOOL func_0202c57c(u8 *);
void func_02031f28(u8 *);
void func_02029940(u8 *, s32);
void func_0202b428(u8 *, s32, s32);

void func_02023c84(void) {
    s32 pass;
    u8 flags[4];
    s32 cnt;
    u32 maxv;
    u8 *e;
    s32 i;

    for (pass = 0; pass < 2; pass++) {
        cnt = 0;
        maxv = 0;
        for (i = 0; i < *(s32 *)(data_027e006c + 0x774); i++) {
            e = data_027e0074[i];
            if (pass == 0) {
                flags[i] = (e[0xacc] == 0 && !func_0202c57c(e)) ? TRUE : FALSE;
            } else {
                u8 *f = &flags[i];
                *f = e[0xacc] == 0 ? TRUE : FALSE;
            }
            if (flags[i]) {
                cnt++;
            } else if (e[0xacc] != 0 && maxv < *(u32 *)(e + 0xaa8)) {
                maxv = *(u32 *)(e + 0xaa8);
            }
        }
        func_02031f28(data_027e006c);
        if (cnt > 0) {
            for (i = 0; i < *(s32 *)(data_027e006c + 0x774); i++) {
                e = data_027e0074[i];
                if (flags[i]) {
                    func_02029940(e, maxv + *(s32 *)(e + 0xb58) * 100 - *(s32 *)(e + 0xaa8));
                    func_0202b428(e, 0, 1);
                }
            }
        }
    }
}

#pragma thumb reset
