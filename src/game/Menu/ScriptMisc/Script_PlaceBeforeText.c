// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

struct UnkObj_020539a4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c();
    virtual void v1d(s32 a);   /* 0x74 */
    virtual void v1e(); virtual void v1f(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual void v23();        /* 0x8c */
};

typedef struct { u8 pad[0xc]; s32 fc; } UnkNode_020539a4;

extern "C" {
extern u8 gUiSceneManager[];
UnkObj_020539a4 *UiSceneManager_FindObject(void *mgr, s32 id);
u32 UiText_GetLineWidth(UnkObj_020539a4 *o);
UnkNode_020539a4 *UiKeyframeTrack_FindKeyframeForEdit(void *p, s32 k);
float _ffltu(u32 v);
s32 FX_Div(s32 a, s32 b);

void Script_PlaceBeforeText(s32 p0, UnkStruct_w15arg *p1) {
    s32 *v = p1->val;
    s32 id2 = v[2];
    s32 id1 = v[0];
    s32 k2 = v[3];
    s32 k1 = v[1];
    u32 y = p1->mode > 4 ? v[4] : 0;
    UnkObj_020539a4 *o1 = UiSceneManager_FindObject(gUiSceneManager, id1);
    u32 x = UiText_GetLineWidth(o1);
    s32 base = UiKeyframeTrack_FindKeyframeForEdit(*(void **)((u8 *)o1 + 0xd4), k1)->fc;
    UnkObj_020539a4 *o2 = UiSceneManager_FindObject(gUiSceneManager, id2);
    UnkNode_020539a4 *n2 = UiKeyframeTrack_FindKeyframeForEdit(*(void **)((u8 *)o2 + 0xd4), k2);
    float f;
    s32 i;
    if (x != 0) {
        f = 0.5f + _ffltu(x << 12);
    } else {
        f = _ffltu(x << 12) - 0.5f;
    }
    i = FX_Div((s32)f, 1 << 20);
    i = i + FX_Div((u32)(1 << 20) >> 4, 1 << 20);
    if (y != 0) {
        f = 0.5f + _ffltu(y << 12);
    } else {
        f = _ffltu(y << 12) - 0.5f;
    }
    n2->fc = base - i - FX_Div((s32)f, 1 << 20);
    o2->v23();
    o2->v1d(0);
}
}

#pragma thumb reset
