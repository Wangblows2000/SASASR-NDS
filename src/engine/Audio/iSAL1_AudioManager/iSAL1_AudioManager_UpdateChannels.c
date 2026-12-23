// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/obj57.h"

#pragma thumb on

struct UnkElem_0205863c {
    virtual void v00();
    virtual void v01();
    virtual void v02(s32 a);
};

struct UnkObj_0205863c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual BOOL v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void v29(s32 k);
    virtual void v2a(s32 k);
    u8 pad4[0x2c];
    PtrSet_w17 set[5];
    u8 pad80[0x48];
    u8 fc8;
};

static inline void Update_0205863c(UnkObj_0205863c *o, s32 k, s32 a) {
    o->v29(k);
    o->set[k].cur = -1;
    while (PtrSet_w17_Next(&o->set[k], &o->set[k].cur)) {
        UnkElem_0205863c *e = (UnkElem_0205863c *)PtrSet_w17_Get(&o->set[k]);
        if (e != 0) {
            e->v02(a);
        }
    }
    o->v2a(k);
}

static inline void Update0_0205863c(UnkObj_0205863c *o, s32 a) {
    s32 i;
    o->v29(0);
    for (i = 0; i < o->set[0].count; i++) {
        ((UnkElem_0205863c *)o->set[0].arr[i])->v02(a);
    }
    o->v2a(0);
}

extern "C" {
void iSAL1_Item_Update(UnkObj_0205863c *o);

BOOL iSAL1_AudioManager_UpdateChannels(UnkObj_0205863c *o, s32 a) {
    BOOL ret;

    iSAL1_Item_Update(o);
    if (o->fc8 == 1) {
        BOOL r = o->v1e();
        if (r) {
            return r;
        }
    }
    ret = FALSE;
    {
        void *ep = 0;
        Update_0205863c(o, 2, a);
        if (ep != 0) ret = TRUE;
    }
    {
        void *ep = 0;
        Update_0205863c(o, 1, a);
        if (ep != 0) ret = TRUE;
    }
    {
        void *ep = 0;
        Update0_0205863c(o, a);
        if (ep != 0) ret = TRUE;
    }
    {
        void *ep = 0;
        Update_0205863c(o, 4, a);
        if (ep != 0) ret = TRUE;
    }
    return ret ? TRUE : FALSE;
}
}

#pragma thumb reset
