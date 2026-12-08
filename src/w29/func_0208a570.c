#include <nitro/types.h>
#include <w29/mb37c.h>

#pragma thumb on

typedef struct {
    u8 lo : 4;
    u8 hi : 4;
    u8 len;
    u16 name[10];
} UnkGame_w29;

void func_020d5208(const void *src, void *dst, u32 n);
s32 func_020d3db8(void *a, UnkGame_w29 *g, s32 b, s32 c, s32 d);
void func_020d86f4(void);
void func_020d3f58(s32 a, s32 b);
void func_020d128c(void (*cb)(void *));
void func_0208abb4(s32 a);
void func_0208a9c0(void *arg);

void func_0208a570(s32 a, s32 b) {
    UnkGame_w29 g;
    u8 *owner = (u8 *)0x02fffc80;
    g.lo = 1;
    g.len = owner[0x1a];
    func_020d5208(owner + 6, g.name, 0x14);
    g.hi = 0;
    {
        UnkStruct_0212037c z = {0, 0, 0, 0, 0, 0, 0};
        *data_0212037c = z;
    }
    *(void **)((u8 *)data_0212037c + 0x1b140) = (u8 *)data_0212037c + 0x10040;
    if (func_020d3db8(*(void **)((u8 *)data_0212037c + 0x1b140), &g, a, b, 2) != 0) {
        func_020d86f4();
    }
    func_020d3f58(0x100, 1);
    func_020d128c(func_0208a9c0);
    func_0208abb4(1);
}

#pragma thumb reset
