#include <nitro/types.h>

typedef struct {
    u8 id;
    u8 pad1[3];
    void *bufs[2];
} UnkChan_0204a364;

typedef struct {
    u8 pad0[0x91c];
    s32 f91c;
    UnkChan_0204a364 ch[4];
} UnkStruct_0204a364;

extern void *data_027e018c;
extern u8 *data_027e0064;
extern UnkStruct_0204a364 *data_02118478;
s32 func_02042fb8(void *);
void *func_02042ec8(void *);
BOOL func_02044288(void *);
BOOL func_020442bc(void *);
void func_02015dd8(void *);
void func_02015df0(void *);
void func_02015430(void *);
void func_0204a880(void *);
void *func_02043154(void *);
void func_02041fa4(void *);
BOOL func_02041f64(void *);
u32 func_02041f94(void *);
u8 *func_02041f58(void *, u32);
void func_020d5208(const void *src, void *dst, u32 n);

#pragma thumb on
void func_0204a364(void *o) {
    if (func_02042fb8(data_027e018c) == 3) {
        if (func_02044288(func_02042ec8(data_027e018c))) {
            func_02015dd8(data_027e0064);
            func_02015df0(data_027e0064);
            func_02015430(data_027e0064 + 0x26c);
        }
        if (func_020442bc(func_02042ec8(data_027e018c))) {
            func_02015dd8(data_027e0064);
            func_02015df0(data_027e0064);
        }
    }
    if (func_02042fb8(data_027e018c) != 0) {
        func_0204a880(o);
        func_02041fa4(func_02043154(data_027e018c));
        if (func_02041f64(func_02043154(data_027e018c))) {
            u32 n = func_02041f94(func_02043154(data_027e018c));
            u8 *buf = func_02041f58(func_02043154(data_027e018c), n);
            UnkStruct_0204a364 *g = data_02118478;
            if (n < 4) {
                *buf++ = g->f91c;
                func_020d5208(g->ch[n].bufs[g->f91c], buf, 0x18);
                g->f91c++;
                if (g->f91c >= 2) {
                    g->f91c = 1;
                }
            }
        }
    }
}
#pragma thumb reset
