// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct {
    u8 pad0[0x1c];
    u32 f1c;
} UnkCode_0206c950;
struct UnkVm_0206c950 {
    virtual void v0();
    virtual void v1();
    virtual void *Alloc(u32 size, const void *tag);
    virtual void Free(void *p);
    u32 f4;
    UnkCode_0206c950 *f8;
};
struct UnkEnt_0206c950 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    s32 ref;
    BOOL Release() {
        if (ref != -1) {
            if (--ref == 0) {
                return TRUE;
            } else {
                return FALSE;
            }
        }
        return FALSE;
    }
};
extern "C" u8 sScriptGlobals[];
extern "C" u32 ScriptData_ReadU32(u8 **pp);
extern "C" UnkEnt_0206c950 *ScriptGlobalTree_Find(void *set, u32 *key);
extern "C" void ScriptGlobalTree_Remove(void *set, UnkEnt_0206c950 *e);
#pragma thumb on
extern "C" void ScriptVm_ReleaseGlobals(UnkVm_0206c950 *vm) {
    u8 *p;
    u32 key;
    s32 n;
    s32 i;
    UnkEnt_0206c950 *e;
    if (vm->f8->f1c == 0) {
        return;
    }
    p = (u8 *)vm->f8 + vm->f8->f1c;
    n = ScriptData_ReadU32(&p);
    for (i = 0; i < n; i++) {
        key = ScriptData_ReadU32(&p);
        e = ScriptGlobalTree_Find(sScriptGlobals, &key);
        if (e != 0 && e->Release()) {
            ScriptGlobalTree_Remove(sScriptGlobals, e);
            vm->Free(e);
        }
    }
}
#pragma thumb reset
