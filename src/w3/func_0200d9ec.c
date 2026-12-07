// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02103b38[];
extern void *data_02115168;
extern u8 data_0210320c[];
extern u8 data_027e0188[];

void func_0200d608(void *);
void func_02038344(void *);
void func_0203b23c(void *);
void func_02039bd8(void *, void *);

typedef struct {
    void *vt;
    u8 pad4[0xc];
    void *f10;
} UnkStruct_0200d9ec;

UnkStruct_0200d9ec *func_0200d9ec(UnkStruct_0200d9ec *p) {
    void *o;
    p->vt = data_02103b38;
    o = p->f10;
    if (o != NULL) {
        func_0200d608(o);
        func_02038344(o);
    }
    func_0203b23c(data_02115168);
    p->vt = data_0210320c;
    func_02039bd8(*(void **)data_027e0188, p);
    func_02038344(p);
    return p;
}

#pragma thumb reset
