#include <nitro/types.h>

#pragma thumb on

extern u8 data_02107fe0[];

typedef struct {
    void *vt;
    u8 pad4[0x40];
    void *f44;
} UnkStruct_0203ddc0;

void func_0203d4d8(void *);
void func_02038344(void *);
void func_0203d2d8(void *);

UnkStruct_0203ddc0 *func_0203ddc0(UnkStruct_0203ddc0 *p) {
    void *x;
    p->vt = data_02107fe0;
    x = p->f44;
    if (x != NULL) {
        if (x != NULL) {
            func_0203d4d8(x);
            func_02038344(x);
        }
        p->f44 = NULL;
    }
    func_0203d2d8(p);
    func_02038344(p);
    return p;
}

#pragma thumb reset
