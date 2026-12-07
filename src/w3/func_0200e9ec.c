// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v; } UnkHash;

typedef struct UnkObj_0200e9ec {
    void (**vt)(struct UnkObj_0200e9ec *);
} UnkObj_0200e9ec;

typedef struct {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_0200e9ec *f40;
} UnkStruct_0200e9ec;

extern u8 data_02103de0[];
extern char data_02103e48[];
extern void *data_021145cc;
extern u32 data_0211461c;

u32 func_0203b000(UnkHash *h, const char *s);
void func_02005aac(void *, UnkHash);
void func_0200ef00(void *);
void func_02038344(void *);

UnkStruct_0200e9ec *func_0200e9ec(UnkStruct_0200e9ec *p) {
    UnkHash h;
    p->vt = data_02103de0;
    if (p->f40 != NULL) {
        p->f40->vt[1](p->f40);
    }
    p->f40 = NULL;
    h.v = func_0203b000(&h, data_02103e48);
    func_02005aac(data_021145cc, h);
    data_0211461c = 0;
    func_0200ef00(p);
    func_02038344(p);
    return p;
}

#pragma thumb reset
