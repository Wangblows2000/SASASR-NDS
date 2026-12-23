#ifndef ENGINE_AUDIO_ISAL1_CHANNELDATA_H
#define ENGINE_AUDIO_ISAL1_CHANNELDATA_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Audio/iSAL1_Item.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct iSAL1_ChannelData iSAL1_ChannelData;
typedef struct iSAL1_Item iSAL1_Item;

struct iSAL1_ChannelData {
    /* 000 */ iSAL1_Item base;
    /* 030 */ fx32 sampleRate;  /* Hz; default 44100.0, loader: SWAV rate or 22050.0 for streams */
    /* 034 */ void *data;  /* sample data, NULL for a stream */
    /* 038 */ u32 dataSize;  /* 38 bytes; 1000 for a stream */
    /* 03c */ s32 offset;  /* XML "offset" */
    /* 040 */ s32 unk_40;  /* cleared only */
    /* 044 */ s32 unk_44;  /* cleared only */
    /* 048 */ void *platformData;  /* DS loader: 12-byte object with the type id of "ChannelData_Exp_NDS" */
    /* 04c */ s32 unk_4c;  /* cleared only */
    /* 050 */ char *path;  /* file path, allocated by the DS loader */
    /* 054 */ u16 channelCount;  /* default 1; 2 for streams; a sounder refuses SetPan when it is above 1 */
    /* 056 */ u8 bitsPerSample;  /* default 16; 4 for streams (ADPCM) */
    /* 057 */ u8 isStreaming;  /* XML "streaming" */
    /* 058 */ u8 unk_58;  /* 0; 3 after the data was loaded */
    /* 059 */ s8 fileFormat;  /* iSALFileFormat, XML "fileformat"; the DS loader iSAL1_AudioManager_DS_LoadChannelDataFileImpl reads it signed */
    /* 05a */ s8 encoding;  /* iSALEncoding; iSAL1_Channel_DS_Play reads it signed */
    /* 05b */ u8 unk_5b;  /* 3 */
    /* 05c */ u8 sourceType;  /* XML "type": 3 for "file", else 0 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 sChannelDataStatics[];
extern u8 iSAL1_ChannelData_vtable[];

iSAL1_ChannelData *iSAL1_ChannelData_ctorName(iSAL1_ChannelData *o, s32 name);
iSAL1_ChannelData *iSAL1_ChannelData_ctorId(iSAL1_ChannelData *o, s32 id);
s32 iSAL1_ChannelData_deletingDtor(s32 p0);
s32 iSAL1_ChannelData_dtor(s32 p0);
void __sinit_iSAL1_ChannelData_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAL1_CHANNELDATA_H */
