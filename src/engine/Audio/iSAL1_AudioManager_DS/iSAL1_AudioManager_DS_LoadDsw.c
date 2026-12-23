#include <nitro/types.h>

typedef struct {
    u8 pad0[0x30];
    fx32 f30;
    void *f34;
    s32 f38;
    u8 pad3c[0xc];
    void *f48;
    u8 pad4c[4];
    char *f50;
    u8 pad54[4];
    u8 f58;
    u8 pad59;
    u8 f5a;
} UnkStruct_02059db4;

typedef struct {
    void *vtbl;
    u32 hash;
    u32 f8;
} UnkRes_02059db4;

typedef struct {
    u8 type;
    u8 pad1;
    u16 scale;
    u32 f4;
    s32 count;
} UnkHdr_02059db4;

typedef struct {
    u8 data[0xb4];
} UnkFile_02059db4;

extern u8 __upper_mapC[];
extern char data_0210998c[];
extern u8 ChannelData_Exp_NDS_vtable[];
extern char data_02109aec[];
extern char data_02109b0c[];
extern char data_02109b44[];
extern char data_02109b84[];

u32 AudioUtil_StrLen(const char *s);
void *Audio_Alloc(u32 size, u32 n, u32 flag);
u32 Audio_HashString(const char *s);
void AudioFile_ctor(UnkFile_02059db4 *f);
void AudioFile_dtor(UnkFile_02059db4 *f);
s32 AudioFile_Open(UnkFile_02059db4 *f, const char *name, s32 a, s32 b, u8 d);
s32 AudioFile_GetSize(UnkFile_02059db4 *f, s32 *size);
void Debug_Printf(const char *fmt, ...);
s32 AudioFile_Read(UnkFile_02059db4 *f, void *buf, s32 n, s32 *got, s32 e);
void AudioFile_Close(UnkFile_02059db4 *f);

#pragma thumb on
s32 iSAL1_AudioManager_DS_LoadDsw(void *unused, UnkStruct_02059db4 *o)
{
    UnkFile_02059db4 file;
    u8 buf16[0x10];
    UnkHdr_02059db4 hdr;
    s32 size;
    u8 buf8[8];
    s32 dummy;
    s32 got;
    void *data;
    u32 i;
    UnkRes_02059db4 *res;
    s32 n;
    s32 c;

    for (i = 0; i < AudioUtil_StrLen(o->f50); i++) {
        if (o->f50[i] == '\\') {
            o->f50[i] = '/';
        }
        c = o->f50[i];
        o->f50[i] = (c >= 0 && c < 0x80) ? __upper_mapC[c] : c;
    }
    res = Audio_Alloc(0xc, 1, 0);
    if (res != NULL) {
        res->hash = Audio_HashString(data_0210998c);
        res->vtbl = ChannelData_Exp_NDS_vtable;
        res->f8 = 0;
    }
    if (res == NULL) {
        return 1;
    }
    AudioFile_ctor(&file);
    if (AudioFile_Open(&file, o->f50, 1, 0, 0) != 0) {
        AudioFile_dtor(&file);
        return 1;
    }
    AudioFile_GetSize(&file, &size);
    Debug_Printf(data_02109aec, o->f50, size);
    dummy = 0;
    AudioFile_Read(&file, buf16, 0x10, &dummy, 0);
    AudioFile_Read(&file, buf8, 8, &dummy, 0);
    AudioFile_Read(&file, &hdr, 0xc, &dummy, 0);
    n = hdr.count * 4 + 1;
    data = Audio_Alloc(1, n, 1);
    if (data == NULL) {
        Debug_Printf(data_02109b0c);
        AudioFile_dtor(&file);
        return 1;
    }
    got = 0;
    AudioFile_Read(&file, data, n, &got, 0);
    if (got != n) {
        Debug_Printf(data_02109b44, n, got);
        AudioFile_dtor(&file);
        return 1;
    }
    AudioFile_Close(&file);
    o->f34 = data;
    o->f58 = 3;
    o->f48 = res;
    o->f38 = n;
    o->f30 = hdr.scale << 12;
    switch (hdr.type) {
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
    AudioFile_dtor(&file);
    return 0;
}
#pragma thumb reset
