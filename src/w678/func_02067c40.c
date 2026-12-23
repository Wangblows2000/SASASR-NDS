// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>
typedef struct {
    u8 pad0[0xc];
    s32 fc;
    s32 f10;
    u8 pad14[0xc];
    s32 f20;
} UnkXform_02067c40;
extern s32 data_0210af30[12];
void func_020d5208(const void *src, void *dst, u32 size);
s64 func_020cdf58(s32 a);
s64 func_020cdef0(s32 a);
void func_02067c40(s32 *m, UnkXform_02067c40 *x, s32 w, s32 h) {
    s32 a;
    func_020d5208(data_0210af30, m, 0x30);
    a = x->f20;
    if (a != 0) {
        s32 t;
        s32 idx;
        s32 c;
        s32 s;
        if (a & 0x80000000) {
            a += 0x6488;
        }
        idx = (s32)(((s64)((s32)(((s64)a * 0x394bb) >> 12) + 0x800 & ~0xfff) * 0x477d2) >> 24);
        c = (s32)(func_020cdf58(idx) >> 20);
        s = (s32)(func_020cdef0(idx) >> 20);
        m[0] = c;
        m[4] = c;
        m[1] = s;
        m[3] = -s;
    }
    {
        /* both offsets are read before the first store */
        s32 y = x->f10;
        s32 x0 = x->fc;
        m[9] = ((x0 + w) << 8) + 0x800 & ~0xfff;
        m[10] = (y + h) * 0xc0 + 0x800 & ~0xfff;
    }
}
