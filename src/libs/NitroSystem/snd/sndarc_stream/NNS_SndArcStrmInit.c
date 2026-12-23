// flags: -O2,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    s32 initialized;
    u8 pad4[4];
    void *buf;
} UnkStrmMgr_020c8150;

typedef struct {
    u8 pad0[0x64];
    u8 file[0xb4];
    u32 active : 1;
    u8 pad11c[0xc];
    u32 f128;
    u8 f12c;
    u8 pad12d[7];
    u32 f134;
    u32 f138;
    u8 pad13c[0x14];
    s32 id;
    u8 pad154[0x28];
} UnkStrm_020c8150;

extern UnkStrmMgr_020c8150 sState_sndarc_stream;
extern u8 sFreeCommandList[];
extern u8 sDecodeBufferMutex[];
extern u8 sCommandBuffer[8][0x30];
extern u8 sDecodeBuffer[];
extern UnkStrm_020c8150 sStrmPlayer[4];
extern u8 sStrmThread[];

void NNS_SndArcStrmSetupPlayer(s32 a);
void NNS_FndInitList(void *list, u32 ofs);
void NNS_FndAppendListObject(void *list, void *obj);
void OS_InitMutex(void *mutex);
void FS_InitFile(void *file);
void NNS_SndStrmInit(UnkStrm_020c8150 *s);
void StrmThread_Init(void *a, s32 b);

#pragma thumb on
void NNS_SndArcStrmInit(s32 a0, s32 a1)
{
    s32 j;
    s32 i;

    if (sState_sndarc_stream.initialized) {
        NNS_SndArcStrmSetupPlayer(a1);
        return;
    }
    sState_sndarc_stream.initialized = 1;
    NNS_FndInitList(sFreeCommandList, 0);
    for (j = 0; j < 8; j++) {
        NNS_FndAppendListObject(sFreeCommandList, sCommandBuffer[j]);
    }
    OS_InitMutex(sDecodeBufferMutex);
    sState_sndarc_stream.buf = sDecodeBuffer;
    for (i = 0; i < 4; i++) {
        UnkStrm_020c8150 *s = &sStrmPlayer[i];
        s->active = 0;
        FS_InitFile(s->file);
        NNS_SndStrmInit(s);
        s->id = i;
        s->f12c = 0;
        s->f134 = 0;
        s->f138 = 0;
        s->f128 = 0;
    }
    NNS_SndArcStrmSetupPlayer(a1);
    StrmThread_Init(sStrmThread, a0);
}
#pragma thumb reset
