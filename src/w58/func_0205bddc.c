// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w18/vobj.h"

#pragma thumb on

struct UnkObj_0205bddc {
    W18_VTABLE
};

struct UnkStruct_0205bddc {
    u8 pad0[0x68];
    void *f68;
    u8 pad6c[0xcc - 0x6c];
    UnkObj_0205bddc *fcc;
    UnkObj_0205bddc *fd0;
    s32 fd4;
    u8 fd8;
};

extern "C" {

s32 func_0205b8e8(UnkStruct_0205bddc *p);
s32 func_02057d74(void *mgr, UnkObj_0205bddc *o);
s32 func_02058544(void *mgr, UnkObj_0205bddc *o);

static inline s32 Release_0205bddc(UnkStruct_0205bddc *p) {
    s32 e;
    if (p->fd0 == NULL) {
        return 1;
    }
    e = p->fd0->v32();
    if (e != 0) {
        if (e == 0x16) {
            return 0x16;
        }
        return 1;
    }
    e = func_02058544(p->f68, p->fd0);
    if (e != 0) {
        if (e == 0x14) {
            return 0x13;
        }
        return 1;
    }
    p->fd0 = 0;
    p->fd4 = 0;
    return 0;
}

s32 func_0205bddc(UnkStruct_0205bddc *p) {
    if (func_0205b8e8(p)) {
        return 1;
    }
    if (p->fd4 == 1) {
        if (p->fcc != NULL) {
            if (p->fcc->v16()) {
                return 1;
            }
            if (p->fcc != NULL && !p->fcc->v34()) {
                if (!func_02057d74(p->f68, p->fcc)) {
                    p->fcc = 0;
                    p->fd4 = 0;
                }
            }
        }
    } else if (p->fd4 == 2) {
        if (p->fd0 != NULL) {
            s32 r;
            if (p->fd0->v16()) {
                return 1;
            }
            r = Release_0205bddc(p);
            if (r != 0) {
                if (r == 0x16 || r == 0x13) {
                    p->fd8 = 1;
                    return 0;
                }
                return 1;
            }
        }
    }
    return 0;
}

}

#pragma thumb reset
