#include <nitro/types.h>
#pragma thumb on
typedef struct {
    u16 f0;
    u8 pad2[0x56];
    u16 f58;
    u8 pad5a[0x16];
} UnkSub_0204a7d4;
typedef struct {
    u32 f0;
    u8 f4;
    u8 f5;
    u8 pad6[2];
    UnkSub_0204a7d4 sub;
} UnkEnt_0204a7d4;
typedef struct {
    u32 n;
    UnkEnt_0204a7d4 ents[16];
} UnkStruct_0204a7d4;
extern void *data_027e018c;
s32 func_02042fb8(void *);
void *func_02042fb4(void *);
s32 func_020434ac(void *);
BOOL func_020456b8(void *, u32 *, UnkSub_0204a7d4 *, u32 *, u8 *, u8 *);
BOOL func_02045724(void *, u32 *, UnkSub_0204a7d4 *, u32 *, u8 *, u8 *);
void func_0204a7d4(UnkStruct_0204a7d4 *o) {
    u32 a;
    u8 b;
    UnkEnt_0204a7d4 *e;
    UnkSub_0204a7d4 *s;
    void *n;
    if (func_02042fb8(data_027e018c) == 2) {
        n = func_02042fb4(data_027e018c);
        if (n != NULL && func_020434ac(n) == 2) {
            o->n = 0;
            e = o->ents;
            s = &e->sub;
            e->f0 = 0;
            if (func_020456b8(func_02042fb4(data_027e018c), &a, s, &e->f0, &e->f5, &b)) {
                do {
                    if (s->f0 != 0 && e->f0 != 0 && b == 0 && e->f5 == 0 && !(s->f58 & 1)) {
                        o->n++;
                        e++;
                        s = &e->sub;
                        e->f0 = 0;
                        e->sub.f0 = 0;
                    }
                } while (func_02045724(func_02042fb4(data_027e018c), &a, s, &e->f0, &e->f5, &b) && o->n < 16);
            }
        }
    }
}
#pragma thumb reset
