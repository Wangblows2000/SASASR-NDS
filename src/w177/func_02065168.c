// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on

struct UnkIter_02065168 {
    void *node;
};

extern "C" void func_02065134(UnkIter_02065168 *out, void *m, const u32 *key);

extern "C" void func_02065168(UnkIter_02065168 *out, void *m, const u32 *key) {
    UnkIter_02065168 t;
    func_02065134(&t, m, key);
    *out = t;
}

#pragma thumb reset
