// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on

struct UnkFix_02065120 {
    u16 type;
    u16 pad2;
    u32 off;
};

extern "C" void UiResourceHandler_Relocate(void *p, u8 *base, UnkFix_02065120 *e) {
    while (e->type != 0) {
        u32 off = e->off;
        e++;
        *(u8 **)(base + off) = base + *(u32 *)(base + off);
    }
}

#pragma thumb reset
