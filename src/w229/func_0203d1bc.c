// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on
#pragma opt_propagation off

struct UnkObj_0203d1bc {
    virtual void v0();
    virtual void v1();
    virtual void v2(int, int);
};

typedef struct {
    u8 pad0[0xc];
    s32 fc;
    s32 f10;
} UnkStruct_021151f0_0203d1bc;

extern "C" {
extern UnkObj_0203d1bc *data_021151c4;
extern UnkStruct_021151f0_0203d1bc data_021151f0;
extern u8 data_027e0000[];

void func_0203c34c(UnkObj_0203d1bc *);
void func_020ce3d0(int, int, int);

static inline void Sw(int a, int b) {
    if (data_021151f0.fc == 0) {
        data_021151f0.fc = 1;
        func_020ce3d0(data_021151f0.f10 == 0 ? 6 : 2, a, b);
        data_021151f0.f10 ^= 1;
    }
}

void func_0203d1bc(void) {
    data_021151c4->v2(1, 0);
    func_0203c34c(data_021151c4);
    { int z = 0; Sw(z, z); }
    *(u32 *)((u8 *)data_027e0000 + 0x3ff8) = *(u32 *)((u8 *)data_027e0000 + 0x3ff8) | 1;
}
}

#pragma thumb reset
