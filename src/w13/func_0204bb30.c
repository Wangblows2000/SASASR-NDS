#include <nitro/types.h>
#pragma thumb on
typedef struct { const char *f0; } UnkArgs_0204bb30;
typedef struct { u8 pad[0xc]; UnkArgs_0204bb30 *fc; } UnkMsg_0204bb30;
extern u8 *data_027e0064;
extern char data_0210844c[];
u32 func_0205603c(const char *);
void func_0205e1e8(u32, u32);
void func_0205e118(u32, s32, s32);
void func_0204bb30(void *o, UnkMsg_0204bb30 *m) {
    u32 h;
    u32 r;
    u8 v;
    h = func_0205603c(m->fc->f0);
    r = func_0205603c(data_0210844c);
    if (h == r) {
        v = data_027e0064[0x11e];
        func_0205e1e8(r, v == 0 ? 10000 : (u16)((10 - v) * 300));
    }
    func_0205e118(h, 0, 0);
}
#pragma thumb reset
