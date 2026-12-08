#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
} UnkStruct_02070d1c;

s32 func_020b53b4(void);
BOOL func_0206fac0(s32 mode);
s32 func_020b4fc0(UnkStruct_02070d1c *req, void (*cb)(void *));
void func_0206e780(void *ev);
void func_0206f268(s32 st);

u32 func_02070d1c(void) {
    UnkStruct_02070d1c req;
    s32 m = func_020b53b4();
    u8 *o = (u8 *)func_0206f1cc(0x10);
    s32 r;
    if (m == 1) {
        req.a = o[0xd0a];
        req.b = 0;
        req.c = 0;
        req.d = 0;
        func_0206fac0(0);
        r = func_020b4fc0(&req, func_0206e780);
        if (r == 1 || r >= 4) {
            func_0206f268(1);
            return 0x11;
        }
    } else {
        return 1;
    }
    return 2;
}

#pragma thumb reset
