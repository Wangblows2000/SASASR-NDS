// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkObj_0200d608 {
    void (**vt)(struct UnkObj_0200d608 *);
} UnkObj_0200d608;

typedef struct {
    u8 active;
    u8 pad1[3];
    u32 count;
    u8 pad8[0x20];
    UnkObj_0200d608 *f28;
    UnkObj_0200d608 *f2c[5];
    UnkObj_0200d608 *f40[5];
    UnkObj_0200d608 *f54[8];
    UnkObj_0200d608 *f74[5][8];
} UnkStruct_0200d608;

void func_0200d754(UnkStruct_0200d608 *p);
void func_0203f118(void *);
void func_0203f1b8(void *);

void func_0200d608(UnkStruct_0200d608 *p) {
    s32 i;
    s32 j;
    s32 k;
    if (p->active) {
        func_0200d754(p);
    }
    if (p->f28 != NULL) {
        func_0203f118(p->f28);
    }
    for (j = 0; j < 8; j++) {
        if (p->f54[j] != NULL) {
            func_0203f1b8(p->f54[j]);
        }
    }
    for (i = 0; i < 5; i++) {
        if (p->f2c[i] != NULL) {
            func_0203f118(p->f2c[i]);
        }
        if (p->f40[i] != NULL) {
            func_0203f118(p->f40[i]);
        }
        for (k = 0; k < 8; k++) {
            if (p->f74[i][k] != NULL) {
                func_0203f1b8(p->f74[i][k]);
            }
        }
    }
}

#pragma thumb reset
