#include <nitro/types.h>

#pragma thumb on

extern u8 data_02104f50[];
extern u8 data_021145c4[];
extern u8 data_027e0188[];

typedef struct UnkObj_0201f5a4 {
    void (**vt)(struct UnkObj_0201f5a4 *);
} UnkObj_0201f5a4;

typedef struct {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_0201f5a4 *f40;
    u8 pad44[0x18];
    void *f5c;
    void *f60;
} UnkStruct_0201f5a4;

void func_020051b0(void *, void *);
void func_02039ba4(void *, void *);
void func_0200ef00(void *);
void func_02038344(void *);

UnkStruct_0201f5a4 *func_0201f5f8(UnkStruct_0201f5a4 *p) {
    p->vt = data_02104f50;
    if (p->f5c != NULL) {
        func_020051b0(*(void **)data_021145c4, p->f5c);
    }
    if (p->f60 != NULL) {
        func_020051b0(*(void **)data_021145c4, p->f60);
    }
    func_02039ba4(*(void **)data_027e0188, p->f40);
    if (p->f40 != NULL) {
        p->f40->vt[1](p->f40);
    }
    p->f40 = NULL;
    func_0200ef00(p);
    func_02038344(p);
    return p;
}

#pragma thumb reset
