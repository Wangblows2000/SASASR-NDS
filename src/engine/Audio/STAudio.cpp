// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/STAudio.h"
#include "engine/Audio/AudioFile.h"
#include "engine/Audio/AudioFileOpen.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/AudioUtil.h"
#include "engine/Audio/AudioXmlParser.h"
#include "engine/Audio/STAudioDS.h"
#include "engine/Audio/iSAL1_AudioManager.h"
#include "engine/Audio/iSAL1_Item.h"
#include "engine/Audio/iSAL1_PlaybackItem.h"
#include "engine/Audio/iSAL2_XmlReader.h"
#include "engine/Audio/iSAudioHeap.h"
#include "game/Racer/Racer.h"

typedef struct UnkObj_w17 UnkObj_w17;
typedef struct UnkStruct_02118b74_STAudio_InitMemory UnkStruct_02118b74_STAudio_InitMemory;
typedef struct UnkStruct_02118b74_STAudio_Play UnkStruct_02118b74_STAudio_Play;
typedef struct UnkStruct_02118b74_STAudio_PlayNext UnkStruct_02118b74_STAudio_PlayNext;
typedef struct UnkStruct_02118b74_STAudio_SetFreqOffset UnkStruct_02118b74_STAudio_SetFreqOffset;
typedef struct UnkStruct_02118b74_STAudio_SetMasterAttenuation UnkStruct_02118b74_STAudio_SetMasterAttenuation;
typedef struct UnkStruct_02118b74_STAudio_SetParameter UnkStruct_02118b74_STAudio_SetParameter;
typedef struct UnkSub_0205df18 UnkSub_0205df18;

struct UnkStruct_02118b74_STAudio_InitMemory {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    void *f4;
    void *f8;
    u32 fc;
    void *f10;
    u32 f14;
};

struct UnkSub_0205df18 {
    u8 pad0[4];
    const char *f4;
};

struct UnkStruct_02118b74_STAudio_Play {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    void *f4;
};

struct UnkStruct_02118b74_STAudio_PlayNext {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    void *f4;
};

struct UnkStruct_02118b74_STAudio_SetFreqOffset {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    void *f4;
};

struct UnkStruct_02118b74_STAudio_SetMasterAttenuation {
    u8 pad0[4];
    void *f4;
};

struct UnkStruct_02118b74_STAudio_SetParameter {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    void *f4;
};

extern "C" void _ZdaPv(void *p);
extern "C" void *_Znam(u32 size);

#pragma thumb on

s32 STAudio_InitMemory(u16 a, u32 size1, u32 size2, void *buf1, void *buf2, s8 f) {
    (*(UnkStruct_02118b74_STAudio_InitMemory *)&sOwnsSramMemory).f4 = NULL;
    (*(UnkStruct_02118b74_STAudio_InitMemory *)&sOwnsSramMemory).f2 = 0;
    (*(UnkStruct_02118b74_STAudio_InitMemory *)&sOwnsSramMemory).f0 = 0;
    gAudioSramAlign = a;
    (*(UnkStruct_02118b74_STAudio_InitMemory *)&sOwnsSramMemory).fc = size1;
    if (buf1 != NULL) {
        (*(UnkStruct_02118b74_STAudio_InitMemory *)&sOwnsSramMemory).f10 = buf1;
    } else {
        (*(UnkStruct_02118b74_STAudio_InitMemory *)&sOwnsSramMemory).f10 = _Znam(size1);
        if ((*(UnkStruct_02118b74_STAudio_InitMemory *)&sOwnsSramMemory).f10 == NULL) {
            return 1;
        }
        (*(UnkStruct_02118b74_STAudio_InitMemory *)&sOwnsSramMemory).f2 = 1;
    }
    (*(UnkStruct_02118b74_STAudio_InitMemory *)&sOwnsSramMemory).f14 = size2;
    if (buf2 != NULL) {
        (*(UnkStruct_02118b74_STAudio_InitMemory *)&sOwnsSramMemory).f8 = buf2;
    } else {
        (*(UnkStruct_02118b74_STAudio_InitMemory *)&sOwnsSramMemory).f8 = _Znam(size2);
        if ((*(UnkStruct_02118b74_STAudio_InitMemory *)&sOwnsSramMemory).f8 == NULL) {
            return 1;
        }
        (*(UnkStruct_02118b74_STAudio_InitMemory *)&sOwnsSramMemory).f0 = 1;
    }
    (*(UnkStruct_02118b74_STAudio_InitMemory *)&sOwnsSramMemory).f1 = f;
    return 0;
}

struct UnkObj_0205ddf4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(void *a, u32 b, void *c, u32 d, s8 e);
    virtual void v8();
};

struct UnkStruct_02118b74_STAudio_InitManager {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    UnkObj_0205ddf4 *f4;
    void *f8;
    u32 fc;
    void *f10;
    u32 f14;
};

extern "C" {

s32 STAudio_InitManager(UnkObj_0205ddf4 *obj, const char *name, s32 n1, s32 n2) {
    char buf[0x80];
    s32 i;
    void *r;
    if (obj == NULL) {
        return 1;
    }
    (*(UnkStruct_02118b74_STAudio_InitManager *)&sOwnsSramMemory).f4 = obj;
    (*(UnkStruct_02118b74_STAudio_InitManager *)&sOwnsSramMemory).f4->v7((*(UnkStruct_02118b74_STAudio_InitManager *)&sOwnsSramMemory).f10, (*(UnkStruct_02118b74_STAudio_InitManager *)&sOwnsSramMemory).fc, (*(UnkStruct_02118b74_STAudio_InitManager *)&sOwnsSramMemory).f8, (*(UnkStruct_02118b74_STAudio_InitManager *)&sOwnsSramMemory).f14, (*(UnkStruct_02118b74_STAudio_InitManager *)&sOwnsSramMemory).f1);
    (*(UnkStruct_02118b74_STAudio_InitManager *)&sOwnsSramMemory).f4->v8();
    for (i = 0; i < n1; i++) {
        AudioUtil_SNPrintf(buf, 0x80, data_0210a3cc, i);
        r = ((void * (*)(u8, char *, UnkObj_0205ddf4 *))STAudio_CreateChannel)(i, buf, (*(UnkStruct_02118b74_STAudio_InitManager *)&sOwnsSramMemory).f4);
        if (r != NULL) {
            iSAL1_AudioManager_AddChannel((iSAL1_AudioManager *)(*(UnkStruct_02118b74_STAudio_InitManager *)&sOwnsSramMemory).f4, r);
        }
    }
    for (i = 0; i < n2; i++) {
        AudioUtil_SNPrintf(buf, 0x80, data_0210a3d8, i);
        r = ((void * (*)(u8, char *, UnkObj_0205ddf4 *))STAudio_CreateStreamer)(i, buf, (*(UnkStruct_02118b74_STAudio_InitManager *)&sOwnsSramMemory).f4);
        if (r != NULL) {
            iSAL1_AudioManager_AddStreamer((UnkObj_w17 *)(*(UnkStruct_02118b74_STAudio_InitManager *)&sOwnsSramMemory).f4, r);
        }
    }
    if ((*(UnkStruct_02118b74_STAudio_InitManager *)&sOwnsSramMemory).f4 != NULL) {
        ((void (*)(void *, const char *, u32))AudioUtil_StrNCpy)(gAudioRootPath, name, 0x40);
    }
    return 0;
}

}

s32 STAudio_StartGameHeaps(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sOwnsSramMemory) + 0x4);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x2c))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x2c));
        return t1;
    }
    return 1;
}

s32 STAudio_ClearGameHeaps(void) {
    *(u32 *)((u8 *)((u8 *)&gAudioSramAlign) + 0x8) = -1;
    *(u32 *)((u8 *)((u8 *)&sOwnsSramMemory) + 0x18) = 0;
    *(u32 *)((u8 *)((u8 *)&sOwnsSramMemory) + 0x28) = 0;
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sOwnsSramMemory) + 0x4);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x40))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x40));
        return t1;
    }
    return 1;
}

s32 STAudio_Update(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sOwnsSramMemory) + 0x4);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, p0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
        return t1;
    }
    return 1;
}

#pragma thumb reset

/* Polymorphic object with 64 vtable slots; slot N = byte offset N*4. */
#define W18_V8(a) virtual s32 v##a##0(); virtual s32 v##a##1(); virtual s32 v##a##2(); virtual s32 v##a##3(); \
    virtual s32 v##a##4(); virtual s32 v##a##5(); virtual s32 v##a##6(); virtual s32 v##a##7();
#define W18_VTABLE \
    W18_V8(0) W18_V8(1) W18_V8(2) W18_V8(3) W18_V8(4) W18_V8(5) W18_V8(6) W18_V8(7)

#pragma thumb on

struct UnkMgr_0205df18 {
    W18_VTABLE
    u8 pad4[0x5c];
    UnkSub_0205df18 f60;
};

struct UnkStruct_02118b74_STAudio_LoadXml {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    UnkMgr_0205df18 *f4;
};

extern "C" {

s32 STAudio_LoadXml(const char *name) {
    AudioFile file;
    iSAL2_XmlReader obj;
    s32 size;
    s32 got;
    UnkSub_0205df18 *sub;
    void *buf;
    s32 err;

    if ((*(UnkStruct_02118b74_STAudio_LoadXml *)&sOwnsSramMemory).f4 == NULL) {
        return 1;
    }
    (*(UnkStruct_02118b74_STAudio_LoadXml *)&sOwnsSramMemory).f4->v17();
    iSAudioHeapMan_PrintReport();
    sub = &(*(UnkStruct_02118b74_STAudio_LoadXml *)&sOwnsSramMemory).f4->f60;
    Debug_Printf(data_0210a3e4, sub->f4, name);
    AudioFile_ctor((u8 *)&file);
    if (AudioFile_Open(&file, (s32)name, 1, 0, 0) != 0) {
        Debug_Printf(data_0210a414, name);
        (*(UnkStruct_02118b74_STAudio_LoadXml *)&sOwnsSramMemory).f4->v16();
        AudioFile_dtor((u8 *)&file);
        return 1;
    }
    Debug_Printf(data_0210a434, name);
    AudioFile_GetSize((u8 *)&file, (u8 *)&size);
    if (size <= 0) {
        AudioFile_Close((u8 *)&file);
        (*(UnkStruct_02118b74_STAudio_LoadXml *)&sOwnsSramMemory).f4->v16();
        AudioFile_dtor((u8 *)&file);
        return 1;
    }
    buf = _Znam(size);
    ((s32 (*)(AudioFile *, void *, s32, s32 *, s32))AudioFile_Read)(&file, buf, size, &got, 0);
    if (got != size) {
        AudioFile_Close((u8 *)&file);
        (*(UnkStruct_02118b74_STAudio_LoadXml *)&sOwnsSramMemory).f4->v16();
        AudioFile_dtor((u8 *)&file);
        return 1;
    }
    ((void (*)(iSAL2_XmlReader *, UnkMgr_0205df18 *))iSAL2_XmlReader_ctor)(&obj, (*(UnkStruct_02118b74_STAudio_LoadXml *)&sOwnsSramMemory).f4);
    err = ((s32 (*)(iSAL2_XmlReader *, void *, s32))AudioXmlParser_Parse)(&obj, buf, size);
    _ZdaPv(buf);
    if (err != 0) {
        AudioFile_Close((u8 *)&file);
        (*(UnkStruct_02118b74_STAudio_LoadXml *)&sOwnsSramMemory).f4->v16();
        iSAL2_XmlReader_dtor((s32)&obj);
        AudioFile_dtor((u8 *)&file);
        return 1;
    }
    AudioFile_Close((u8 *)&file);
    (*(UnkStruct_02118b74_STAudio_LoadXml *)&sOwnsSramMemory).f4->v16();
    iSAudioHeapMan_PrintReport();
    Debug_Printf(data_0210a44c, sub->f4);
    iSAL2_XmlReader_dtor((s32)&obj);
    AudioFile_dtor((u8 *)&file);
    return 0;
}

}

#pragma thumb reset

/* Polymorphic object with 64 vtable slots; slot N = byte offset N*4. */

#pragma thumb on

struct UnkObj_0205e0b4 {
    W18_VTABLE
};

extern "C" {

s32 STAudio_PlayNext(const char *name, const char *sub) {
    UnkObj_0205e0b4 *o;
    void *r;
    if ((*(UnkStruct_02118b74_STAudio_PlayNext *)&sOwnsSramMemory).f4 == NULL) {
        return 1;
    }
    o = ((UnkObj_0205e0b4 * (*)(void *, const char *))iSAL1_AudioManager_FindSceneItem)((*(UnkStruct_02118b74_STAudio_PlayNext *)&sOwnsSramMemory).f4, name);
    if (o != NULL && (gSounderTypeId == iSAL1_Item_GetTypeId((u8 *)o) || gSounderGroupTypeId == iSAL1_Item_GetTypeId((u8 *)o))) {
        r = ((void * (*)(void *, const char *))iSAL1_AudioManager_FindGroup)((*(UnkStruct_02118b74_STAudio_PlayNext *)&sOwnsSramMemory).f4, sub);
        if (r != NULL) {
            ((void (*)(UnkObj_0205e0b4 *, void *))iSAL1_PlaybackItem_SetGroup)(o, r);
        }
        return o->v26();
    }
    return 1;
}

}

#pragma thumb reset

/* Polymorphic object with 64 vtable slots; slot N = byte offset N*4. */

#pragma thumb on

struct UnkObj_0205e118 {
    W18_VTABLE
};

extern "C" {

s32 STAudio_Play(const char *name, const char *sub, BOOL flag) {
    UnkObj_0205e118 *o;
    void *r;
    if ((*(UnkStruct_02118b74_STAudio_Play *)&sOwnsSramMemory).f4 == NULL) {
        return 1;
    }
    o = ((UnkObj_0205e118 * (*)(void *, const char *))iSAL1_AudioManager_FindSceneItem)((*(UnkStruct_02118b74_STAudio_Play *)&sOwnsSramMemory).f4, name);
    if (o != NULL && (gSounderTypeId == iSAL1_Item_GetTypeId((u8 *)o) || gSounderGroupTypeId == iSAL1_Item_GetTypeId((u8 *)o))) {
        r = ((void * (*)(void *, const char *))iSAL1_AudioManager_FindGroup)((*(UnkStruct_02118b74_STAudio_Play *)&sOwnsSramMemory).f4, sub);
        if (r != NULL) {
            ((void (*)(UnkObj_0205e118 *, void *))iSAL1_PlaybackItem_SetGroup)(o, r);
        }
        if (flag) {
            o->v16();
            return o->v15();
        } else {
            return o->v15();
        }
    }
    return 1;
}

}

s32 STAudio_Stop(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sOwnsSramMemory) + 0x4);
    if (t0 == 0) {
        return 1;
    }
    s32 t1 = ((s32 (*)(...))STAudio_FindSounder)(p0, t0);
    if (t1 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x38))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x38));
    }
    return 1;
}

struct UnkVal_0205e1b8 {
    s32 v;
    UnkVal_0205e1b8(const UnkVal_0205e1b8 &o) : v(o.v) {}
};

struct UnkObj_0205e1b8 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18();
    virtual void v19(u32 a, const UnkVal_0205e1b8 &b);
};

extern "C" {

s32 STAudio_SetParameter(u32 id, u32 a, const UnkVal_0205e1b8 *b) {
    UnkObj_0205e1b8 *o;
    if ((*(UnkStruct_02118b74_STAudio_SetParameter *)&sOwnsSramMemory).f4 == NULL) {
        return 1;
    }
    o = (UnkObj_0205e1b8 *)STAudio_FindSounder(id);
    if (o != NULL) {
        o->v19(a, *b);
    }
    return 1;
}

}

s32 STAudio_SetVolume(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sOwnsSramMemory) + 0x4);
    if (t0 == 0) {
        return 1;
    }
    s32 t1 = ((s32 (*)(...))STAudio_FindSounder)(p0, t0);
    if (t1 != 0) {
        s32 t2 = ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x18))(t1, p1);
        return t2;
    }
    return 1;
}

struct UnkVal_0205e214 {
    s32 v;
    UnkVal_0205e214(const UnkVal_0205e214 &o) : v(o.v) {}
};

struct UnkObj_0205e214 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(const UnkVal_0205e214 &a);
};

extern "C" {

s32 STAudio_SetFreqOffset(u32 id, const UnkVal_0205e214 *a) {
    UnkObj_0205e214 *o;
    if ((*(UnkStruct_02118b74_STAudio_SetFreqOffset *)&sOwnsSramMemory).f4 == NULL) {
        return 1;
    }
    o = (UnkObj_0205e214 *)STAudio_FindSounder(id);
    if (o != NULL) {
        o->v7(*a);
    }
    return 1;
}

}

s32 STAudio_IsPlaying(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sOwnsSramMemory) + 0x4);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = ((s32 (*)(...))STAudio_FindSounder)(p0, t0);
    if (t1 != 0) {
        s32 t2 = ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x5c))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x5c));
        return t2;
    }
    return 0;
}

struct UnkObj_0205e270 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void v14();
};

struct UnkIter_0205e270_STAudio_StopAll {
    UnkObj_0205e270 **arr;
    u32 f4;
    s32 count;
    s32 idx;
};

struct UnkMgr_0205e270_STAudio_StopAll {
    u8 pad0[0x60];
    UnkIter_0205e270_STAudio_StopAll it;
};

struct UnkStruct_02118b74_STAudio_StopAll {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    UnkMgr_0205e270_STAudio_StopAll *f4;
};

static inline UnkObj_0205e270 *Get_0205e270(UnkIter_0205e270_STAudio_StopAll *it) {
    if (it->idx < 0) {
        return 0;
    }
    return it->arr[it->idx];
}

static inline BOOL Next_0205e270(UnkIter_0205e270_STAudio_StopAll *it) {
    s32 i = ++it->idx;
    while (it->idx < it->count) {
        if (it->arr[i] != NULL) {
            it->idx = i;
            return TRUE;
        }
        it->idx++;
    }
    return FALSE;
}

extern "C" s32 STAudio_StopAll(void) {
    UnkMgr_0205e270_STAudio_StopAll *mgr = (*(UnkStruct_02118b74_STAudio_StopAll *)&sOwnsSramMemory).f4;
    UnkIter_0205e270_STAudio_StopAll *it;
    if (mgr == NULL) {
        return 1;
    }
    it = (mgr == NULL) ? 0 : &mgr->it;
    if (it != NULL) {
        it->idx = -1;
        while (Next_0205e270(it) == TRUE) {
            UnkObj_0205e270 *o = Get_0205e270(it);
            u32 t = iSAL1_Item_GetTypeId((u8 *)o);
            u32 a = ((u32 (*)(const char *))Audio_HashString)(data_0210a478);
            u32 b = ((u32 (*)(const char *))Audio_HashString)(data_0210a488);
            if (t == a || t == b) {
                o->v14();
            }
        }
    }
    return 0;
}

s32 STAudio_SetMasterAttenuation(void *a) {
    void *p = (*(UnkStruct_02118b74_STAudio_SetMasterAttenuation *)&sOwnsSramMemory).f4;
    if (p) {
        iSAL1_AudioManager_SetMasterAttenuation((s32)p, (s32)a);
    }
    return 0;
}

s32 STAudio_GetSceneItems(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sOwnsSramMemory) + 0x4);
    if (t0 == 0) {
        return 0;
    }
    return (t0 + 0x60);
}

#pragma thumb reset

