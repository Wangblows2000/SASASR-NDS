#include <nitro/types.h>

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 pad3;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
} UnkStruct_02016788;

extern UnkStruct_02016788 data_02114994;
extern u32 data_021149b0;
extern u32 data_0210414c;
extern u32 data_02115128;
extern void *data_02114f18;
extern void *data_021151ec;
extern u8 *data_02115168;
extern void *data_02118ba8;
extern void *data_027e0060;
extern void *data_027e006c;
extern void *data_027e018c;
extern void *data_027e0098;
extern void *data_027e0188;

void func_0203ace8(void);
u32 func_020d7dd8(void);
void func_020679a4(void);
void func_02036fdc(void *p);
BOOL func_0203c908(void *p);
void func_0203c918(void);
void func_0203b248(void *p);
void func_0200f69c(void *p);
void func_020316f4(void *p);
void func_0205eb8c(void *p, u32 v);
void func_020430ec(void *p, s32 a, void (*cb)(void));
void func_0203ff20(void);
void func_02043120(void *p);
void func_02039290(void *p);
void func_0203c90c(void *p);
void func_0203b2a0(void *p, s32 a);
void func_01fff010(void *p, s32 n);
void func_0203c91c(void);
void func_020392a0(void *p);

static inline void GetTick(u32 *out) {
    *out = func_020d7dd8();
}

#pragma thumb on
void func_02016788(void) {
    s32 n = 1;
    u32 d;
    u32 start;
    u32 t0;
    s32 i;
    u8 b;

    func_0203ace8();
    t0 = data_02115128;
    b = data_02114994.b0;
    if (b) {
        d = data_0210414c - data_021149b0;
    } else {
        d = data_0210414c;
    }
    if (d > 15000) {
        if (!b) {
            if (++data_02114994.f8 >= 2) {
                data_02114994.b0 = 1;
                data_02114994.f8 = 0;
            }
        } else {
            data_02114994.f8 = 0;
        }
    } else {
        data_02114994.b0 = 0;
        data_02114994.f8 = 0;
    }
    if (data_02114994.b0) {
        n = 2;
    }
    GetTick((u32 *)&start);
    for (i = 0; i < n; i++) {
        data_02114994.f14++;
        func_020679a4();
        func_02036fdc(data_02114f18);
        if (func_0203c908(data_021151ec)) {
            func_0203c918();
            func_0203b248(data_02115168);
            if (data_02114994.fc == 3) {
                func_0200f69c(data_027e0060);
                func_020316f4(data_027e006c);
            }
        }
        if (data_02114994.b2) break;
    }
    data_021149b0 = (func_020d7dd8() - start) * 64000 / 33514 / n;
    func_0205eb8c(data_02118ba8, t0 / 1000);
    if (data_02115168[0x1c] == 0) {
        func_020430ec(data_027e018c, 0, func_0203ff20);
    }
    func_02043120(data_027e018c);
    func_02039290(data_027e0098);
    func_0203c90c(data_021151ec);
    func_0203b2a0(data_02115168, 1);
    func_01fff010(data_027e0188, n);
    func_0203c91c();
    data_0210414c = (func_020d7dd8() - start) * 64000 / 33514;
    func_020392a0(data_027e0098);
}
#pragma thumb reset
