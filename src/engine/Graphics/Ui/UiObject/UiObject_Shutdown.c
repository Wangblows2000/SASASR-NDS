// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct Obj_02063404 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e();
    virtual void v0f(); /* 0x3c */
    virtual void v10();
    virtual void v11(); /* 0x44 */
};

extern "C" void UiObject_Shutdown(Obj_02063404 *o) {
    o->v0f();
    o->v11();
}

#pragma thumb reset
