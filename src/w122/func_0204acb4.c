#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 a; u32 b; } UnkVar_0204acb4;
typedef struct { u32 f0; UnkVar_0204acb4 f4; } UnkEnt_0204acb4;
typedef struct {
    u8 pad[0x85c];
    UnkEnt_0204acb4 arr1[16];
} UnkStruct_0204acb4;
extern u8 data_0210afe0[];
void func_0206ceb4(void *, UnkVar_0204acb4 *, s32);
void func_0206cf2c(void *, UnkVar_0204acb4 *, s32, UnkVar_0204acb4 *);
void func_0206c784(UnkVar_0204acb4 *);
void func_0206c770(UnkVar_0204acb4 *, UnkVar_0204acb4 *);
void func_0206c61c(UnkVar_0204acb4 *, UnkVar_0204acb4 *);
BOOL func_0204acb4(UnkStruct_0204acb4 *o, UnkVar_0204acb4 *out) {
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
        func_0206ceb4(data_0210afe0, &obj, cnt * 5);
        for (i = 0; i < 16; i++) {
            UnkEnt_0204acb4 *e = &o->arr1[i];
            if (e->f0 != 0) {
                t1.a = e->f0;
                t1.b = 3;
                func_0206cf2c(data_0210afe0, &obj, k, &t1);
                func_0206c784(&t1);
                func_0206c770(&t2, &e->f4);
                func_0206cf2c(data_0210afe0, &obj, k + 1, &t2);
                func_0206c784(&t2);
                k += 2;
            }
        }
        func_0206c61c(out, &obj);
        ret = TRUE;
        func_0206c784(&obj);
    }
    return ret;
}
#pragma thumb reset
