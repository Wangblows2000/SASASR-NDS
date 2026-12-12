// cc: 2.0/sp2p3
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkVObj_0205f468 {
    virtual void v0();
    virtual void v1();
};

struct UnkObj_0205f468 {
    void *vt;
    u32 f4;
    u32 f8;
};

struct UnkObj2_0205f468;

extern "C" {

extern u8 data_0210a6e8[];
extern u8 data_0210a70c[];

void *func_0206032c(u32 size);
BOOL func_02060344(UnkObj_0205f468 *o, void *a);
void *func_0205f6b4(u32 size);
UnkObj2_0205f468 *func_0205f6cc(void *p);
BOOL func_0205f438(UnkObj2_0205f468 *o2, UnkObj_0205f468 *o, void *b);
void func_0205f6fc(UnkObj2_0205f468 *o2);
void func_0205f6c0(UnkObj2_0205f468 *o2);

static inline UnkObj_0205f468 *Base_0205f468(UnkObj_0205f468 *o) {
    o->vt = data_0210a6e8;
    o->f4 = 0;
    o->f8 = 0;
    return o;
}

static inline UnkObj_0205f468 *Derived_0205f468(UnkObj_0205f468 *o) {
    Base_0205f468(o);
    o->vt = data_0210a70c;
    return o;
}

UnkObj2_0205f468 *func_0205f468(void *a, void *b) {
    UnkObj_0205f468 *o;
    UnkObj2_0205f468 *o2;
    o = (UnkObj_0205f468 *)func_0206032c(0x14);
    if (o != NULL) {
        o = Derived_0205f468(o);
    }
    if (o == NULL) {
        return 0;
    }
    if (!func_02060344(o, a)) {
        if (o != NULL) {
            ((UnkVObj_0205f468 *)o)->v1();
        }
        return 0;
    }
    o2 = (UnkObj2_0205f468 *)func_0205f6b4(0xd4);
    if (o2 != NULL) {
        o2 = func_0205f6cc(o2);
    }
    if (!func_0205f438(o2, o, b)) {
        if (o2 != NULL) {
            func_0205f6fc(o2);
            func_0205f6c0(o2);
        }
        return 0;
    }
    return o2;
}

}
