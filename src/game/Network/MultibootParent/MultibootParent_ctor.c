// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
} UnkState_02040758;

typedef struct {
    UnkState_02040758 state;
    u8 pade[0x24 - 0xe];
    u8 f24[6];
    u16 f2a;
    s32 f2c;
    s32 f30;
    s32 heap;
} UnkObj_02040758;

extern "C" {

extern UnkObj_02040758 *sMultibootParent;
void MI_CpuFill8(void *dest, u8 data, u32 size);

#pragma thumb on

UnkObj_02040758 *MultibootParent_ctor(UnkObj_02040758 *o, s32 heap) {
    o->heap = heap;
    {
        UnkState_02040758 zero = {0};
        o->state = zero;
    }
    MI_CpuFill8(o->f24, 0, 6);
    o->f2a = 0;
    o->f2c = 0;
    o->f30 = 0;
    sMultibootParent = o;
    return o;
}

#pragma thumb reset

}
