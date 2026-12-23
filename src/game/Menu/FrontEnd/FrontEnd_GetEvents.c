#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 a; u32 b; } UnkVar_0204acb4;
typedef struct { u32 f0; UnkVar_0204acb4 f4; } UnkEnt_0204acb4;
typedef struct {
    u8 pad[0x85c];
    UnkEnt_0204acb4 arr1[16];
} UnkStruct_0204acb4;
extern u8 gScriptArrayType[];
void ScriptArrayType_CreateArray(void *, UnkVar_0204acb4 *, s32);
void ScriptArrayType_SetAt(void *, UnkVar_0204acb4 *, s32, UnkVar_0204acb4 *);
void ScriptVariant_dtor(UnkVar_0204acb4 *);
void ScriptVariant_ctorCopy(UnkVar_0204acb4 *, UnkVar_0204acb4 *);
void ScriptVariant_Assign(UnkVar_0204acb4 *, UnkVar_0204acb4 *);
BOOL FrontEnd_GetEvents(UnkStruct_0204acb4 *o, UnkVar_0204acb4 *out) {
    BOOL ret;
    s32 cnt;
    s32 i;
    ret = FALSE;
    cnt = 0;
    for (i = 0; i < 16; i++) {
        if (o->arr1[i].f0 != 0) {
            cnt++;
        }
    }
    if (cnt != 0) {
        UnkVar_0204acb4 obj;
        UnkVar_0204acb4 t1;
        UnkVar_0204acb4 t2;
        s32 k;
        k = 0;
        obj.a = 0;
        obj.b = 0;
        ScriptArrayType_CreateArray(gScriptArrayType, &obj, cnt * 5);
        for (i = 0; i < 16; i++) {
            UnkEnt_0204acb4 *e = &o->arr1[i];
            if (e->f0 != 0) {
                t1.a = e->f0;
                t1.b = 3;
                ScriptArrayType_SetAt(gScriptArrayType, &obj, k, &t1);
                ScriptVariant_dtor(&t1);
                ScriptVariant_ctorCopy(&t2, &e->f4);
                ScriptArrayType_SetAt(gScriptArrayType, &obj, k + 1, &t2);
                ScriptVariant_dtor(&t2);
                k += 2;
            }
        }
        ScriptVariant_Assign(out, &obj);
        ret = TRUE;
        ScriptVariant_dtor(&obj);
    }
    return ret;
}
#pragma thumb reset
