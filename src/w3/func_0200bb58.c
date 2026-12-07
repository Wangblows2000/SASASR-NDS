// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210396c[];
extern u8 data_021031d8[];
extern u8 data_02118c0c[];

typedef struct {
    void *vt;
    void *owner;
} UnkSub_0200bb58;

typedef struct {
    void *vt;
    u8 pad4[4];
    s32 f8;
    UnkSub_0200bb58 sub;
    u8 pad14[8];
    void *f1c;
    u8 f20;
} UnkStruct_0200bb58;

void *func_02064be8(void *mgr, u32 id);
void func_02064bf8(void *mgr, u32 id, void *listener);
void func_02064aa0(void *mgr, u32 id, u32 id2, s32 n);
void func_02064ba8(void *mgr, u32 id, s32 n);

static inline u32 GetId(void) { return 0xc60fe87a; }

UnkStruct_0200bb58 *func_0200bb58(UnkStruct_0200bb58 *p) {
    UnkSub_0200bb58 *sub;
    void *mgr;
    u32 id;
    s32 zero;
    p->vt = data_0210396c;
    sub = &p->sub;
    sub->vt = data_021031d8;
    sub->owner = (u8 *)p + 0x14;
    id = GetId();
    mgr = data_02118c0c;
    zero = 0;
    p->f20 = zero;
    p->f1c = func_02064be8(mgr, id);
    p->f8 = zero - 1;
    func_02064bf8(mgr, 0x522b6cb5, &p->sub);
    func_02064aa0(mgr, id, 0x76dbcf18, 1);
    func_02064ba8(mgr, id, 1);
    return p;
}

#pragma thumb reset
