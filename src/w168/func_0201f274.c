// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w5/mgr1f.h>
#include <w1/handle.h>

struct UnkStruct_02104b00 { s32 id; u8 pad4[0x20]; UnkStruct_Handle4 f24; };
extern "C" {
extern UnkStruct_02104b00 data_02104b00[];
extern char data_02104ef0[];
extern char data_02104e48[];
extern void *data_027e0060;
u32 func_0203b000(UnkStruct_Handle4 *h, const char *s);
UnkClass_Unit1f *func_0200f174(void *g, UnkStruct_Handle4 h, UnkStruct_Handle4 n, int b);
void *func_020030d0(UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_Handle4 c, u32 d);
}

static inline UnkStruct_Handle4 Hash(const char *s) {
    UnkStruct_Handle4 h;
    h.v = func_0203b000(&h, s);
    return h;
}

static inline UnkStruct_Handle4 None(void) {
    UnkStruct_Handle4 h;
    h.v = -1;
    return h;
}

#pragma thumb on
extern "C" UnkStruct_Mgr1f *func_0201f274(UnkStruct_Mgr1f *p) {
    int i;
    int j;
    for (i = 0; i < 12; i++) {
        p->units[i] = func_0200f174(data_027e0060, Hash(data_02104ef0), None(), 0);
        p->units[i]->v14(0);
    }
    for (j = 0; j < 0x15; j++) {
        p->res[j] = 0;
        if (data_02104b00[j].f24.v != -1) {
            p->res[j] = func_020030d0(Hash(data_02104e48), data_02104b00[j].f24, None(), 1);
        }
    }
    return p;
}
#pragma thumb reset
