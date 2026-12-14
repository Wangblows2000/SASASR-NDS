#include <nitro/types.h>

typedef struct {
    u8 pad0[0x114];
    s32 f114;
} UnkSub764_0202677c;

typedef struct {
    u8 pad0[0x764];
    UnkSub764_0202677c *f764;
    u8 pad768[0x834 - 0x768];
    s32 f834;
    u8 pad838[0x83c - 0x838];
    u32 f83c;
    u8 pad840[0x9c8 - 0x840];
    s32 f9c8;
    s32 f9cc;
} UnkRacer_0202677c;

typedef struct {
    u8 pad0[0x83c];
    u32 f83c;
    u8 pad840[0x9c0 - 0x840];
    UnkRacer_0202677c *f9c0;
    s32 f9c4;
    u8 pad9c8[0xaa8 - 0x9c8];
    s32 faa8;
} UnkStruct_0202677c;

typedef struct {
    u8 pad0[0xf0];
    u8 ff0;
} UnkSub_0202677c;

typedef struct {
    u8 pad0[0x174];
    UnkSub_0202677c sub;
} UnkG_0202677c;

extern u32 data_020ec3f4[];
extern u32 data_020ec3f8[];
extern UnkG_0202677c *data_027e0064;
extern void *data_027e018c;
extern u8 *data_02114d7c;

void func_02028d84(UnkRacer_0202677c *self, UnkStruct_0202677c *other);
void func_020132d4(UnkSub_0202677c *p, s32 id);
BOOL func_02042fb8(void *p);
void func_020150a4(UnkSub_0202677c *p, u8 *q);

#pragma thumb on
static inline void Update_0202677c(UnkSub_0202677c *s)
{
    func_020150a4(s, &s->ff0);
    if (s->ff0 >= 0x28)
        func_020132d4(s, 0x15);
}

void func_0202677c(UnkStruct_0202677c *o, s32 flag)
{
    UnkRacer_0202677c *self = o->f9c0;
    u32 key;
    u32 i;
    u32 v;

    if (self == 0 || flag != 0) {
        return;
    }
    if (o->faa8 - o->f9c4 < 210) {
        if (self->f834 == 0) {
            func_020132d4(&data_027e0064->sub, 0x23);
        }
        func_02028d84(self, o);
        if (self->f834 == 0) {
            key = self->f83c;
            for (i = 0; i < 20; i++) {
                if (key == data_020ec3f4[i * 2]) {
                    v = data_020ec3f8[i * 2];
                    goto found;
                }
            }
            v = 0;
found:
            if (v == o->f83c)
                self->f9c8++;
            if (self->f764->f114 == 3) {
                if (++self->f9cc == 3)
                    func_020132d4(&data_027e0064->sub, 0x20);
            }
            if (func_02042fb8(data_027e018c) && data_02114d7c[0x34c]) {
                Update_0202677c(&data_027e0064->sub);
            }
        }
    }
    o->f9c0 = 0;
}
#pragma thumb reset
