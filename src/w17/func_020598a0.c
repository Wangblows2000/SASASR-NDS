// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_020598a0 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15();
    virtual void v16(); /* 0x58 */
    u8 pad4[0x24];
    s32 f28;
};

extern "C" {
extern u8 data_021098c8[];
extern u8 data_02109934[];
void func_0205949c(UnkObj_020598a0 *o);
s32 func_0205603c(void *p);

UnkObj_020598a0 *func_020598a0(UnkObj_020598a0 *o) {
    func_0205949c(o);
    *(void **)o = data_021098c8;
    o->v16();
    o->f28 = func_0205603c(data_02109934);
    return o;
}
}

#pragma thumb reset
