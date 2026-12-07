// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

typedef struct {
    u8 pad[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[0x28 - 0x20];
    u8 f28;
} UnkObj_0200a598;

typedef struct {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x34 - 8];
    UnkObj_0200a598 *a[6];
    UnkObj_0200a598 *b[6];
} UnkStruct_0200a598;

typedef struct {
    u8 pad[0x774];
    s32 count;
} UnkGlobal_0200a598;

extern UnkGlobal_0200a598 *data_027e006c;
extern u32 data_027e0074[];
s32 func_0202d824(u32 a);
void func_0203d2dc(UnkObj_0200a598 *o, s32 a);

#pragma thumb on
void func_0200a598(UnkStruct_0200a598 *s) {
    s32 i;
    if (s->f7) {
        for (i = 0; i < data_027e006c->count; i++) {
            UnkObj_0200a598 *a = s->a[i];
            UnkObj_0200a598 *b = s->b[i];
            s32 r = func_0202d824(data_027e0074[i]);
            if (r == 0) {
                if (a->f28) {
                    s32 v = a->f18 - 0x80;
                    if (v <= 0) {
                        a->f28 = 0;
                        b->f28 = 0;
                    } else {
                        a->f18 = v;
                        a->f1c = v;
                        b->f18 = v;
                        b->f1c = v;
                    }
                }
            } else {
                func_0203d2dc(a, r - 1);
            }
        }
    }
}
#pragma thumb reset
