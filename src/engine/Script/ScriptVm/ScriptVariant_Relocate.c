// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct {
    u32 f0;
    u32 f4;
} UnkEnt_0206b3bc;
struct UnkType_0206b3bc {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(UnkEnt_0206b3bc *e);
};
extern "C" UnkType_0206b3bc *ScriptTypeHandler_Find(u32 type);
#pragma thumb on
extern "C" void ScriptVariant_Relocate(UnkEnt_0206b3bc *e) {
    if (e->f4 & 0x80) {
        e->f4 &= 0x7f;
        switch (e->f4) {
        case 5:
        case 6:
            e->f0 = (u32)((u8 *)e + e->f0);
            break;
        default: {
            UnkType_0206b3bc *t = ScriptTypeHandler_Find(e->f4);
            if (t != 0) {
                t->v24(e);
            }
            break;
        }
        }
    }
}
#pragma thumb reset
