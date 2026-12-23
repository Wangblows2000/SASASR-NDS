// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on

struct UnkStruct_020652e8 {
    u32 f0;
    u32 f4;
    u32 f8;
};

extern "C" void UiResourceHandlerMap_SetNodeColor(UnkStruct_020652e8 *p, BOOL on) {
    if (on) {
        p->f8 |= 1;
    } else {
        p->f8 &= ~1;
    }
}

#pragma thumb reset
