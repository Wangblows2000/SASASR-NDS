// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>
typedef struct { u32 v; } UnkHash;
typedef struct VCls38 { void (**vt)(); } VCls38;
typedef struct UnkClass_02022b34 {
    u8 pad[0xc];
    s32 fc;
    u32 f10;
    VCls38 *f14[1];
} UnkClass_02022b34;
extern u32 data_02114ce4;
extern UnkHash data_02114ce8;
extern char data_021046f8[];
extern void *data_027e0060;
extern u8 *data_027e0064;
u32 func_0203b000(UnkHash *, const char *);
u8 *func_0200f718(void *, u32);
void func_02022d3c(void *, s32);
#pragma thumb on
static inline UnkHash getHash(void) {
    if (!(data_02114ce4 & 1)) {
        data_02114ce8.v = func_0203b000(&data_02114ce8, data_021046f8);
        data_02114ce4 |= 1;
    }
    return data_02114ce8;
}
void func_02022b34(UnkClass_02022b34 *p) {
    u8 *r;
    s32 i;
    r = func_0200f718(data_027e0060, getHash().v);
    if (r != NULL) {
        *(u32 *)(data_027e0064 + 0xbe4) = *(u32 *)(r + 0x68);
    }
    for (i = 0; i < p->fc; i++) {
        p->f14[i]->vt[14](p->f14[i], 0);
    }
    func_02022d3c(p, 1);
}
#pragma thumb reset
