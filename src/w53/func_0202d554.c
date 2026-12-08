#include <nitro/types.h>

typedef struct {
    u8 pad0[0x114];
    s32 f114;
} UnkStruct_0202d554_sub;

typedef struct {
    u8 pad0[0x764];
    UnkStruct_0202d554_sub *f764;
    u8 pad768[0x834 - 0x768];
    s32 f834;
    u8 pad838[0x83c - 0x838];
    u32 f83c;
    u8 pad840[0x9c8 - 0x840];
    s32 f9c8;
    s32 f9cc;
} UnkStruct_0202d554;

typedef struct {
    u8 pad0[0xc8];
    u8 fc8;
} UnkStruct_0202d554_arg;

extern u32 data_020ec3f4[];
extern u32 data_020ec3f8[];
typedef struct {
    u8 pad0[0xe4];
    u8 fe4[0xf0 - 0xe4];
    u8 ff0;
} UnkSub_0202d554;

typedef struct {
    u8 pad0[0x174];
    UnkSub_0202d554 sub;
} UnkG_0202d554;

extern UnkG_0202d554 *data_027e0064;
extern void *data_027e018c;
extern u8 *data_02114d7c;

void func_02028d84(UnkStruct_0202d554 *self, UnkStruct_0202d554 *other, UnkStruct_0202d554_arg *arg);
void func_020132d4(UnkSub_0202d554 *p, s32 id);
BOOL func_02042fb8(void *p);
void func_020150a4(UnkSub_0202d554 *p, u8 *q);
void func_02015100(UnkSub_0202d554 *p, u8 *q);

#pragma thumb on
static inline void Update_0202d554(UnkSub_0202d554 *s)
{
    func_020150a4(s, &s->ff0);
    if (s->ff0 >= 0x28)
        func_020132d4(s, 0x15);
}

static inline void Update2_0202d554(UnkSub_0202d554 *s)
{
    func_02015100(s, s->fe4);
}

void func_0202d554(UnkStruct_0202d554 *self, UnkStruct_0202d554 *other, UnkStruct_0202d554_arg *arg)
{
    u32 i;
    u32 key;
    u32 v;
    func_02028d84(self, other, arg);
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
        if (v == other->f83c)
            self->f9c8++;
        if (self->f764->f114 == 3) {
            if (++self->f9cc == 3)
                func_020132d4(&data_027e0064->sub, 0x20);
        }
        if (func_02042fb8(data_027e018c) && data_02114d7c[0x34c]) {
            Update_0202d554(&data_027e0064->sub);
        }
    }
    if (self->f834 == 0) {
        Update2_0202d554(&data_027e0064->sub);
        if (arg->fc8)
            func_020132d4(&data_027e0064->sub, 0x22);
    }
}
#pragma thumb reset
