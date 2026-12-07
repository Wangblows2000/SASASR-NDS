// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_02041564 {
    virtual void v0(); virtual void v1();
    virtual void v2(void *buf, s32 n, void *p);
};

struct UnkMsg_02041564 {
    u8 pad0[8];
    s32 type;
    u8 idx;
    u8 data[12];
};

extern "C" {

extern u32 data_027e018c;
void func_020d5208(const void *src, void *dst, u32 n);
u8 *func_02043154(u32 x);

void func_02041564(u8 *o, UnkMsg_02041564 *m)
{
    if (m->type == 8) {
        u8 idx = m->idx;
        u8 buf[12];
        func_020d5208(m->data, buf, 12);
        (*(UnkObj_02041564 **)(o + 0x28))->v2(buf, 1, func_02043154(data_027e018c) + 0x70 + idx * 0x18);
    }
}

}

#pragma thumb reset
