// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkStruct_02067724 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u8 f14;
};

extern "C" void UiVramUpload_Assign(UnkStruct_02067724 *d, const UnkStruct_02067724 *s) {
    d->f0 = s->f0;
    d->f4 = s->f4;
    d->f8 = s->f8;
    d->fc = s->fc;
    d->f10 = s->f10;
    d->f14 = s->f14;
}

#pragma thumb reset
