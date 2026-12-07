// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_02059cac {
    virtual void v00();
    virtual void v01();
    virtual void v02(); /* 0x08 */
};

struct UnkOwner_02059cac {
    u8 pad0[0x94];
    UnkObj_02059cac *f94;
};

extern "C" {
extern u8 data_0210996c[];
extern u8 data_02109980[];
void *func_020567ac(s32 a, s32 size, s32 b);

BOOL func_02059cac(UnkOwner_02059cac *o) {
    UnkObj_02059cac *p;
    if (o->f94 != 0) {
        o->f94->v00();
        o->f94 = 0;
    }
    p = (UnkObj_02059cac *)func_020567ac(4, 1, 0);
    if (p != 0) {
        *(void **)p = data_0210996c;
        p->v02();
        *(void **)p = data_02109980;
        p->v02();
    }
    BOOL ret;
    o->f94 = p;
    ret = FALSE;
    if (p == 0) {
        ret = TRUE;
    }
    return ret;

}
}

#pragma thumb reset
