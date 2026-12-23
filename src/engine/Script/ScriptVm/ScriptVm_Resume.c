// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkCls_0206c2a0;
typedef void (UnkCls_0206c2a0::*UnkPmf_0206c2a0)(s32, s32);
struct UnkCls_0206c2a0 {
    u32 f0;
};
extern "C" UnkPmf_0206c2a0 data_0210bf74;
#pragma thumb on
extern "C" void ScriptVm_Resume(UnkCls_0206c2a0 *o, s32 a, s32 b) {
    UnkPmf_0206c2a0 f = data_0210bf74;
    (o->*f)(a, b);
}
#pragma thumb reset
