// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0205d13c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual BOOL v23();
};

struct UnkData_0205d13c {
    u8 pad0[0x28];
    UnkObj_0205d13c *f28;
};

struct UnkNode_0205d13c {
    UnkData_0205d13c *data;
    UnkNode_0205d13c *next;
};

struct UnkStruct_0205d13c {
    u8 pad0[0x7c];
    s32 f7c;
    u8 pad80[0xa9 - 0x80];
    u8 fa9;
    u8 pad_aa[0xac - 0xaa];
    u32 fac;
    UnkNode_0205d13c *head;
    UnkNode_0205d13c *cur;
    UnkNode_0205d13c *prev;
    s32 fbc;
    u8 fc0;
    u8 pad_c1[0xc8 - 0xc1];
    s32 fc8;
};

#define W18_ITER_T UnkStruct_0205d13c
#define W18_NODE_T UnkNode_0205d13c
#define W18_DATA_T UnkData_0205d13c
#include <w18/iterlist.h>

extern "C" {

BOOL iSAL2_SounderGroup_IsPlaying(UnkStruct_0205d13c *p) {
    if (p->f7c == 1) {
        if (p->fa9 == 1) {
            return TRUE;
        }
        if (p->fc8 == 3 && p->fc0 == 1) {
            return TRUE;
        }
        W18Iter_Reset(p);
        while (W18Iter_Next(p)) {
            UnkData_0205d13c *d = W18Iter_Get(p);
            if (d != NULL && d->f28 != NULL && d->f28->v23()) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

}

#pragma thumb reset
