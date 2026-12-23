// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL1_AudioManager_DS.h"
#include "engine/Audio/AudioFile.h"
#include "engine/Audio/AudioFileOpen.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/AudioMemory.h"
#include "engine/Audio/AudioUtil.h"
#include "engine/Audio/iSAL1_AudioManager.h"
#include "engine/Audio/iSAL1_Channel.h"
#include "engine/Audio/iSAL1_Streamer.h"
#include "engine/Audio/types.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/snd/snd_interface.h"
#include "libs/NitroSDK/snd/snd_main.h"
#include "libs/NitroSDK/snd/snd_work.h"
#include "libs/NitroSystem/snd/snd_heap.h"
#include "libs/NitroSystem/snd/main.h"
#include "libs/NitroSystem/snd/player.h"
#include "libs/NitroSystem/snd/sndarc.h"
#include "libs/NitroSystem/snd/sndarc_loader.h"
#include "libs/NitroSystem/snd/sndarc_player.h"

typedef struct SndHandle_w17 SndHandle_w17;
typedef struct UnkObj_02057228_iSAL1_AudioManager_dtorBase UnkObj_02057228_iSAL1_AudioManager_dtorBase;
typedef struct UnkObj_02057bcc UnkObj_02057bcc;
typedef struct UnkObj_02058608 UnkObj_02058608;

/* C++ only: object (vtable iSAL1_AudioManager_DS_vtable family) with a sound handle at 0x210. */
struct SndHandle_w17 {
    void *h;      /* 0x210 */
    void *f4;     /* 0x214 */
    u16 vol;      /* 0x218 */
    u8 f21a;      /* 0x21a */
};

extern "C" void _ZdlPv(void *p);
#ifdef PLATFORM_DC
/* dreamcast/platform/snd.c: copies new sample data to sound memory. */
extern "C" void dc_snd_sample_loaded(const void *data, u32 bytes, u32 format);
#endif

#pragma thumb on
iSAL1_AudioManager_DS *iSAL1_AudioManager_DS_ctor(iSAL1_AudioManager_DS *o, s32 itemName, const char *name) {
    void **p;
    s32 i;
    iSAL1_AudioManager_ctor((UnkStruct_02057194 *)o, itemName);
    o->base.vtable = (void **)iSAL1_AudioManager_DS_vtable;
    if (name != NULL) {
        ((void (*)(char *, const char *, s32))AudioUtil_StrNCpy)((char *)gAudioRootPath, name, 0x40);
    } else {
        gAudioRootPath[0] = 0;
    }
    p = (void **)((void * (*)(s32, s32, s32))Audio_Alloc)(4, 8, 0);
    if (p != NULL) {
        *p = NULL;
    }
    o->lists[0].items = p;
    for (i = 0; i < 8; i++) {
        o->lists[0].items[i] = NULL;
    }
    o->lists[0].capacity = 8;
    p = (void **)((void * (*)(s32, s32, s32))Audio_Alloc)(4, 200, 0);
    if (p != NULL) {
        *p = NULL;
    }
    o->lists[3].items = p;
    for (i = 0; i < 200; i++) {
        o->lists[3].items[i] = NULL;
    }
    o->lists[3].capacity = 200;
    o->unk_8220 = 0;
    return o;
}

struct UnkObj_02059a40 {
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
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37();
    virtual void v38(); /* 0xe0 */
};

extern "C" {

UnkObj_02059a40 *iSAL1_AudioManager_DS_dtor(UnkObj_02059a40 *o) {
    *(void **)o = iSAL1_AudioManager_DS_vtable;
    o->v38();
    iSAL1_AudioManager_dtorBase((UnkObj_02057228_iSAL1_AudioManager_dtorBase *)o);

    return o;
}
}

struct UnkObj_02059a60 {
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
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37();
    virtual void v38(); /* 0xe0 */
};

extern "C" {

UnkObj_02059a60 *iSAL1_AudioManager_DS_deletingDtor(UnkObj_02059a60 *o) {
    *(void **)o = iSAL1_AudioManager_DS_vtable;
    o->v38();
    iSAL1_AudioManager_dtorBase((UnkObj_02057228_iSAL1_AudioManager_dtorBase *)o);
    _ZdlPv(o);
    return o;
}
}

struct UnkObj_02059a84 {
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
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(s32 a); /* 0xcc */
    u8 pad4[0x20c];
    s32 f210;
    u8 pad214[4];
    u16 f218;
};

extern "C" {

s32 iSAL1_AudioManager_DS_Init(UnkObj_02059a84 *o) {
    iSAL1_AudioManager_Init((UnkObj_02057bcc *)o);
    SND_Init();
    SND_LockChannel(0xff00, 0);
    o->v33(0x100);
    NNS_SndInit();
    o->f210 = 0;
    o->f218 = 0x7f;
    return 0;
}
}

s32 iSAL1_AudioManager_DS_AllocSeqHeap(s32 p0) {
    s32 t0 = ((s32 (*)(...))Audio_Alloc)(1, 0x20800, 1);
    *(u32 *)((u8 *)p0 + 0x214) = t0;
    return 0;
}

s32 iSAL1_AudioManager_DS_PlaySeq(iSAL1_AudioManager_DS *o, void *a) {
    NNS_SndPlayerStopSeqAll(0);
    if (sSeqHeapCreated) {
        NNS_SndHeapDestroy((u8 *)o->seqHeap);
        sSeqHeapCreated = 0;
    }
    o->seqHeap = (void *)NNS_SndHeapCreate((s32)o->seqHeapMemory, 0x20800);
    sSeqHeapCreated = 1;
    o->isSeqPaused = 0;
    if (NNS_SndArcInitWithResult((W44StrmFile_NNS_SndArcInitWithResult *)((u8 *)&o->soundArc), data_02109a8c, (u32)o->seqHeap, 0) && NNS_SndArcPlayerSetup(o->seqHeap)) {
        if (!NNS_SndArcLoadSeq((s32)a, (s32)o->seqHeap)) {
            Debug_Printf(data_02109a9c);
        }
        NNS_SndHandleInit(((u8 *)&o->seqHandle));
        if (!NNS_SndArcPlayerStartSeq((s32)((u8 *)&o->seqHandle), (s32)a)) {
            Debug_Printf(data_02109ab8);
        }
    }
    return 0;
}

s32 iSAL1_AudioManager_DS_StopSeq(s32 p0) {
    ((s32 (*)(...))NNS_SndPlayerStopSeq)(((u8 *)p0 + 0x210), 0xf);
    return 0;
}

#pragma thumb reset

static inline BOOL SndHandle_w17_IsActive(SndHandle_w17 *s) {
    return s->h != 0 ? TRUE : FALSE;
}

struct UnkObj59_w17 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c();
    virtual BOOL v1d(); /* 0x74 */
    u8 pad4[0x8f];
    u8 f93;
    u8 pad94[0x17c];
    SndHandle_w17 snd; /* 0x210 */
};

#pragma thumb on

extern "C" {

void iSAL1_AudioManager_DS_SetSeqVolume(UnkObj59_w17 *o, u16 vol) {
    if (SndHandle_w17_IsActive(&o->snd)) {
        o->snd.vol = vol;
        if (*(volatile u16 *)&o->snd.vol > 100) {
            o->snd.vol = 100;
        }
        if (o->v1d()) {
            ((void (*)(SndHandle_w17 *, s32))NNS_SndPlayerSetVolume)(&o->snd, 0);
            return;
        }
        ((void (*)(SndHandle_w17 *, s32))NNS_SndPlayerSetVolume)(&o->snd, o->snd.vol * o->f93 / 100);
    }
}
}

s32 iSAL1_AudioManager_DS_IsSeqPaused(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x21a);
}

void iSAL1_AudioManager_DS_SetMusicVolume(u8 *p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x93) = p1;
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x68))(p0, *(u16 *)((u8 *)p0 + 0x218));
}

extern "C" {

void iSAL1_AudioManager_DS_PauseSeq(UnkObj59_w17 *o, BOOL on) {
    if (SndHandle_w17_IsActive(&o->snd)) {
        if (!o->v1d() && on) {
            ((void (*)(SndHandle_w17 *, s32))NNS_SndPlayerSetVolume)(&o->snd, 0);
            ((void (*)(SndHandle_w17 *, s32))NNS_SndPlayerSetTempoRatio)(&o->snd, 1);
            o->snd.f21a = 1;
            return;
        }
        if (o->v1d() && !on) {
            ((void (*)(SndHandle_w17 *, s32))NNS_SndPlayerSetVolume)(&o->snd, o->snd.vol);
            ((void (*)(SndHandle_w17 *, s32))NNS_SndPlayerSetTempoRatio)(&o->snd, 0x100);
            o->snd.f21a = 0;
        }
    }
}
}

void iSAL1_AudioManager_DS_Reset(s32 p0) {
    ((s32 (*)(...))iSAL1_AudioManager_Reset)(p0);
    *(u32 *)((u8 *)p0 + 0x168) = 0;
}

struct UnkObj_02059cac {
    virtual void v00();
    virtual void v01();
    virtual void v02(); /* 0x08 */
};

struct UnkOwner_02059cac_iSAL1_AudioManager_DS_unk_02059cac {
    u8 pad0[0x94];
    UnkObj_02059cac *f94;
};

extern "C" {

BOOL iSAL1_AudioManager_DS_unk_02059cac(UnkOwner_02059cac_iSAL1_AudioManager_DS_unk_02059cac *o) {
    UnkObj_02059cac *p;
    if (o->f94 != 0) {
        o->f94->v00();
        o->f94 = 0;
    }
    p = (UnkObj_02059cac *)((void * (*)(s32, s32, s32))Audio_Alloc)(4, 1, 0);
    if (p != 0) {
        *(void **)p = data_0210996c;
        p->v02();
        *(void **)p = data_02109980;
        p->v02();
    }
    BOOL ret;
    o->f94 = p;
    ret = FALSE;
    if (p == 0) {
        ret = TRUE;
    }
    return ret;

}
}

void func_02059d00(void) {
}

void func_02059d04(void) {
}

s32 iSAL1_AudioManager_DS_unk_02059d08(void) {
    return 0;
}

s32 iSAL1_AudioManager_DS_LoadChannelDataFileImpl(void *o, UnkEntry_02059d0c *e, const char *name) {
    if (!((BOOL (*)(void *))iSAL1_AudioManager_LoadChannelDataFileImpl)(o)) {
        return 0;
    }
    if (name != NULL) {
        e->f50 = (char *)((void * (*)(s32, s32, s32))Audio_Alloc)(1, ((u32 (*)(const char *))AudioUtil_StrLen)(name) + 1, 0);
        if (e->f50 != NULL) {
            ((void (*)(char *, const char *))AudioUtil_StrCpy)(e->f50, name);
        }
    }
    if (e->f59 == 1) {
        const char *ext;
        char *p;
        if (e->f57) {
            e->f59 = 12;
            ext = data_02109adc;
        } else {
            e->f59 = 11;
            ext = data_02109ae0;
        }
        p = ((char * (*)(const char *, const char *))AudioUtil_StrStr)(e->f50, data_02109ae4);
        if (p != NULL) {
            ((void (*)(char *, const char *, s32))AudioUtil_MemCpy)(p + 1, ext, 3);
        }
    }
    switch (e->f59) {
    case 11:
        return iSAL1_AudioManager_DS_LoadDsw(o, (UnkStruct_02059db4 *)e);
    case 12:
        return iSAL1_AudioManager_DS_SetupDss(o, (UnkEntry_02059f38 *)e);
    }
    return 0;
}

s32 iSAL1_AudioManager_DS_LoadDsw(void *unused, UnkStruct_02059db4 *o)
{
    AudioFile file;
    u8 buf16[0x10];
    SNDWaveParam hdr;
    s32 size;
    u8 buf8[8];
    s32 dummy;
    s32 got;
    void *data;
    u32 i;
    ChannelData_Exp_NDS *res;
    s32 n;
    s32 c;

    for (i = 0; i < ((u32 (*)(const char *))AudioUtil_StrLen)(o->f50); i++) {
        if (o->f50[i] == '\\') {
            o->f50[i] = '/';
        }
        c = o->f50[i];
        o->f50[i] = (c >= 0 && c < 0x80) ? __upper_mapC[c] : c;
    }
    res = (ChannelData_Exp_NDS *)((void * (*)(u32, u32, u32))Audio_Alloc)(0xc, 1, 0);
    if (res != NULL) {
        res->typeId = ((u32 (*)(const char *))Audio_HashString)((const char *)data_0210998c);
        res->vtable = ChannelData_Exp_NDS_vtable;
        res->unk_08 = 0;
    }
    if (res == NULL) {
        return 1;
    }
    AudioFile_ctor((u8 *)&file);
    if (AudioFile_Open(&file, (s32)o->f50, 1, 0, 0) != 0) {
        AudioFile_dtor((u8 *)&file);
        return 1;
    }
    AudioFile_GetSize((u8 *)&file, (u8 *)&size);
    Debug_Printf(data_02109aec, o->f50, size);
    dummy = 0;
    ((s32 (*)(AudioFile *, void *, s32, s32 *, s32))AudioFile_Read)(&file, buf16, 0x10, &dummy, 0);
    ((s32 (*)(AudioFile *, void *, s32, s32 *, s32))AudioFile_Read)(&file, buf8, 8, &dummy, 0);
    ((s32 (*)(AudioFile *, void *, s32, s32 *, s32))AudioFile_Read)(&file, &hdr, 0xc, &dummy, 0);
    n = hdr.length * 4 + 1;
    data = ((void * (*)(u32, u32, u32))Audio_Alloc)(1, n, 1);
    if (data == NULL) {
        Debug_Printf(data_02109b0c);
        AudioFile_dtor((u8 *)&file);
        return 1;
    }
    got = 0;
    ((s32 (*)(AudioFile *, void *, s32, s32 *, s32))AudioFile_Read)(&file, data, n, &got, 0);
    if (got != n) {
        Debug_Printf(data_02109b44, n, got);
        AudioFile_dtor((u8 *)&file);
        return 1;
    }
    AudioFile_Close((u8 *)&file);
    o->f34 = data;
    o->f58 = 3;
    o->f48 = res;
    o->f38 = n;
    o->f30 = hdr.sampleRate << 12;
#ifdef PLATFORM_DC
    dc_snd_sample_loaded(data, n, hdr.format);
#endif
    switch (hdr.format) {
    case 2:
        o->f5a = 9;
        break;
    case 0:
        o->f5a = 7;
        break;
    case 1:
        o->f5a = 8;
        break;
    }
    Debug_Printf(data_02109b84);
    AudioFile_dtor((u8 *)&file);
    return 0;
}
#pragma thumb reset

static inline s32 lower_02059f38(s32 c) {
    if (c >= 0 && c < 0x80) {
        c = __upper_mapC[c];
    }
    return c;
}

#pragma thumb on
s32 iSAL1_AudioManager_DS_SetupDss(void *o, UnkEntry_02059f38 *e) {
    u32 i;
    ChannelData_Exp_NDS *r;
    for (i = 0; i < ((u32 (*)(const char *))AudioUtil_StrLen)(e->f50); i++) {
        if (e->f50[i] == '\\') {
            e->f50[i] = '/';
        }
        e->f50[i] = lower_02059f38(e->f50[i]);
    }
    r = (ChannelData_Exp_NDS *)((void * (*)(s32, s32, s32))Audio_Alloc)(0xc, 1, 0);
    if (r != NULL) {
        r->typeId = ((s32 (*)(void *))Audio_HashString)(data_0210998c);
        r->vtable = ChannelData_Exp_NDS_vtable;
        r->unk_08 = 0;
    }
    if (r == NULL) {
        return 1;
    }
    e->f58 = 0;
    e->f38 = 1000;
    e->f5a = 9;
    e->f30 = 0x05622000;
    e->f56 = 4;
    e->f48 = r;
    e->f34 = 0;
    e->f54 = 2;
    r->unk_08 = 0;
    return 0;
}

s32 iSAL1_AudioManager_DS_SetupDswFromMemory(void *o, UnkDst_02059fd8 *d, UnkSrc_02059fd8 *s, s32 n) {
    UnkSub_02059fd8 *sub = &s->sub;
    d->f34 = s->f24;
    d->f58 = 3;
    d->f38 = n - 0xc;
    d->f30 = sub->f2 << 12;
#ifdef PLATFORM_DC
    dc_snd_sample_loaded((const void *)d->f34, d->f38, sub->type);
#endif
    switch (sub->type) {
    case 2: d->f5a = 9; break;
    case 0: d->f5a = 7; break;
    case 1: d->f5a = 8; break;
    }
    return 0;
}

s32 iSAL1_AudioManager_DS_Update(s32 p0, s32 p1) {
    NNS_SndMain();
    s32 t0 = SND_GetChannelStatus();
    *(u32 *)((u8 *)p0 + 0x168) = t0;
    s32 t1 = iSAL1_AudioManager_Update((UnkObj_02058608 *)p0, p1);
    s32 v2 = t1;
    if (t1 == 0) {
        v2 = 0;
    }
    return v2;
}

s32 iSAL1_AudioManager_DS_GetActiveChannelMask(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x168);
}

#pragma thumb reset

/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */

struct UnkObj_w17 {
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
    virtual void v29(s32 k); /* 0xa4: lock set k */
    virtual void v2a(s32 k); /* 0xa8: unlock set k */
    virtual void v2b();      /* 0xac */
    u8 pad4[0x2c];
    iSAL0_List set[5];       /* 0x30 */
};

/* iteration helpers (inlined in the originals) */
static inline BOOL PtrSet_w17_Next(iSAL0_List *s, s32 *pos) {
    s32 i = ++*pos;
    for (; *pos < s->capacity; ++*pos) {
        if (s->items[i]) { s->cursor = i; return TRUE; }
    }
    return FALSE;
}

static inline void *PtrSet_w17_Get(iSAL0_List *s) {
    if (s->cursor < 0) {
        return 0;
    }
    return s->items[s->cursor];
}

#pragma thumb on

extern "C" {

s32 iSAL1_AudioManager_DS_DebugPrintVoices(UnkObj_w17 *o) {
    Debug_Printf(data_02109ba4);
    Debug_Printf(data_02109bd0);
    Debug_Printf(data_02109bfc);
    o->set[4].cursor = -1;
    Debug_Printf(data_02109c28);
    while (PtrSet_w17_Next(&o->set[4], &o->set[4].cursor)) {
        switch (((s32 (*)(void *))iSAL1_Streamer_GetState)(PtrSet_w17_Get(&o->set[4]))) {
        case 1:
            Debug_Printf(data_02109c30);
            break;
        case 10:
            Debug_Printf(data_02109c34);
            break;
        case 0:
            Debug_Printf(data_02109c38);
            break;
        case 8:
            Debug_Printf(data_02109c3c);
            break;
        case 7:
            Debug_Printf(data_02109c40);
            break;
        case 9:
            Debug_Printf(data_02109c44);
            break;
        case 4:
            Debug_Printf(data_02109c48);
            break;
        case 3:
            Debug_Printf(data_02109c4c);
            break;
        case 2:
            Debug_Printf(data_02109c50);
            break;
        case 6:
            Debug_Printf(data_02109c54);
            break;
        case 5:
            break;
        }
        Debug_Printf(data_02109c58);
    }
    Debug_Printf(data_02109c5c);
    Debug_Printf(data_02109c60);
    o->set[0].cursor = -1;
    while (PtrSet_w17_Next(&o->set[0], &o->set[0].cursor)) {
        switch (((s32 (*)(void *))iSAL1_Channel_GetState)(PtrSet_w17_Get(&o->set[0]))) {
        case 1:
            Debug_Printf(data_02109c30);
            break;
        case 0:
            Debug_Printf(data_02109c38);
            break;
        case 6:
            Debug_Printf(data_02109c3c);
            break;
        case 4:
            Debug_Printf(data_02109c48);
            break;
        case 2:
            Debug_Printf(data_02109c50);
            break;
        case 5:
            Debug_Printf(data_02109c54);
            break;
        case 3:
            break;
        }
        Debug_Printf(data_02109c58);
    }
    Debug_Printf(data_02109c5c);
    return 0;
}
}

s32 iSAL1_AudioManager_DS_unk_0205a1ec(void) {
    return 1;
}

s32 iSAL1_AudioManager_DS_unk_0205a1f0(void) {
    return 1;
}

s32 iSAL1_AudioManager_DS_unk_0205a1f4(void) {
    return 1;
}

s32 iSAL1_AudioManager_DS_unk_0205a1f8(void) {
    return 1;
}

s32 iSAL1_AudioManager_DS_unk_0205a1fc(void) {
    return 1;
}

s32 iSAL1_AudioManager_DS_unk_0205a200(void) {
    return 1;
}

s32 ChannelData_Exp_NDS_deletingDtor(s32 p0) {
    _ZdlPv((void *)p0);
    return (s32)p0;
}

void ChannelData_Exp_NDS_dtor(void) {
}

s32 func_0205a214(s32 p0) {
    _ZdlPv((void *)p0);
    return (s32)p0;
}

void func_0205a220(void) {
}

s32 func_0205a224(s32 p0) {
    _ZdlPv((void *)p0);
    return (s32)p0;
}

#pragma thumb reset

