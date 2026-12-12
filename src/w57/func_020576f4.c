// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    s32 fc;
    u8 pad10[0x1c];
    s32 f2c;
} UnkCfg_020576f4;

struct UnkObj_020576f4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10();
    virtual void v11(void *a, void *b); /* 0x44 */
    u8 pad4[0x7c];
    void **f80;
    void **f84;
    u8 pad88[0x48];
    void *fd0;
    u8 padd4[4];
    void *fd8;
    u8 fdc;
    u8 paddd[3];
    s32 fe0;
};

extern "C" {
extern UnkCfg_020576f4 data_02109308;
void func_02056238(void *p);
void func_02056220(void *p);
void func_020560f8(void *p, s32 a, s32 b);
BOOL func_020564f4(s32 hash);

s32 func_020576f4(UnkObj_020576f4 *o) {
    u8 i;
    if (o->fe0 != 2) {
        return 1;
    }
    if (o->fd8 == NULL) {
        return 1;
    }
    if (o->fd0 == NULL) {
        return 1;
    }
    for (i = 0; i < o->fdc; i++) {
        o->v11(o->f80[i], o->f84[i]);
        func_02056238(o->f84[i]);
        func_020560f8(o->f84[i], 0, 0);
        func_02056220(o->f84[i]);
        func_02056238(o->f80[i]);
        func_020560f8(o->f80[i], 0, 0);
        func_02056220(o->f80[i]);
    }
    func_02056238(o->fd8);
    func_02056238(o->fd0);
    o->v11(o->fd8, o->fd0);
    func_020564f4(data_02109308.fc);
    func_020564f4(data_02109308.f2c);
    func_02056220(o->fd8);
    func_02056220(o->fd0);
    return 0;
}
}

#pragma thumb reset
