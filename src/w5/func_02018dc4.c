#include <nitro/types.h>
typedef struct { u32 v; } UnkHash;
typedef struct UnkObj_02018dc4 {
    void (**vt)(struct UnkObj_02018dc4 *);
} UnkObj_02018dc4;
typedef struct {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_02018dc4 *f40;
} UnkStruct_02018dc4;
typedef struct { u8 pad0[0xb18]; u32 fb18; } UnkStruct_027e0064;
extern u8 data_021047d8[];
extern u8 data_02114cf8;
extern UnkStruct_027e0064 *data_027e0064;
extern char data_02104814[];
extern void *data_021145cc;
u32 func_0203b000(UnkHash *h, const char *s);
void func_02005aac(void *, UnkHash);
void func_0200ef00(void *);
void func_02038344(void *);

#pragma thumb on
UnkStruct_02018dc4 *func_02018dc4(UnkStruct_02018dc4 *p) {
    UnkHash h;
    p->vt = data_021047d8;
    data_02114cf8 = 0;
    if (data_027e0064->fb18 != 0) {
        if (p->f40 != NULL) {
            p->f40->vt[1](p->f40);
        }
        p->f40 = NULL;
        h.v = func_0203b000(&h, data_02104814);
        func_02005aac(data_021145cc, h);
    }
    func_0200ef00(p);
    func_02038344(p);
    return p;
}
#pragma thumb reset
