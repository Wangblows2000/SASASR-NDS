// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0200e97c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(UnkObj_0200e97c *);
};

extern "C" {

extern u8 data_027e006c[];

s32 func_0200e97c(UnkObj_0200e97c *p) {
    p->v16();
    (*(UnkObj_0200e97c **)(*(u8 **)data_027e006c + 0x60))->v21(p);
    return 1;
}

}

#pragma thumb reset
