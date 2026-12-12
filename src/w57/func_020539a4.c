// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

struct UnkObj_020539a4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c();
    virtual void v1d(s32 a);   /* 0x74 */
    virtual void v1e(); virtual void v1f(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual void v23();        /* 0x8c */
};

typedef struct { u8 pad[0xc]; s32 fc; } UnkNode_020539a4;

extern "C" {
extern u8 data_02118c0c[];
UnkObj_020539a4 *func_02064be8(void *mgr, s32 id);
u32 func_02066600(UnkObj_020539a4 *o);
UnkNode_020539a4 *func_0206289c(void *p, s32 k);
float _ffltu(u32 v);
s32 func_020cd8e8(s32 a, s32 b);

void func_020539a4(s32 p0, UnkStruct_w15arg *p1) {
    s32 *v = p1->val;
    s32 id2 = v[2];
    s32 id1 = v[0];
    s32 k2 = v[3];
    s32 k1 = v[1];
    u32 y = p1->mode > 4 ? v[4] : 0;
    UnkObj_020539a4 *o1 = func_02064be8(data_02118c0c, id1);
    u32 x = func_02066600(o1);
    s32 base = func_0206289c(*(void **)((u8 *)o1 + 0xd4), k1)->fc;
    UnkObj_020539a4 *o2 = func_02064be8(data_02118c0c, id2);
    UnkNode_020539a4 *n2 = func_0206289c(*(void **)((u8 *)o2 + 0xd4), k2);
    float f;
    s32 i;
    if (x != 0) {
        f = 0.5f + _ffltu(x << 12);
    } else {
        f = _ffltu(x << 12) - 0.5f;
    }
    i = func_020cd8e8((s32)f, 1 << 20);
    i = i + func_020cd8e8((u32)(1 << 20) >> 4, 1 << 20);
    if (y != 0) {
        f = 0.5f + _ffltu(y << 12);
    } else {
        f = _ffltu(y << 12) - 0.5f;
    }
    n2->fc = base - i - func_020cd8e8((s32)f, 1 << 20);
    o2->v23();
    o2->v1d(0);
}
}

#pragma thumb reset
