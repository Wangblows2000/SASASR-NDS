#include <nitro/types.h>

typedef struct {
    s32 a;
    s32 type;
} UnkVar_0204b360;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    UnkVar_0204b360 f10;
} UnkEnt_0204b360;

extern UnkEnt_0204b360 sMessages[16];
extern u8 gScriptArrayType[];
extern UnkVar_0204b360 kScriptNil;
void ScriptArrayType_CreateArray(void *self, UnkVar_0204b360 *vm, s32 n);
void ScriptArrayType_SetAt(void *self, UnkVar_0204b360 *vm, s32 i, UnkVar_0204b360 *v);
void ScriptVariant_dtor(UnkVar_0204b360 *v);
void ScriptVariant_ctorCopy(UnkVar_0204b360 *dst, UnkVar_0204b360 *src);
void ScriptVariant_Assign(void *dst, UnkVar_0204b360 *src);

#pragma thumb on
BOOL ScriptManager_GetMessages(s32 key, void *out) {
    UnkVar_0204b360 arr;
    UnkVar_0204b360 t0;
    UnkVar_0204b360 t1;
    UnkVar_0204b360 t2;
    UnkVar_0204b360 t3;
    UnkVar_0204b360 t4;
    BOOL ret = FALSE;
    s32 n = 0;
    s32 i;
    s32 idx;
    for (i = 0; i < 16; i++) {
        UnkEnt_0204b360 *e = &sMessages[i];
        if (e->fc != 0 && (e->f8 == 0 || e->f8 == key)) {
            n++;
        }
    }
    if (n != 0) {
        idx = 0;
        arr.a = 0;
        arr.type = 0;
        ScriptArrayType_CreateArray(gScriptArrayType, &arr, n * 5);
        for (i = 0; i < 16; i++) {
            UnkEnt_0204b360 *e = &sMessages[i];
            if (e->fc != 0 && (e->f8 == 0 || e->f8 == key)) {
                t0.a = e->f0;
                t0.type = 3;
                ScriptArrayType_SetAt(gScriptArrayType, &arr, idx, &t0);
                ScriptVariant_dtor(&t0);
                t1.a = e->f8;
                t1.type = 3;
                ScriptArrayType_SetAt(gScriptArrayType, &arr, idx + 1, &t1);
                ScriptVariant_dtor(&t1);
                t2.a = e->fc;
                t2.type = 3;
                ScriptArrayType_SetAt(gScriptArrayType, &arr, idx + 2, &t2);
                ScriptVariant_dtor(&t2);
                ScriptVariant_ctorCopy(&t3, &e->f10);
                ScriptArrayType_SetAt(gScriptArrayType, &arr, idx + 3, &t3);
                ScriptVariant_dtor(&t3);
                t4.a = e->f4;
                t4.type = 3;
                ScriptArrayType_SetAt(gScriptArrayType, &arr, idx + 4, &t4);
                ScriptVariant_dtor(&t4);
                idx += 5;
                if (e->f8 != 0) {
                    e->fc = 0;
                    ScriptVariant_Assign(&e->f10, &kScriptNil);
                }
            }
        }
        ScriptVariant_Assign(out, &arr);
        ret = TRUE;
        ScriptVariant_dtor(&arr);
    }
    return ret;
}
#pragma thumb reset
