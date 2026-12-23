#ifndef LIBS_MOBICLIP_MODS_MODSFILESTREAM_H
#define LIBS_MOBICLIP_MODS_MODSFILESTREAM_H

#include <nitro/types.h>
#include "base.h"
#include "libs/Mobiclip/Mods/ModsDecoder.h"

typedef struct FSFile FSFile;
typedef struct ModsFastMem ModsFastMem;
typedef struct ModsFileStream ModsFileStream;
typedef struct ModsStream ModsStream;

typedef enum ModsFilterMode {
    MODS_FILTER_NONE = 0,
    MODS_FILTER_SINGLE = 1,
    MODS_FILTER_FULL = 2
} ModsFilterMode;

struct ModsFastMem {
    /* 000 */ const void *rgb5ClampTable;  /* copies, null = not copied */
    /* 004 */ const void *coeffTableA;
    /* 008 */ const void *decoderCode;
    /* 00c */ u32 dtcmLeft;
    /* 010 */ u8 *dtcm;
    /* 014 */ u32 itcmLeft;
    /* 018 */ u8 *itcm;
    /* 01c */ u32 unk_1c;  /* no user */
    /* 020 */ const void *pixelClampTable;
};

struct ModsFileStream {
    /* 000 */ ModsStream base;
    /* 00c */ FSFile *file;  /* +24 start, +28 end, +2c current offset are read directly */
    /* 010 */ u8 isReading;
};

#ifdef __cplusplus
extern "C" {
#endif

void *ModsFileStream_Alloc(u32 size);
void ModsFileStream_Free(void *p);
s32 ModsFileStream_Init(u8 *p0, u8 *p1);
BOOL ModsFileStream_Seek(ModsFileStream *p, u32 x);
s32 ModsFileStream_Read(u8 *p0, s32 p1, s32 p2);
s32 ModsFileStream_ReadAsync(u8 *p0, s32 p1, s32 p2);
void ModsFileStream_WaitAsync(u8 *p0);
void ModsFileStream_Close(u8 *p0);
void ModsFileStream_dtor(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MOBICLIP_MODS_MODSFILESTREAM_H */
