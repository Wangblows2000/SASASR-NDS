// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkStr_0206d0e8;
struct UnkVal_0206d0e8 {
    u32 v;
    u32 type;
};
struct UnkPair_0206d0e8 {
    UnkVal_0206d0e8 key;
    UnkVal_0206d0e8 val;
};
struct UnkNode_0206d0e8 {
    u8 pad0[0x10];
    UnkVal_0206d0e8 key;
    UnkVal_0206d0e8 val;
};
struct UnkTable_0206d0e8 {
    s32 count;
    u8 f4[4];
    UnkPair_0206d0e8 *arr;
    u16 fc;
};
struct UnkHandle_0206d0e8 {
    UnkTable_0206d0e8 *t;
};
struct UnkHandler_0206d0e8 {
    void ToString(UnkStr_0206d0e8 *out, UnkHandle_0206d0e8 h);
};
extern char data_0210c01c[];
extern char data_0210c010[];
extern char data_0210c024[];
extern char data_0210c014[];
extern "C" void ScriptVm_Print(UnkStr_0206d0e8 *out, const char *s);
extern "C" void ScriptVm_PrintVariant(UnkStr_0206d0e8 *out, UnkVal_0206d0e8 *v);
extern "C" UnkNode_0206d0e8 *ScriptMapTree_GetFirst(void *p);
extern "C" UnkNode_0206d0e8 *ScriptMapTree_GetNext(UnkNode_0206d0e8 *n);
#pragma thumb on
extern "C" void ScriptMapType_Print(UnkHandler_0206d0e8 *self, UnkStr_0206d0e8 *out, UnkHandle_0206d0e8 h) {
    UnkTable_0206d0e8 *volatile t = h.t;
    ScriptVm_Print(out, data_0210c01c);
    if (t->fc != 0xffff) {
        UnkNode_0206d0e8 *n = ScriptMapTree_GetFirst(t->f4);
        if (n != 0) {
            do {
                ScriptVm_PrintVariant(out, &n->key);
                ScriptVm_Print(out, data_0210c024);
                ScriptVm_PrintVariant(out, &n->val);
                n = ScriptMapTree_GetNext(n);
                if (n != 0) {
                    ScriptVm_Print(out, data_0210c010);
                }
            } while (n != 0);
        }
    } else {
        UnkTable_0206d0e8 *tt = t;
        UnkPair_0206d0e8 *arr = tt->arr;
        s32 i = 0;
        if (tt->count > 0) {
            do {
                if (i != 0) {
                    ScriptVm_Print(out, data_0210c010);
                }
                ScriptVm_PrintVariant(out, &arr[i].key);
                ScriptVm_Print(out, data_0210c024);
                ScriptVm_PrintVariant(out, &arr[i].val);
                i++;
            } while (i < t->count);
        }
    }
    ScriptVm_Print(out, data_0210c014);
}
#pragma thumb reset
