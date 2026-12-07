#include <nitro/types.h>
typedef struct { u16 a; u8 b; u8 c; } UnkStruct_0201597c_s;
typedef struct {
    u8 pad[0x58];
    UnkStruct_0201597c_s s1[0x18];
    UnkStruct_0201597c_s s2[0x18];
} UnkStruct_0201597c_g;
extern UnkStruct_0201597c_g *data_027e0064;
void func_020d5174(void *p, int v, u32 n);

#pragma thumb on
void func_0201597c(u8 *base, u32 idx) {
    u32 i;
    u32 n;
    UnkStruct_0201597c_s *t;
    UnkStruct_0201597c_s *e;
    func_020d5174(base + idx * 0x18, 0, 0x18);
    n = idx + 1;
    t = data_027e0064->s1;
    for (i = 0; i < 0x18; i++) {
        e = &t[i];
        if (n == e->b) {
            e->a = 0;
            e->b = 0;
            e->c = 0;
        }
        if (n == e[0x18].b) {
            e[0x18].a = 0;
            e[0x18].b = 0;
            e[0x18].c = 0;
        }
    }
}
#pragma thumb reset
