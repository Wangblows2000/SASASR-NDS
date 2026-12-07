// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w18/vobj.h>

#pragma thumb on

struct UnkObj_0205e118 {
    W18_VTABLE
};

struct UnkStruct_02118b74 {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    void *f4;
};

extern "C" {

extern UnkStruct_02118b74 data_02118b74;
extern u32 data_0210a13c;
extern u32 data_0210a23c;

UnkObj_0205e118 *func_02058348(void *mgr, const char *name);
u32 func_02058f98(UnkObj_0205e118 *o);
void *func_02058150(void *mgr, const char *name);
void func_020595ac(UnkObj_0205e118 *o, void *r);

s32 func_0205e118(const char *name, const char *sub, BOOL flag) {
    UnkObj_0205e118 *o;
    void *r;
    if (data_02118b74.f4 == NULL) {
        return 1;
    }
    o = func_02058348(data_02118b74.f4, name);
    if (o != NULL && (data_0210a13c == func_02058f98(o) || data_0210a23c == func_02058f98(o))) {
        r = func_02058150(data_02118b74.f4, sub);
        if (r != NULL) {
            func_020595ac(o, r);
        }
        if (flag) {
            o->v16();
            return o->v15();
        } else {
            return o->v15();
        }
    }
    return 1;
}

}

#pragma thumb reset
