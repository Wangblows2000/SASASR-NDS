// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
inline void *operator new(unsigned long, void *p) { return p; }
typedef struct {
    u8 pad0[0x1c];
    u32 f1c;
} UnkCode_0206c8c0;
struct UnkVm_0206c8c0 {
    virtual void v0();
    virtual void v1();
    virtual void *Alloc(u32 size, const void *tag);
    virtual void Free(void *p);
    u32 f4;
    UnkCode_0206c8c0 *f8;
};
struct UnkVar_0206c8c0 {
    s32 a;
    s32 b;
    UnkVar_0206c8c0() : a(0), b(0) {}
};
struct UnkEnt_0206c8c0 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    s32 ref;
    u32 key;
    UnkVar_0206c8c0 var;
    UnkEnt_0206c8c0(u32 k) : f0(0), f4(0), f8(0), fc(0), ref(1), key(k) {}
};
extern "C" u8 sScriptGlobals[];
extern "C" u8 data_0210bf64[];
extern "C" u32 ScriptData_ReadU32(u8 **pp);
extern "C" UnkEnt_0206c8c0 *ScriptGlobalTree_Find(void *set, u32 *key);
extern "C" void ScriptGlobalTree_Insert(void *set, UnkEnt_0206c8c0 *e);
extern "C" void ScriptVariant_SetInt(UnkVar_0206c8c0 *v, s32 x);
#pragma thumb on
extern "C" void ScriptVm_AcquireGlobals(UnkVm_0206c8c0 *vm) {
    u8 *p;
    u32 key;
    s32 n;
    s32 i;
    UnkEnt_0206c8c0 *e;
    if (vm->f8->f1c == 0) {
        return;
    }
    p = (u8 *)vm->f8 + vm->f8->f1c;
    n = ScriptData_ReadU32(&p);
    for (i = 0; i < n; i++) {
        key = ScriptData_ReadU32(&p);
        e = ScriptGlobalTree_Find(sScriptGlobals, &key);
        if (e == 0) {
            e = new (vm->Alloc(0x20, data_0210bf64)) UnkEnt_0206c8c0(key);
            ScriptVariant_SetInt(&e->var, 0);
            ScriptGlobalTree_Insert(sScriptGlobals, e);
        } else if (e->ref != -1) {
            e->ref++;
        }
    }
}
#pragma thumb reset
