#include <nitro/types.h>

typedef struct {
    u8 pad0[0x80];
    void **f80;
    void **f84;
    u8 pad88[0x44];
    void *fcc;
    void *fd0;
    void *fd4;
    void *fd8;
    s8 fdc;
    u8 paddd[3];
    u32 fe0;
} UnkStruct_02057414;

extern void *sAudioHeapNames[];
extern char data_02109558[];
extern char data_02109568[];
extern u8 gAudioHeapMan;

void *Audio_Alloc(u32 size, u32 n, u32 flag);
void *iSAudioHeap_ctorWithMemory(void *p, u32 a, u32 b, void *c);
void *iSAudioHeap_ctor(void *p, const char *name);
void AudioUtil_SPrintf(char *, const char *, ...);
void iSAudioHeapMan_Init(s32 n, const char *s);
void iSAudioHeapMan_AddHeap(void *p);
void iSAudioHeapMan_SetActiveDataHeapById(void *p);
void iSAudioHeapMan_SetActiveSramHeapById(void *p);

#pragma thumb on
BOOL iSAL1_AudioManager_CreateHeaps(UnkStruct_02057414 *o, u32 a, u32 b, u32 c, u32 d, s8 n)
{
    char buf[0x20];
    void *p;
    u8 i;
    s32 cnt;

    if (o->fd4 != NULL) {
        return TRUE;
    }
    if (o->fe0 != 0) {
        return TRUE;
    }
    p = Audio_Alloc(0x38, 1, 0);
    if (p != NULL) {
        p = iSAudioHeap_ctorWithMemory(p, a, b, sAudioHeapNames[2]);
    }
    o->fd4 = p;
    p = Audio_Alloc(0x38, 1, 0);
    if (p != NULL) {
        p = iSAudioHeap_ctorWithMemory(p, c, d, sAudioHeapNames[12]);
    }
    o->fcc = p;
    p = Audio_Alloc(0x38, 1, 0);
    if (p != NULL) {
        p = iSAudioHeap_ctor(p, sAudioHeapNames[1]);
    }
    o->fd8 = p;
    p = Audio_Alloc(0x38, 1, 0);
    if (p != NULL) {
        p = iSAudioHeap_ctor(p, sAudioHeapNames[6]);
    }
    o->fd0 = p;
    cnt = n;
    o->fdc = cnt;
    iSAudioHeapMan_Init(cnt * 2 + 4, data_02109558);
    iSAudioHeapMan_AddHeap(o->fd4);
    iSAudioHeapMan_AddHeap(o->fcc);
    iSAudioHeapMan_AddHeap(o->fd8);
    iSAudioHeapMan_AddHeap(o->fd0);
    i = 0;
    if ((o->f84 = Audio_Alloc(4, cnt, 0)) == NULL) {
        return TRUE;
    }
    o->f80 = Audio_Alloc(4, cnt, i);
    if (o->f84 == NULL) {
        return TRUE;
    }
    for (; i < cnt; i++) {
        AudioUtil_SPrintf(buf, data_02109568, sAudioHeapNames[0], i);
        p = Audio_Alloc(0x38, 1, 0);
        if (p != NULL) {
            p = iSAudioHeap_ctor(p, buf);
        }
        if (p != NULL) {
            o->f80[i] = p;
            iSAudioHeapMan_AddHeap(p);
        }
        AudioUtil_SPrintf(buf, data_02109568, sAudioHeapNames[9], i);
        p = Audio_Alloc(0x38, 1, 0);
        if (p != NULL) {
            p = iSAudioHeap_ctor(p, buf);
        }
        if (p != NULL) {
            o->f84[i] = p;
            iSAudioHeapMan_AddHeap(p);
        }
    }
    iSAudioHeapMan_SetActiveDataHeapById(sAudioHeapNames[5]);
    iSAudioHeapMan_SetActiveSramHeapById(sAudioHeapNames[13]);
    gAudioHeapMan = 1;
    o->fe0 = 1;
    return FALSE;
}
#pragma thumb reset
