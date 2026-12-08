// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_02020a64 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26();
    virtual void v27();
    virtual void v28(s32);
};

extern "C" {

extern u8 *data_027e006c;
extern u8 *data_027e0074[];

void func_02031f28(u8 *);
void func_02030c44(u8 *, s32);
void func_02007898(void *);
void func_0200da38(void *, s32);
void func_02031f9c(u8 *, u8 *);

void func_02020a64(UnkObj_02020a64 *o)
{
    s32 i;
    u8 *e;

    func_02031f28(data_027e006c);
    o->v27();
    for (i = 0; i < *(s32 *)(data_027e006c + 0x774); i++) {
        e = data_027e0074[i];
        if (e[0xacc] != 0) {
            if (data_027e006c[0x785] == 0) {
                data_027e006c[0x785] = 1;
            }
            if (*(s32 *)(e + 0x834) == 0) {
                func_02030c44(data_027e006c, 3);
                func_02007898(*(void **)(data_027e006c + 0x4c));
                func_0200da38(*(void **)(data_027e006c + 0x58), *(s32 *)(e + 0xb58));
                func_02031f9c(data_027e006c, e);
                o->v28(*(s32 *)(e + 0xaa8));
                o->v8();
            }
        }
    }
}

}

#pragma thumb reset
