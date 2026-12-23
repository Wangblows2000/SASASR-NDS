// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct Item_02058818 {
    virtual void v00(); virtual void v01();
    virtual void v02(s32 a); /* 0x08 */
};

struct Obj_02058818 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void v29(s32 a); /* 0xa4 */
    virtual void v2a(s32 a); /* 0xa8 */
    u8 pad4[0x5c];
    Item_02058818 **items; /* 0x60 */
    s32 n;                 /* 0x64 */
};

extern "C" BOOL iSAL1_AudioManager_UpdateSceneItems(Obj_02058818 *o, s32 a) {
    u8 fail = FALSE;
    void *ep = 0;
    s32 i;
    o->v29(3);
    for (i = 0; i < o->n; i++) {
        o->items[i]->v02(a);
    }
    o->v2a(3);
    if (ep != 0) {
        fail = TRUE;
    }
    return fail ? TRUE : FALSE;
}

#pragma thumb reset
