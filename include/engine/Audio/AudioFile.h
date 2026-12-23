#ifndef ENGINE_AUDIO_AUDIOFILE_H
#define ENGINE_AUDIO_AUDIOFILE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AudioFile AudioFile;
typedef struct Statics_020ebe1c Statics_020ebe1c;

struct AudioFile {
    /* 000 */ void **vtable;  /* 0 dtor, 4 deletingDtor */
    /* 004 */ s32 unk_4;
    /* 008 */ void *file;  /* FSFile, 48h bytes from Audio_Alloc */
    /* 00c */ s32 unk_c;
    /* 010 */ u8 unk_10;  /* 0 in the constructor, OpenPath and Close; never set here */
    /* 011 */ u8 unk_11;
    /* 012 */ u8 pad_12[0x2];
    /* 014 */ s32 unk_14;
    /* 018 */ s32 unk_18;
    /* 01c */ u32 *unk_1c;  /* one allocated word */
    /* 020 */ u32 position;  /* bytes read so far */
    /* 024 */ s32 unk_24;
    /* 028 */ u32 size;
    /* 02c */ s32 unk_2c;
    /* 030 */ char path [0x80];
    /* 0b0 */ s32 unk_b0;  /* size b4 from the stack objects in seg21 */
};

struct Statics_020ebe1c {
    fx32 degToRad, full, two, pi;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebe1c sAngleConstants_AudioFile;
extern u8 AudioFile_vtable[];

s32 AudioFile_ctor(u8 *p0);
void AudioFile_dtor(u8 *p0);
s32 AudioFile_deletingDtor(u8 *p0);
s32 AudioFile_OpenPath(AudioFile *o, void *src, s32 mode);
s32 AudioFile_Close(u8 *p0);
s32 AudioFile_Read(u8 *p0, s32 p1, s32 p2, u8 *p3);
s32 AudioFile_GetSize(u8 *p0, u8 *p1);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_AUDIOFILE_H */
