// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkSrc_02066600 {
    virtual void v0(char **out);
};
typedef struct {
    u8 pad0[0x14];
    void *f14;
    char *f18;
} UnkRec_02066600;
typedef struct {
    u8 pad0[0x11c];
    UnkSrc_02066600 *f11c;
    UnkRec_02066600 *f120;
} UnkObj_02066600;
extern "C" void func_02066130(u16 *d, const char *s);
extern "C" void func_02061500(void *b, void *k, u16 *s);
extern u16 data_02118c8c[];
extern u8 data_02118bd4[];
#pragma thumb on
extern "C" void func_02066600(UnkObj_02066600 *o) {
    char buf[0x400];
    char *p;
    if (o->f11c != 0) {
        p = buf;
        o->f11c->v0(&p);
        func_02066130(data_02118c8c, p);
    } else {
        func_02066130(data_02118c8c, o->f120->f18);
    }
    func_02061500(data_02118bd4, o->f120->f14, data_02118c8c);
}
#pragma thumb reset
