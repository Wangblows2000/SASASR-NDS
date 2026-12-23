// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w18/vobj.h>

#pragma thumb on

struct UnkSub_0205df18 {
    u8 pad0[4];
    const char *f4;
};

struct UnkMgr_0205df18 {
    W18_VTABLE
    u8 pad4[0x5c];
    UnkSub_0205df18 f60;
};

struct UnkStruct_02118b74 {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    UnkMgr_0205df18 *f4;
};

struct UnkFile_0205df18 {
    u8 data[0xb4];
};

struct UnkObj_0205df18 {
    u8 data[0x91c];
};

extern "C" {

extern UnkStruct_02118b74 sOwnsSramMemory;
extern char data_0210a3e4[];
extern char data_0210a414[];
extern char data_0210a434[];
extern char data_0210a44c[];

void iSAudioHeapMan_PrintReport(void);
void Debug_Printf(const char *fmt, ...);
void AudioFile_ctor(UnkFile_0205df18 *f);
void AudioFile_dtor(UnkFile_0205df18 *f);
s32 AudioFile_Open(UnkFile_0205df18 *f, const char *name, s32 a, s32 b, u8 d);
s32 AudioFile_GetSize(UnkFile_0205df18 *f, s32 *size);
s32 AudioFile_Read(UnkFile_0205df18 *f, void *buf, s32 n, s32 *got, s32 e);
void AudioFile_Close(UnkFile_0205df18 *f);
void *_Znam(u32 size);
void _ZdaPv(void *p);
void iSAL2_XmlReader_ctor(UnkObj_0205df18 *o, UnkMgr_0205df18 *m);
void iSAL2_XmlReader_dtor(UnkObj_0205df18 *o);
s32 AudioXmlParser_Parse(UnkObj_0205df18 *o, void *buf, s32 len);

s32 STAudio_LoadXml(const char *name) {
    UnkFile_0205df18 file;
    UnkObj_0205df18 obj;
    s32 size;
    s32 got;
    UnkSub_0205df18 *sub;
    void *buf;
    s32 err;

    if (sOwnsSramMemory.f4 == NULL) {
        return 1;
    }
    sOwnsSramMemory.f4->v17();
    iSAudioHeapMan_PrintReport();
    sub = &sOwnsSramMemory.f4->f60;
    Debug_Printf(data_0210a3e4, sub->f4, name);
    AudioFile_ctor(&file);
    if (AudioFile_Open(&file, name, 1, 0, 0) != 0) {
        Debug_Printf(data_0210a414, name);
        sOwnsSramMemory.f4->v16();
        AudioFile_dtor(&file);
        return 1;
    }
    Debug_Printf(data_0210a434, name);
    AudioFile_GetSize(&file, &size);
    if (size <= 0) {
        AudioFile_Close(&file);
        sOwnsSramMemory.f4->v16();
        AudioFile_dtor(&file);
        return 1;
    }
    buf = _Znam(size);
    AudioFile_Read(&file, buf, size, &got, 0);
    if (got != size) {
        AudioFile_Close(&file);
        sOwnsSramMemory.f4->v16();
        AudioFile_dtor(&file);
        return 1;
    }
    iSAL2_XmlReader_ctor(&obj, sOwnsSramMemory.f4);
    err = AudioXmlParser_Parse(&obj, buf, size);
    _ZdaPv(buf);
    if (err != 0) {
        AudioFile_Close(&file);
        sOwnsSramMemory.f4->v16();
        iSAL2_XmlReader_dtor(&obj);
        AudioFile_dtor(&file);
        return 1;
    }
    AudioFile_Close(&file);
    sOwnsSramMemory.f4->v16();
    iSAudioHeapMan_PrintReport();
    Debug_Printf(data_0210a44c, sub->f4);
    iSAL2_XmlReader_dtor(&obj);
    AudioFile_dtor(&file);
    return 0;
}

}

#pragma thumb reset
