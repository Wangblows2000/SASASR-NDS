// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_02057aa0 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10();
    virtual void v11(void *a, void *b); /* 0x44 */
    u8 pad4[0x7c];
    void **f80;
    void **f84;
    u8 pad88[0x54];
    u8 fdc;
};

static inline void *getA_02057aa0(UnkObj_02057aa0 *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f80 == NULL) return NULL;
    return o->f80[i];
}
static inline void *getB_02057aa0(UnkObj_02057aa0 *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f84 == NULL) return NULL;
    return o->f84[i];
}

extern "C" {
void func_02056238(void *p);
void func_020561fc(void *p);
void func_02056220(void *p);

s32 func_02057aa0(UnkObj_02057aa0 *o, u32 i) {
    void *a = getA_02057aa0(o, i);
    void *b;
    if (a == NULL) {
        return 1;
    }
    b = getB_02057aa0(o, i);
    if (b == NULL) {
        return 1;
    }
    func_02056238(a);
    func_02056238(b);
    o->v11(a, b);
    func_020561fc(a);
    func_020561fc(b);
    func_02056220(a);
    func_02056220(b);
    return 0;
}
}

#pragma thumb reset
