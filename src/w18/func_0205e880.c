// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkBuf_0205e880 {
    u8 data[0x18];
};

struct UnkVisitor_0205e880 {
    void *vtbl;
};

struct UnkObj_0205e880 {
    virtual void v0(UnkBuf_0205e880 *buf);
    virtual void v1(UnkVisitor_0205e880 *v);
};

extern "C" {

extern u8 data_0210a4c8[];

void func_0205e58c(UnkVisitor_0205e880 *v, UnkBuf_0205e880 *buf);

void func_0205e880(UnkObj_0205e880 *o) {
    UnkBuf_0205e880 buf;
    UnkVisitor_0205e880 v;
    v.vtbl = data_0210a4c8;
    o->v0(&buf);
    func_0205e58c(&v, &buf);
    o->v1(&v);
}

}

#pragma thumb reset
