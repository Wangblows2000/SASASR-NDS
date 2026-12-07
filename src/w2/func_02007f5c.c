// cc: dsi/1.1 (does not match 2.0/sp2p3)
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_02007f5c {
    virtual void f0();
    virtual void f1();
    virtual void f2(s32 a);
};

struct UnkStruct_02007f5c {
    u8 pad[0x14];
    s32 f14;
    u8 pad18[0x40 - 0x18];
    s32 count;
    u32 pad44;
    UnkObj_02007f5c **items;
};

extern "C" s32 data_027e0064;

#pragma thumb on
extern "C" void func_02007f5c(UnkStruct_02007f5c *s) {
    s32 i;
    if (s->f14 != 0 && data_027e0064 != 0) {
        for (i = 0; i < s->count; i++) {
            UnkObj_02007f5c *o = s->items[i];
            if (o != NULL) {
                o->f2(s->f14);
            }
        }
    }
}
#pragma thumb reset
