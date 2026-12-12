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

extern UnkEnt_0204b360 data_02118670[16];
extern u8 data_0210afe0[];
extern UnkVar_0204b360 data_0210afd8;
void func_0206ceb4(void *self, UnkVar_0204b360 *vm, s32 n);
void func_0206cf2c(void *self, UnkVar_0204b360 *vm, s32 i, UnkVar_0204b360 *v);
void func_0206c784(UnkVar_0204b360 *v);
void func_0206c770(UnkVar_0204b360 *dst, UnkVar_0204b360 *src);
void func_0206c61c(void *dst, UnkVar_0204b360 *src);

#pragma thumb on
BOOL func_0204b360(s32 key, void *out) {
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
        UnkEnt_0204b360 *e = &data_02118670[i];
        if (e->fc != 0 && (e->f8 == 0 || e->f8 == key)) {
            n++;
        }
    }
    if (n != 0) {
        idx = 0;
        arr.a = 0;
        arr.type = 0;
        func_0206ceb4(data_0210afe0, &arr, n * 5);
        for (i = 0; i < 16; i++) {
            UnkEnt_0204b360 *e = &data_02118670[i];
            if (e->fc != 0 && (e->f8 == 0 || e->f8 == key)) {
                t0.a = e->f0;
                t0.type = 3;
                func_0206cf2c(data_0210afe0, &arr, idx, &t0);
                func_0206c784(&t0);
                t1.a = e->f8;
                t1.type = 3;
                func_0206cf2c(data_0210afe0, &arr, idx + 1, &t1);
                func_0206c784(&t1);
                t2.a = e->fc;
                t2.type = 3;
                func_0206cf2c(data_0210afe0, &arr, idx + 2, &t2);
                func_0206c784(&t2);
                func_0206c770(&t3, &e->f10);
                func_0206cf2c(data_0210afe0, &arr, idx + 3, &t3);
                func_0206c784(&t3);
                t4.a = e->f4;
                t4.type = 3;
                func_0206cf2c(data_0210afe0, &arr, idx + 4, &t4);
                func_0206c784(&t4);
                idx += 5;
                if (e->f8 != 0) {
                    e->fc = 0;
                    func_0206c61c(&e->f10, &data_0210afd8);
                }
            }
        }
        func_0206c61c(out, &arr);
        ret = TRUE;
        func_0206c784(&arr);
    }
    return ret;
}
#pragma thumb reset
