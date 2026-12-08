// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/textobj.h>

#pragma thumb on
extern "C" BOOL func_02061958(W19TextObj *o, void *a, u32 key) {
    u8 buf[0x38];
    W19TblEnt *e = func_02062810(o->fd4, key);
    if (e == NULL) {
        return FALSE;
    }
    func_020628c0(o->fd4, a, buf, e->f4, o->f58, o->fcf);
    o->fcc = o->f4e;
    return TRUE;
}
#pragma thumb reset
