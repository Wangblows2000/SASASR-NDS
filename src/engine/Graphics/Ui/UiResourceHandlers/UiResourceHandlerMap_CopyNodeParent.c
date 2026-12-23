// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on

extern "C" void UiResourceHandlerMap_CopyNodeParent(u32 *a, const u32 *b) {
    *a = (*b & ~1) | (*a & 1);
}

#pragma thumb reset
