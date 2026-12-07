// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0205c298 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16();
    virtual BOOL v17(u8 b);
};

struct UnkStruct_0205c298 {
    u8 pad0[0xa8];
    u8 fa8;
    u8 pad_a9[0xcc - 0xa9];
    UnkObj_0205c298 *fcc;
    void *fd0;
    s32 fd4;
};

extern "C" {

void func_0205b960(UnkStruct_0205c298 *p, u8 b);
u32 func_02058a54(UnkObj_0205c298 *o);
u32 func_0205990c(void *o);
void func_02059910(void *o, u8 b);

BOOL func_0205c298(UnkStruct_0205c298 *p, u8 b) {
    func_0205b960(p, b);
    if (p->fd4 == 1) {
        if (p->fcc != NULL) {
            switch (func_02058a54(p->fcc)) {
            case 0:
            case 1:
            case 2:
                p->fa8 = b;
                if (p->fcc->v17(b)) {
                    return TRUE;
                }
                break;
            case 4:
            case 6:
                return TRUE;
            case 3:
            case 5:
                break;
            }
        }
    } else if (p->fd4 == 2) {
        if (p->fd0 != NULL) {
            switch (func_0205990c(p->fd0)) {
            case 0:
            case 1:
            case 2:
            case 10:
                func_02059910(p->fd0, b);
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                break;
            }
        }
    }
    return FALSE;
}

}

#pragma thumb reset
