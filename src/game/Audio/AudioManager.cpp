// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Audio/AudioManager.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/AudioMemory.h"
#include "engine/Audio/AudioUtil.h"
#include "engine/Audio/STAudio.h"
#include "engine/Audio/STAudioDS.h"
#include "engine/Audio/iSAL1_AudioManager.h"
#include "engine/Audio/iSAL1_AudioManager_DS.h"
#include "engine/Audio/iSAL1_Channel.h"
#include "engine/Audio/iSAL1_ChannelData.h"
#include "engine/Audio/iSAL1_Group.h"
#include "engine/Audio/iSAL1_Item.h"
#include "engine/Audio/iSAL1_PlaybackItem.h"
#include "engine/Audio/iSAudioHeap.h"
#include "engine/Resource/File.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/fs/fs_file.h"
#ifdef PLATFORM_DC
#include "local_session.h"
#endif

typedef struct UnkPair_0205ea18 UnkPair_0205ea18;
typedef struct UnkReader_0205f264 UnkReader_0205f264;
typedef struct UnkStruct_0210a51c_AudioManager_Init UnkStruct_0210a51c_AudioManager_Init;
typedef struct UnkStruct_0210a51c_AudioManager_PlayEffect2D UnkStruct_0210a51c_AudioManager_PlayEffect2D;
typedef struct UnkSub_0205ea18 UnkSub_0205ea18;

struct UnkStruct_0210a51c_AudioManager_Init {
    u8 pad0[0x10];
    u32 f10;
    u32 f14;
};

struct UnkStruct_0210a51c_AudioManager_PlayEffect2D {
    u8 pad0[0xc];
    s32 fc;
};

struct UnkPair_0205ea18 {
    s32 a;
    s32 b;
};

struct UnkSub_0205ea18 {
    u32 f0;
    void *f4;
    u32 f8;
    u8 padc[0x10 - 0xc];
    u32 f10;
    u32 f14;
    UnkPair_0205ea18 f18[6];
    u32 f48;
    u8 f4c[0x7c - 0x4c];
    u8 f7c;
};

struct UnkReader_0205f264 {
    u32 f0;
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

AudioManager *AudioManager_ctor(AudioManager *p) {
    UnkSub_0205ea18 *q;
    void *o;
    s32 i;
    p->vtable = (void **)AudioManager_vtable;
    q = &(*(UnkSub_0205ea18 *)&p->speech);
    FileReader_ctor(q->f4c);
    (*(UnkSub_0205ea18 *)&p->speech).f0 = 0;
    o = ((void * (*)(u32, u32, u32))Audio_Alloc)(0x60, 1, 0);
    if (o != NULL) {
        o = ((void * (*)(void *, void *))iSAL1_ChannelData_ctorName)(o, data_0210a588);
    }
    q->f4 = o;
    q->f8 = 0;
    q->f10 = 0;
    q->f14 = 0;
    for (i = 0; i < 6; i++) {
        q->f18[i].b = -1;
    }
    q->f48 = 0;
    q->f7c = 0;
    AudioManager_Init(p);
    return p;
}

struct UnkObj_0205ea74 {
    virtual void v0();
};

struct UnkSub_0205ea74_AudioManager_dtor {
    u32 f0;
    UnkObj_0205ea74 *f4;
    u8 pad8[0x10 - 8];
    u32 f10;
    u8 pad14[0x48 - 0x14];
    u32 f48;
    u8 f4c[4];
};

struct UnkStruct_0205ea74_AudioManager_dtor {
    void *vtbl;
    u8 pad4[0xc - 4];
    UnkSub_0205ea74_AudioManager_dtor sub;
};

extern "C" {

UnkStruct_0205ea74_AudioManager_dtor *AudioManager_dtor(UnkStruct_0205ea74_AudioManager_dtor *p) {
    UnkSub_0205ea74_AudioManager_dtor *q;
    p->vtbl = AudioManager_vtable;
    q = &p->sub;
    q->f4->v0();
    q->f4 = 0;
    if (q->f10 != 0) {
        q->f10 = 0;
    }
    q->f48 = 0;
    FileReader_dtor((UnkStruct_02005334 *)q->f4c);
    return p;
}

}

struct UnkObj_0205eaa8 {
    virtual void v0();
};

struct UnkSub_0205eaa8_AudioManager_deletingDtor {
    u32 f0;
    UnkObj_0205eaa8 *f4;
    u8 pad8[0x10 - 8];
    u32 f10;
    u8 pad14[0x48 - 0x14];
    u32 f48;
    u8 f4c[4];
};

struct UnkStruct_0205eaa8_AudioManager_deletingDtor {
    void *vtbl;
    u8 pad4[0xc - 4];
    UnkSub_0205eaa8_AudioManager_deletingDtor sub;
};

extern "C" {

UnkStruct_0205eaa8_AudioManager_deletingDtor *AudioManager_deletingDtor(UnkStruct_0205eaa8_AudioManager_deletingDtor *p) {
    UnkSub_0205eaa8_AudioManager_deletingDtor *q;
    p->vtbl = AudioManager_vtable;
    q = &p->sub;
    q->f4->v0();
    q->f4 = 0;
    if (q->f10 != 0) {
        q->f10 = 0;
    }
    q->f48 = 0;
    FileReader_dtor((UnkStruct_02005334 *)q->f4c);
    _ZdlPv(p);
    return p;
}

}

static inline BOOL check_0205eae4(void)
{
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

void AudioManager_Init(AudioManager *p) {
    u32 h = ((u32 (*)(const char *))Audio_HashString)(data_0210a594);
    if (h != 0xb7a447eb) {
        Debug_Printf((const char *)data_0210a59c, 0xb7a447eb, h);
    }
    p->unk_4 = 0;
    p->unk_8 = 0;
    STAudio_Create(8, data_0210a5fc, 0);
    p->speech.soundManager = (iSAL1_AudioManager *)STAudio_GetManager();
    p->speech.speechGroupKey = (*(UnkStruct_0210a51c_AudioManager_Init *)sAudioManagerStatics).f10;
    p->speech.musicGroupKey = (*(UnkStruct_0210a51c_AudioManager_Init *)sAudioManagerStatics).f14;
    p->speech.buffer = ((void * (*)(u32, u32, u32))Audio_Alloc)(1, 0x8000, 1);
    if (p->speech.buffer != NULL) {
        p->speech.bufferSize = 0x8000;
    }
    if (!check_0205eae4()) {
        STAudio_LoadXml((const char *)data_0210a604);
    }
    STAudio_StartGameHeaps();
    p->revengeState = 0;
    p->revengeKey = 0;
    p->revengeFrames = 0;
    p->unk_8c = 0;
    p->unk_90 = 0;
    p->wasMusicPaused = 0;
}

struct UnkObj_0205eb8c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a();
    virtual void v1b(u8 vol);
};

extern "C" {

void AudioManager_Update(AudioManager *p, u32 x) {
    void *a;
    void *b;
    u8 t;
    ((UnkObj_0205eb8c * (*)(void))STAudio_GetManager)()->v1b((*(u8 * *)&gGameData)[0x11e] * 10);
    t = (*(u8 * *)&gGameData)[0x11f];
    if (t == 0) {
        ((void (*)(u16))STAudio_SetMasterAttenuation)(10000);
    } else {
        ((void (*)(u16))STAudio_SetMasterAttenuation)((10 - t) * 500);
    }
    SpeechPlayer_Update((UnkStruct_0205f264_SpeechPlayer_Update *)((u8 *)&p->speech));
    STAudio_Update(x);
    if (p->unk_8c != 0) {
        if (++p->unk_90 == p->unk_8c) {
            p->unk_8c = 0;
        }
    }
    a = (void *)iSAudioHeapMan_GetActiveDataHeapId();
    b = (void *)iSAudioHeapMan_GetActiveSramHeapId();
    iSAudioHeapMan_GetRemaining((s32)a);
    iSAudioHeapMan_GetRemaining((s32)b);
    AudioManager_UpdateRevengeMusic(p);
}

}

struct UnkVec_0205ec2c {
    s32 x, y, z;
    UnkVec_0205ec2c() {}
    UnkVec_0205ec2c(s32 ax, s32 ay, s32 az) : x(ax), y(ay), z(az) {}
    UnkVec_0205ec2c(const UnkVec_0205ec2c &o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnkCam_0205ec2c {
    u8 pad0[0x28];
    UnkVec_0205ec2c pos;
    UnkVec_0205ec2c GetPos() { return pos; }
};

struct UnkVoice_0205ec2c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void SetVol(u16 v);
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v0a();
    virtual void v0b(); virtual void v0c();
    virtual void Play();
};

#define ABS_0205ec2c(a) ((a) < 0 ? -(a) : (a))
#define MAX_0205ec2c(a, b) ((a) >= (b) ? (a) : (b))

extern "C" {

void AudioManager_PlayEffect(void *a, u32 key, s32 c, s32 d, const UnkVec_0205ec2c *v)
{
    UnkVoice_0205ec2c *s;
    u16 vol;

    s = (UnkVoice_0205ec2c *)STAudio_FindSceneItem(key);
    if (s == 0) {
        return;
    }
    if (iSAL1_Item_GetTypeId((u8 *)s) != gSounderTypeId && iSAL1_Item_GetTypeId((u8 *)s) != gSounderGroupTypeId) {
        return;
    }
    iSAL1_PlaybackItem_SetPlaybackType((s32)s, 0);
    vol = 0;
    if (d == 1 && gRace != 0) {
        UnkCam_0205ec2c *cam = (UnkCam_0205ec2c *)gRace->cameras;
        UnkVec_0205ec2c cp(0, 0, 0);
        s32 dist;
        s32 dx, dy, dz;
        if (cam != 0) {
            UnkVec_0205ec2c t = cam->GetPos();
            *(UnkVec_0205ec2c *)&cp = *(UnkVec_0205ec2c *)&t;
        }
        dx = ABS_0205ec2c(cp.x - v->x);
        dy = ABS_0205ec2c(cp.y - v->y);
        dz = ABS_0205ec2c(cp.z - v->z);
        dist = MAX_0205ec2c(dx, MAX_0205ec2c(dy, dz));
#ifdef PLATFORM_DC
        {
            /* two views: the nearer camera counts */
            const s32 *eye = LocalSplit_GetSecondEye();
            if (eye != NULL) {
                s32 other;
                dx = ABS_0205ec2c(eye[0] - v->x);
                dy = ABS_0205ec2c(eye[1] - v->y);
                dz = ABS_0205ec2c(eye[2] - v->z);
                other = MAX_0205ec2c(dx, MAX_0205ec2c(dy, dz));
                dist = other < dist ? other : dist;
            }
        }
#endif
        if (dist > 0xfa0000) {
            vol = 4000;
        } else if (dist < 0x3e8000) {
            vol = 0;
        } else {
            vol = (u16)(((dist - 0x3e8000) / 3000 * 4000) >> 12);
        }
        s->SetVol(vol);
    }
    iSAL1_PlaybackItem_SetGroup((u8 *)s, 0);
    if (vol < 4000) {
        s->Play();
    } else {
        Debug_Printf(data_0210a610, iSAL1_Item_GetName((s32)s));
    }
}

}

#pragma thumb reset

/* Polymorphic object with 64 vtable slots; slot N = byte offset N*4. */
#define W18_V8(a) virtual s32 v##a##0(); virtual s32 v##a##1(); virtual s32 v##a##2(); virtual s32 v##a##3(); \
    virtual s32 v##a##4(); virtual s32 v##a##5(); virtual s32 v##a##6(); virtual s32 v##a##7();
#define W18_VTABLE \
    W18_V8(0) W18_V8(1) W18_V8(2) W18_V8(3) W18_V8(4) W18_V8(5) W18_V8(6) W18_V8(7)

#pragma thumb on

struct UnkObj_0205ed30 {
    W18_VTABLE
};

struct UnkStruct_0205ed30_AudioManager_StopAll {
    u8 pad0[0xc];
    UnkObj_0205ed30 *fc;
    u8 pad10[0x14 - 0x10];
    u32 f14;
    void *f18;
    u8 pad1c[0x54 - 0x1c];
    u32 f54;
    u8 pad58[0x8148 - 0x58];
    u32 f8148;
    void *f814c;
    u32 f8150;
};

extern "C" {

void AudioManager_StopAll(UnkStruct_0205ed30_AudioManager_StopAll *p) {
    STAudio_StopAll();
    p->f54 = 0;
    if (p->fc != 0) {
        p->fc->v16();
        p->fc->v34();
        ((void (*)(void *, void *))iSAL1_AudioManager_ReleaseChannel)(p->f18, p->fc);
        p->fc = 0;
        p->f14 = 0;
    }
    switch (p->f8148) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
        ((void (*)(void *))STAudio_Stop)(p->f814c);
        p->f8148 = 0;
        p->f8150 = 0;
        break;
    }
}

}

#pragma thumb reset

/* Polymorphic object with 64 vtable slots; slot N = byte offset N*4. */

#pragma thumb on

struct UnkObj_0205ed90 {
    W18_VTABLE
};

struct UnkStruct_0205ed90_AudioManager_UnloadGameAudio {
    u8 pad0[0xc];
    UnkObj_0205ed90 *fc;
    u8 pad10[0x14 - 0x10];
    u32 f14;
    void *f18;
    u8 pad1c[0x54 - 0x1c];
    u32 f54;
    u8 pad58[0x88 - 0x58];
    u8 f88;
    u8 pad89[0x8148 - 0x89];
    u32 f8148;
    void *f814c;
    u32 f8150;
};

extern "C" {

void AudioManager_UnloadGameAudio(UnkStruct_0205ed90_AudioManager_UnloadGameAudio *p) {
    STAudio_StopAll();
    p->f54 = 0;
    if (p->fc != 0) {
        p->fc->v16();
        p->fc->v34();
        ((void (*)(void *, void *))iSAL1_AudioManager_ReleaseChannel)(p->f18, p->fc);
        p->fc = 0;
        p->f14 = 0;
    }
    switch (p->f8148) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
        ((void (*)(void *))STAudio_Stop)(p->f814c);
        p->f8148 = 0;
        p->f8150 = 0;
        break;
    }
    if (p->f88) {
        p->f88 = 0;
        if (p->fc != 0) {
            p->fc->v20();
        }
    }
    STAudio_Update(0);
    STAudio_ClearGameHeaps();
}

}

struct UnkVec_0205ee18 {
    s32 x, y, z;
    UnkVec_0205ee18(const UnkVec_0205ee18 &o) : x(o.x), y(o.y), z(o.z) {}
};

extern "C" {

void AudioManager_PlayEffect3D(void *a, u32 b, const UnkVec_0205ee18 *v) {
    AudioManager_PlayEffect(a, b, 0, 1, (const UnkVec_0205ec2c *)v);
}

}

void AudioManager_PlayEffect2D(void *a, void *b) {
    AudioManager_PlayEffect(a, (u32)b, (*(UnkStruct_0210a51c_AudioManager_PlayEffect2D *)sAudioManagerStatics).fc, 0, 0);
}

void AudioManager_unk_0205ee54(void) {
}

struct UnkObj_0205ee58 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15();
};

struct UnkSys_0205ee58 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(s32 a);
    virtual u8 v29();
};

struct UnkIter_0205ee58_AudioManager_Pause {
    UnkObj_0205ee58 **arr;
    u32 f4;
    s32 count;
    s32 idx;
};

struct UnkStruct_0205ee58_AudioManager_Pause {
    u8 pad0[0xc];
    UnkObj_0205ee58 *fc;
    u8 pad10[0x88 - 0x10];
    u8 f88;
    u8 pad89[0x8154 - 0x89];
    u8 f8154;
};

static inline UnkObj_0205ee58 *Get_0205ee58(UnkIter_0205ee58_AudioManager_Pause *it) {
    if (it->idx < 0) {
        return 0;
    }
    return it->arr[it->idx];
}

static inline BOOL Next_0205ee58(UnkIter_0205ee58_AudioManager_Pause *it) {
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

extern "C" void AudioManager_Pause(UnkStruct_0205ee58_AudioManager_Pause *p) {
    UnkIter_0205ee58_AudioManager_Pause *it = (UnkIter_0205ee58_AudioManager_Pause *)STAudio_GetSceneItems();
    u32 a, b;
    it->idx = -1;
    a = gSounderTypeId;
    b = gSounderGroupTypeId;
    while (Next_0205ee58(it)) {
        UnkObj_0205ee58 *o = Get_0205ee58(it);
        if (o != NULL) {
            u32 t = iSAL1_Item_GetTypeId((u8 *)o);
            if (t == a || t == b) {
                o->v15();
            }
        }
    }
    if (p->f88 == 0) {
        p->f88 = 1;
        if (p->fc != NULL) {
            p->fc->v15();
        }
    }
    p->f8154 = ((UnkSys_0205ee58 * (*)(void))STAudio_GetManager)()->v29();
    if (p->f8154 == 0) {
        ((UnkSys_0205ee58 * (*)(void))STAudio_GetManager)()->v28(1);
    }
}

#pragma thumb reset

/* Polymorphic object with 64 vtable slots; slot N = byte offset N*4. */

#pragma thumb on

struct UnkObj_0205ef24 {
    W18_VTABLE
};

struct UnkSnd_0205ef24 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(u32 a);
};

struct UnkIter_0205ef24_AudioManager_Resume {
    UnkObj_0205ef24 **arr;
    u32 f4;
    s32 count;
    s32 idx;
};

struct UnkStruct_0205ef24_AudioManager_Resume {
    u8 pad0[0xc];
    UnkObj_0205ef24 *fc;
    u8 pad10[0x88 - 0x10];
    u8 f88;
    u8 pad89[0x8154 - 0x89];
    u8 f8154;
};

static inline UnkObj_0205ef24 *Get_0205ef24(UnkIter_0205ef24_AudioManager_Resume *it) {
    if (it->idx < 0) {
        return 0;
    }
    return it->arr[it->idx];
}

static inline BOOL Next_0205ef24(UnkIter_0205ef24_AudioManager_Resume *it) {
    s32 i = ++it->idx;
    while (it->idx < it->count) {
        if (it->arr[i] != 0) {
            it->idx = i;
            return TRUE;
        }
        it->idx++;
    }
    return FALSE;
}

extern "C" void AudioManager_Resume(UnkStruct_0205ef24_AudioManager_Resume *p) {
    UnkIter_0205ef24_AudioManager_Resume *it = (UnkIter_0205ef24_AudioManager_Resume *)STAudio_GetSceneItems();
    u32 a;
    u32 b;
    it->idx = -1;
    a = gSounderTypeId;
    b = gSounderGroupTypeId;
    while (Next_0205ef24(it)) {
        UnkObj_0205ef24 *o = Get_0205ef24(it);
        if (o != 0) {
            u32 t = iSAL1_Item_GetTypeId((u8 *)o);
            if (t == a || t == b) {
                o->v20();
            }
        }
    }
    if (p->f88) {
        p->f88 = 0;
        if (p->fc != 0) {
            p->fc->v20();
        }
    }
    if (p->f8154 == 0) {
        ((UnkSnd_0205ef24 * (*)(void))STAudio_GetManager)()->v1c(0);
    }
}

void AudioManager_Mute(void) {
    s32 t0 = STAudio_GetManager();
    iSAL1_AudioManager_SetMuted(t0, 1);
}

void AudioManager_Unmute(void) {
    s32 t0 = STAudio_GetManager();
    iSAL1_AudioManager_SetMuted(t0, 0);
}

s32 AudioManager_IsMuted(void) {
    return iSAL1_AudioManager_IsMuted(STAudio_GetManager());
}

void AudioManager_QueueSpeech(u8 *p0, s32 p1) {
    if ((s32)p1 != 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x54);
        if (t0 != 6) {
            s32 t1 = ((s32 (*)(...))FS_ConvertPathToFileID)(((s32)((u8 *)p0 + 0x24) + (t0 << 3)), p1, ((u8 *)p0 + 0x24));
            if (t1 == 0) {
                *(u32 *)((u8 *)((s32)p0 + (*(u32 *)((u8 *)p0 + 0x54) << 3)) + 0x28) = -1;
                return;
            }
            *(u32 *)((u8 *)p0 + 0x54) = (*(u32 *)((u8 *)p0 + 0x54) + 0x1);
        }
    }
}

struct UnkSnd_0205f040 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(u16 a);
    virtual void v19();
    virtual void v1a(u32 a);
};

extern "C" {

void AudioManager_PlayMusic(void *p, u32 x) {
    ((UnkSnd_0205f040 * (*)(void))STAudio_GetManager)()->v18(x);
    ((UnkSnd_0205f040 * (*)(void))STAudio_GetManager)()->v1a(0x46);
}

}

void AudioManager_StopMusic(void) {
    s32 t0 = STAudio_GetManager();
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x64))(t0, 0);
}

void AudioManager_CancelRevengeMusic(UnkStruct_0205f070 *p) {
    switch (p->f8148) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
        STAudio_Stop((s32)p->f814c);
        p->f8148 = 0;
        p->f8150 = 0;
        break;
    }
}

struct UnkSys_0205f0a8 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void v26(s32 a);
};

extern "C" {

static inline s32 GetVol_0205f0a8(void) {
    u8 v = (*(u8 * *)&gGameData)[0x11f];
    if (v == 0) {
        return 10000;
    }
    return (u16)((10 - v) * 300);
}

void AudioManager_UpdateRevengeMusic(AudioManager *p) {
    s32 base;
    u16 vol;
    switch (p->revengeState) {
    case 0:
        break;
    case 1:
        p->revengeFrames = 0;
        ((void (*)(u32, u16))STAudio_SetVolume)(p->revengeKey, GetVol_0205f0a8());
        STAudio_Play((const char *)p->revengeKey, 0, 1);
        ((UnkSys_0205f0a8 * (*)(void))STAudio_GetManager)()->v26(0);
        p->revengeState = 2;
        break;
    case 2:
        break;
    case 3:
        p->revengeFrames++;
        base = GetVol_0205f0a8();
        vol = base + p->revengeFrames * 0x25;
        if (vol > 10000) {
            vol = 10000;
        }
        ((void (*)(u32, u16))STAudio_SetVolume)(p->revengeKey, vol);
        ((UnkSys_0205f0a8 * (*)(void))STAudio_GetManager)()->v26(0);
        if (p->revengeFrames == 0x50) {
            vol = base + 3000;
            if (vol > 10000) {
                vol = 10000;
            }
            ((void (*)(u32, u16))STAudio_SetVolume)(p->revengeKey, vol);
            STAudio_Stop(p->revengeKey);
            ((UnkSys_0205f0a8 * (*)(void))STAudio_GetManager)()->v26(0x46);
            p->revengeKey = 0;
            p->revengeState = 0;
        }
        break;
    }
}

}

static inline void Stop_0205f1c0(UnkStruct_0205f1c0 *p) {
    switch (p->f8148) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
        STAudio_Stop((s32)p->f814c);
        p->f8148 = 0;
        p->f8150 = 0;
        break;
    }
}

void AudioManager_StartRevengeMusic(UnkStruct_0205f1c0 *p, void *x) {
    Debug_Printf(data_0210a644);
    Stop_0205f1c0(p);
    p->f8148 = 1;
    p->f814c = x;
}

static inline void Stop_0205f20c(UnkStruct_0205f20c *p) {
    switch (p->f8148) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
        STAudio_Stop((s32)p->f814c);
        p->f8148 = 0;
        p->f8150 = 0;
        break;
    }
}

void AudioManager_StopRevengeMusic(UnkStruct_0205f20c *p) {
    Debug_Printf(data_0210a65c);
    if (p->f8148 == 2) {
        p->f8148 = 3;
        return;
    }
    Debug_Printf(data_0210a66c);
    Stop_0205f20c(p);
}

struct UnkVoice_0205f264 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void v06(u16 v);
    virtual void v07(s32 *p);
    virtual void v08();
    virtual void v09(s32 *p);
    virtual void v0a(); virtual void v0b(); virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(s32 a);
    virtual void v18(); virtual void v19(); virtual void v1a();
    virtual void v1b(void *p);
    virtual void v1c();
};

struct UnkStruct_0205f264_SpeechPlayer_Update {
    UnkVoice_0205f264 *f0;
    void *f4;
    s32 state;
    void *fc;
    void *f10;
    u32 f14;
    SpeechQueueEntry q[6];
    u32 count;
    UnkReader_0205f264 reader;
    u8 pad50[0x18];
    u32 f68;
    const char *f6c;
    const char *f70;
    void *f74;
    void *f78;
    u8 f7c;
};

extern "C" {

static inline void Pop_0205f264(UnkStruct_0205f264_SpeechPlayer_Update *p) {
    u32 i;
    for (i = 0; i < p->count - 1; i++) {
        p->q[i] = p->q[i + 1];
    }
    p->count--;
}

void SpeechPlayer_Update(UnkStruct_0205f264_SpeechPlayer_Update *p) {
    if (p->f7c == 1) {
        return;
    }
    switch (p->state) {
    case 0:
        if (p->count == 0 || p->q[0].fileId == -1) {
            break;
        }
        if (FileReader_Open((Obj_02005374 *)&p->reader, &p->q[0])) {
            u32 n = p->f68 = p->reader.f0;
            if (n != 0 && n <= p->f14) {
                ((void (*)(void *, s32, u32))AudioUtil_MemSet)(p->f10, 0, p->f14);
                if (FileReader_Read((UnkStruct_02005468 *)&p->reader, p->f10, p->f68)) {
                    p->state = 1;
                    return;
                }
            }
            FileReader_Close((UnkStruct_02005620 *)&p->reader);
        }
        Pop_0205f264(p);
        return;
    case 1:
        FileReader_Close((UnkStruct_02005620 *)&p->reader);
        ((void (*)(void *, void *, void *, u32))iSAL1_AudioManager_DS_SetupDswFromMemory)(p->fc, p->f4, p->f10, p->f68);
        p->state = 2;
        return;
    case 2:
        if (((s32 (*)(void *, UnkVoice_0205f264 **))iSAL1_AudioManager_AcquireChannel)(p->fc, &p->f0) == 0) {
            p->state = 3;
        }
        return;
    case 3: {
        s32 vol;
        s32 pan;
        p->f74 = ((void * (*)(void *, const char *))iSAL1_AudioManager_FindGroup)(p->fc, p->f6c);
        p->f78 = ((void * (*)(void *, const char *))iSAL1_AudioManager_FindGroup)(p->fc, p->f70);
        if (p->f78 != NULL) {
            ((void (*)(void *, u16, s32))iSAL1_Group_FadeVolume)(p->f78, 0x4b0, 3);
        }
        iSAL1_PlaybackItem_SetPlaybackType((s32)p->f0, 0);
        p->f0->v1b(p->f4);
        ((void (*)(UnkVoice_0205f264 *, void *))iSAL1_PlaybackItem_SetGroup)(p->f0, p->f74);
        p->f0->v06(0);
        vol = 0x1000;
        p->f0->v07(&vol);
        pan = 0;
        p->f0->v09(&pan);
        p->f0->v17(0);
        p->f0->v0d();
        p->state = 4;
        return;
    }
    case 4: {
        s32 st = iSAL1_Channel_GetState((u8 *)p->f0);
        if (st == 4) {
            return;
        }
        if (st == 3) {
            return;
        }
        p->f0->v0e();
        p->f0->v1c();
        ((void (*)(void *, UnkVoice_0205f264 *))iSAL1_AudioManager_ReleaseChannel)(p->fc, p->f0);
        p->f0 = 0;
        p->state = 5;
        return;
    }
    case 5:
        if (p->count != 0) {
            Pop_0205f264(p);
        }
        if (p->count == 0 && p->f78 != NULL) {
            ((void (*)(void *, u16, s32))iSAL1_Group_FadeVolume)(p->f78, 0, 5);
        }
        p->state = 0;
        break;
    }
}

}

#pragma thumb reset

