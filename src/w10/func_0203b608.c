#include <nitro/types.h>

#pragma thumb on

extern u8 data_02107d60[];
extern u8 data_021145c4[];
extern u8 data_027e0188[];

typedef struct UnkObj_0203b608 {
    void (**vt)(struct UnkObj_0203b608 *);
} UnkObj_0203b608;

typedef struct {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_0203b608 *f40;
    u8 pad44[0x10];
    void *f54[7];
    void *f70[7];
} UnkStruct_0203b608;

void func_020051b0(void *, void *);
void func_02039ba4(void *, void *);
void func_0200ef00(void *);

UnkStruct_0203b608 *func_0203b608(UnkStruct_0203b608 *p) {
    int i;
    p->vt = data_02107d60;
    for (i = 0; i < 7; i++) {
        if (p->f54[i] != NULL) {
            func_020051b0(*(void **)data_021145c4, p->f54[i]);
        }
    }
    for (i = 0; i < 7; i++) {
        if (p->f70[i] != NULL) {
            func_020051b0(*(void **)data_021145c4, p->f70[i]);
        }
    }
    func_02039ba4(*(void **)data_027e0188, p->f40);
    if (p->f40 != NULL) {
        p->f40->vt[1](p->f40);
    }
    p->f40 = NULL;
    func_0200ef00(p);
    return p;
}

#pragma thumb reset
