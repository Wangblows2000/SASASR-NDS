#include <nitro/types.h>

#pragma thumb on

extern u8 data_02107e88[];
extern u8 data_021145c4[];
extern u8 data_0210320c[];
extern u8 data_027e0188[];

typedef struct {
    void *vt;
    u8 pad4[0x1c];
    void *f20;
} UnkStruct_0203bb5c;

void func_020051b0(void *, void *);
void func_02039bd8(void *, void *);
void func_02038344(void *);

UnkStruct_0203bb5c *func_0203bb5c(UnkStruct_0203bb5c *p) {
    p->vt = data_02107e88;
    if (p->f20 != NULL) {
        func_020051b0(*(void **)data_021145c4, p->f20);
    }
    p->vt = data_0210320c;
    func_02039bd8(*(void **)data_027e0188, p);
    func_02038344(p);
    return p;
}

#pragma thumb reset
