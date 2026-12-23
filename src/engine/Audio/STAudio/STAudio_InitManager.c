// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0205ddf4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(void *a, u32 b, void *c, u32 d, s8 e);
    virtual void v8();
};

struct UnkStruct_02118b74 {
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

extern UnkStruct_02118b74 sOwnsSramMemory;
extern char data_0210a3cc[];
extern char data_0210a3d8[];
extern u8 gAudioRootPath[];

void AudioUtil_SNPrintf(char *buf, u32 size, const char *fmt, ...);
void *STAudio_CreateChannel(u8 i, char *name, UnkObj_0205ddf4 *o);
void *STAudio_CreateStreamer(u8 i, char *name, UnkObj_0205ddf4 *o);
void iSAL1_AudioManager_AddChannel(UnkObj_0205ddf4 *o, void *r);
void iSAL1_AudioManager_AddStreamer(UnkObj_0205ddf4 *o, void *r);
void AudioUtil_StrNCpy(void *dst, const char *src, u32 size);

s32 STAudio_InitManager(UnkObj_0205ddf4 *obj, const char *name, s32 n1, s32 n2) {
    char buf[0x80];
    s32 i;
    void *r;
    if (obj == NULL) {
        return 1;
    }
    sOwnsSramMemory.f4 = obj;
    sOwnsSramMemory.f4->v7(sOwnsSramMemory.f10, sOwnsSramMemory.fc, sOwnsSramMemory.f8, sOwnsSramMemory.f14, sOwnsSramMemory.f1);
    sOwnsSramMemory.f4->v8();
    for (i = 0; i < n1; i++) {
        AudioUtil_SNPrintf(buf, 0x80, data_0210a3cc, i);
        r = STAudio_CreateChannel(i, buf, sOwnsSramMemory.f4);
        if (r != NULL) {
            iSAL1_AudioManager_AddChannel(sOwnsSramMemory.f4, r);
        }
    }
    for (i = 0; i < n2; i++) {
        AudioUtil_SNPrintf(buf, 0x80, data_0210a3d8, i);
        r = STAudio_CreateStreamer(i, buf, sOwnsSramMemory.f4);
        if (r != NULL) {
            iSAL1_AudioManager_AddStreamer(sOwnsSramMemory.f4, r);
        }
    }
    if (sOwnsSramMemory.f4 != NULL) {
        AudioUtil_StrNCpy(gAudioRootPath, name, 0x40);
    }
    return 0;
}

}

#pragma thumb reset
