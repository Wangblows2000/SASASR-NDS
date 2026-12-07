// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02103c84[];
extern u8 data_0210320c[];
extern u8 data_027e0188[];

typedef struct UnkObj_0200e20c {
    void (**vt)(struct UnkObj_0200e20c *);
    u8 pad4[0x24];
    u8 f28;
} UnkObj_0200e20c;

typedef struct {
    void *vt;
    u8 pad4[0xc];
    UnkObj_0200e20c *f10;
} UnkStruct_0200e20c;

void func_0203ebb4(void);
void func_0203f1b8(void *);
void func_02039bd8(void *, void *);
void func_02038344(void *);

UnkStruct_0200e20c *func_0200e20c(UnkStruct_0200e20c *p) {
    p->vt = data_02103c84;
    func_0203ebb4();
    if (p->f10 != NULL) {
        p->f10->f28 = 0;
        p->f10->vt[3](p->f10);
        func_0203f1b8(p->f10);
        p->f10 = NULL;
    }
    p->vt = data_0210320c;
    func_02039bd8(*(void **)data_027e0188, p);
    func_02038344(p);
    return p;
}

#pragma thumb reset
