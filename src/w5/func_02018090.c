// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkClass_02018090 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    u8 pad4[0x24];
    u8 b28;
};
struct UnkStruct_021149f8 {
    u8 b0;
    u8 b1;
    u8 pad2[2];
    void *f4;
    u32 f8;
    u32 fc;
    UnkClass_02018090 *f10;
};
extern "C" UnkStruct_021149f8 data_021149f8;
extern "C" UnkClass_02018090 *data_02114a0c[6];
extern "C" u8 data_02114a24[];
extern "C" u8 *data_027e0188;
extern "C" void *data_02118ba8;
extern "C" void func_020d6c8c(void *);
extern "C" void func_0203ebb4(void);
extern "C" void func_0203f1b8(UnkClass_02018090 *);
extern "C" void func_0203f118(UnkClass_02018090 *);
extern "C" void func_0203d634(void *);
extern "C" void func_0203f258(void *);
extern "C" void func_0205eff0(void *);

#pragma thumb on
extern "C" void func_02018090(void) {
    int i;
    if (data_021149f8.b1) {
        func_020d6c8c(data_02114a24);
        data_021149f8.b1 = 0;
        func_0203ebb4();
        for (i = 0; i < 6; i++) {
            if (data_02114a0c[i] != NULL) {
                data_02114a0c[i]->b28 = 0;
                data_02114a0c[i]->v3();
                func_0203f1b8(data_02114a0c[i]);
                data_02114a0c[i] = 0;
            }
        }
        if (data_021149f8.f10 != NULL) {
            data_021149f8.f10->b28 = 0;
            data_021149f8.f10->v3();
            func_0203f118(data_021149f8.f10);
            data_021149f8.f10 = 0;
        }
        if (data_021149f8.f4 != NULL) {
            func_0203d634(data_021149f8.f4);
            func_0203f258(data_021149f8.f4);
            data_021149f8.f4 = 0;
        }
        if (data_027e0188 != NULL) {
            data_027e0188[0x2017] = 1;
        }
    }
    func_0205eff0(data_02118ba8);
}
#pragma thumb reset
