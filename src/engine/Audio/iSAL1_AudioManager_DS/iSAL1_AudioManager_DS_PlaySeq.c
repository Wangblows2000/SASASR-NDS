#include <nitro/types.h>

typedef struct {
    u8 pad0[0x16c];
    void *f16c;
    u8 f170[0xa0];
    u8 f210[4];
    void *f214;
    u8 pad218[2];
    u8 f21a;
} UnkStruct_02059adc;

extern u8 sSeqHeapCreated;
extern char data_02109a8c[];
extern char data_02109a9c[];
extern char data_02109ab8[];
void NNS_SndPlayerStopSeqAll(s32 a);
void NNS_SndHeapDestroy(void *p);
void *NNS_SndHeapCreate(void *p, s32 size);
BOOL NNS_SndArcInitWithResult(void *p, const char *s, void *buf, s32 n);
BOOL NNS_SndArcPlayerSetup(void *p);
BOOL NNS_SndArcLoadSeq(void *a, void *p);
void NNS_SndHandleInit(void *p);
BOOL NNS_SndArcPlayerStartSeq(void *p, void *a);
void Debug_Printf(const char *fmt, ...);

#pragma thumb on
s32 iSAL1_AudioManager_DS_PlaySeq(UnkStruct_02059adc *o, void *a) {
    NNS_SndPlayerStopSeqAll(0);
    if (sSeqHeapCreated) {
        NNS_SndHeapDestroy(o->f16c);
        sSeqHeapCreated = 0;
    }
    o->f16c = NNS_SndHeapCreate(o->f214, 0x20800);
    sSeqHeapCreated = 1;
    o->f21a = 0;
    if (NNS_SndArcInitWithResult(o->f170, data_02109a8c, o->f16c, 0) && NNS_SndArcPlayerSetup(o->f16c)) {
        if (!NNS_SndArcLoadSeq(a, o->f16c)) {
            Debug_Printf(data_02109a9c);
        }
        NNS_SndHandleInit(o->f210);
        if (!NNS_SndArcPlayerStartSeq(o->f210, a)) {
            Debug_Printf(data_02109ab8);
        }
    }
    return 0;
}
#pragma thumb reset
