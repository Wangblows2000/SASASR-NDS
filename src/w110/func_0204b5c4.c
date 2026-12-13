#include <nitro/types.h>

typedef struct {
    s32 a;
    s32 type;
} UnkVar_0204b5c4;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    UnkVar_0204b5c4 f10;
} UnkEnt_0204b5c4;

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8[1];
} UnkObj_0204b5c4;

extern UnkEnt_0204b5c4 data_02118670[16];
extern UnkObj_0204b5c4 *data_021184d8[6];
extern UnkVar_0204b5c4 data_0210afd8;
extern void *data_02118480;
extern u8 data_02118498[];
extern void *data_021145cc;
extern u32 data_02118484;
extern s32 data_02118490;
void func_0206c61c(void *dst, UnkVar_0204b5c4 *src);
void func_02054568(void *, s32);
void func_02053fac(void *, void *);
void func_02005c60(void *, u32, s32);
BOOL func_02005ed0(void *, u32);
void func_02005aac(void *, u32);

#pragma thumb on
BOOL func_0204b5c4(void) {
    s32 i;
    s32 j;
    s32 k;
    for (i = 0; i < 6; i++) {
        s32 a;
        j = 0;
        a = data_021184d8[i]->f0;
        for (; j < 6; j++) {
            s32 b = data_021184d8[j]->f0;
            if (a == b) {
                for (k = 0; k < 16; k++) {
                    UnkEnt_0204b5c4 *e = &data_02118670[k];
                    if (e->fc != 0 && e->f8 == b) {
                        e->fc = 0;
                        func_0206c61c(&e->f10, &data_0210afd8);
                    }
                }
                func_02054568(data_021184d8[j]->f8, 0);
                data_021184d8[j]->f0 = 0;
            }
        }
    }
    if (data_02118480 != NULL) {
        func_02053fac(data_02118498, data_02118480);
        func_02005c60(data_021145cc, data_02118484, data_02118490);
        if (func_02005ed0(data_021145cc, data_02118484)) {
            func_02005aac(data_021145cc, data_02118484);
        }
        data_02118480 = NULL;
    }
    return TRUE;
}
#pragma thumb reset
