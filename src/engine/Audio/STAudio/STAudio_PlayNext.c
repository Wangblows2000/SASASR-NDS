// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w18/vobj.h>

#pragma thumb on

struct UnkObj_0205e0b4 {
    W18_VTABLE
};

struct UnkStruct_02118b74 {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    void *f4;
};

extern "C" {

extern UnkStruct_02118b74 sOwnsSramMemory;
extern u32 gSounderTypeId;
extern u32 gSounderGroupTypeId;

UnkObj_0205e0b4 *iSAL1_AudioManager_FindSceneItem(void *mgr, const char *name);
u32 iSAL1_Item_GetTypeId(UnkObj_0205e0b4 *o);
void *iSAL1_AudioManager_FindGroup(void *mgr, const char *name);
void iSAL1_PlaybackItem_SetGroup(UnkObj_0205e0b4 *o, void *r);

s32 STAudio_PlayNext(const char *name, const char *sub) {
    UnkObj_0205e0b4 *o;
    void *r;
    if (sOwnsSramMemory.f4 == NULL) {
        return 1;
    }
    o = iSAL1_AudioManager_FindSceneItem(sOwnsSramMemory.f4, name);
    if (o != NULL && (gSounderTypeId == iSAL1_Item_GetTypeId(o) || gSounderGroupTypeId == iSAL1_Item_GetTypeId(o))) {
        r = iSAL1_AudioManager_FindGroup(sOwnsSramMemory.f4, sub);
        if (r != NULL) {
            iSAL1_PlaybackItem_SetGroup(o, r);
        }
        return o->v26();
    }
    return 1;
}

}

#pragma thumb reset
