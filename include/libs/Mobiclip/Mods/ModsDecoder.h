#ifndef LIBS_MOBICLIP_MODS_MODSDECODER_H
#define LIBS_MOBICLIP_MODS_MODSDECODER_H

#include <nitro/types.h>
#include "base.h"

typedef struct ModsAudioChannel ModsAudioChannel;
typedef struct ModsCoeffTable ModsCoeffTable;
typedef struct ModsDecoder ModsDecoder;
typedef struct ModsDrawContext ModsDrawContext;
typedef struct ModsFilterParams ModsFilterParams;
typedef struct ModsHeader ModsHeader;
typedef struct ModsKeyFrame ModsKeyFrame;
typedef struct ModsPictureContext ModsPictureContext;
typedef struct ModsStream ModsStream;
typedef struct UnkStream_0205f710 UnkStream_0205f710;
typedef struct UnkStruct_0205f710_ModsDecoder_Init UnkStruct_0205f710_ModsDecoder_Init;
typedef struct UnkStruct_0205fcb4_ModsDecoder_Shutdown UnkStruct_0205fcb4_ModsDecoder_Shutdown;
typedef struct UnkStruct_0205fe58_ModsDecoder_NextFrame UnkStruct_0205fe58_ModsDecoder_NextFrame;

#define MUSIC_VOLUME_DEFAULT   70    /* 46 */
#define SFX_DISTANCE_NEAR      0x3e8000   /* 1000 units: no attenuation below */
#define SFX_DISTANCE_FAR       0xfa0000   /* 4000 units: not played beyond */
#define SFX_ATTENUATION_FAR    4000

typedef enum SpeechState {
    SPEECH_STATE_IDLE = 0,
    SPEECH_STATE_LOADED = 1,
    SPEECH_STATE_GET_CHANNEL = 2,
    SPEECH_STATE_START = 3,
    SPEECH_STATE_PLAYING = 4,
    SPEECH_STATE_FINISHED = 5
} SpeechState;

typedef enum RevengeMusicState {
    REVENGE_MUSIC_OFF = 0,
    REVENGE_MUSIC_START = 1,
    REVENGE_MUSIC_PLAYING = 2,
    REVENGE_MUSIC_FADING = 3
} RevengeMusicState;

typedef enum ModsAudioCodec {
    MODS_AUDIO_NONE = 0,
    MODS_AUDIO_CODEBOOK = 1,
    MODS_AUDIO_FIXED = 2
} ModsAudioCodec;

struct ModsAudioChannel {
    /* 000 */ const u8 *src;
    /* 004 */ s16 *dst;
    /* 008 */ u8 pad_8[0x1c4];
    /* 1cc */ u32 unk_1cc;  /* codec 2: set to 2 at the start */
    /* 1d0 */ u8 pad_1d0[0x6f0];
    /* 8c0 */ u8 codebook[0xc34];  /* codec 1, from the file */
    /* 14f4 */ u32 unk_14f4;  /* codec 1: set to 2 at the start */
};

struct ModsCoeffTable {
    /* 000 */ u16 codes[0x1000];  /* variable length codes of the coefficients; bit layout not decoded */
    /* 2000 */ u8 maxLevel[2][0x40];  /* largest level for a run; [1] = last coefficient */
    /* 2080 */ u8 maxRun[2][0x40];  /* largest run + 1 for a level */
};

struct ModsHeader {
    /* 000 */ char magic [4];  /* "MODS" */
    /* 004 */ char variant [2];  /* "N2" or "N3" */
    /* 006 */ u16 version;  /* 10 */
    /* 008 */ u32 frameCount;
    /* 00c */ u32 width;  /* <= 100 */
    /* 010 */ u32 height;
    /* 014 */ u32 frameRate;  /* 8.24 frames per second */
    /* 018 */ u16 audioCodec;  /* ModsAudioCodec */
    /* 01a */ u16 audioChannels;
    /* 01c */ u32 sampleRate;  /* 0 = no audio */
    /* 020 */ u32 maxFrameSize;  /* stream buffers have this + 400 */
    /* 024 */ u32 codebookOffset;  /* c34 bytes for each channel, 0 = none */
    /* 028 */ u32 keyFrameIndexOffset;
    /* 02c */ u32 keyFrameCount;
};

struct ModsDrawContext {
    /* 000 */ const u8 *luma;
    /* 004 */ const u8 *chroma;
    /* 008 */ u16 *dst;
    /* 00c */ u32 dstStride;  /* bytes */
    /* 010 */ u32 width;
    /* 014 */ u32 height;
    /* 018 */ const u8 *rgb5ClampTable;
};

struct ModsDecoder {
    /* 000 */ ModsStream *stream;
    /* 004 */ ModsHeader header;  /* > c frameCount, 10 width, 14 height, 18 frameRate, 1c codec, 1e channels, 20 sampleRate, 24 maxFrameSize, 28 codebookOffset, 2c, 30 */
    /* 034 */ ModsPictureContext *picture;
    /* 038 */ u32 (*decodePicture)(ModsPictureContext *);  /* returns the bytes used */
    /* 03c */ ModsDrawContext draw;  /* width +4c, height +50, table +54 */
    /* 058 */ ModsAudioChannel *audio;  /* [audioChannels] */
    /* 05c */ u8 **lumaBuffers;  /* [bufferCount], each height * 100 */
    /* 060 */ u8 **chromaBuffers;  /* [bufferCount], each height / 2 * 100 */
    /* 064 */ u32 *quantizers;  /* [bufferCount] */
    /* 068 */ u8 *filteredLuma;  /* made on the first filtered frame */
    /* 06c */ u8 *filteredChroma;
    /* 070 */ u8 *streamBuffers[2];
    /* 078 */ u32 frameSizes[2];  /* size word >> 14 */
    /* 080 */ u32 frameOffsets[2];  /* start of the data in the buffer (sector remainder) */
    /* 088 */ u32 audioBlockCounts[2];  /* size word & 3fff */
    /* 090 */ s32 streamIndex;  /* buffer of the current frame */
    /* 094 */ ModsKeyFrame *keyFrames;
    /* 098 */ u32 framesRead;
    /* 09c */ u32 framesDrawn;  /* drawn or skipped */
    /* 0a0 */ u32 framesDecoded;
    /* 0a4 */ s32 bufferCount;  /* >= 6 */
    /* 0a8 */ s32 refIndices[6];  /* buffer number of the current and the five previous pictures */
    /* 0c0 */ u32 drawIndex;
    /* 0c4 */ u32 audioBlocksTotal;  /* channels * blocks of the current frame */
    /* 0c8 */ u32 audioBlocksDecoded;
    /* 0cc */ u32 audioChannel;  /* next channel */
    /* 0d0 */ u32 streamStart;  /* stream position when it was opened */
};

struct ModsStream {
    /* 000 */ void **vtable;  /* 0 dtor, 4 deletingDtor, 8 Seek(pos), c Read(buf, size), 10 ReadAsync(buf, size), 14 WaitAsync, 18 Close */
    /* 004 */ u32 size;
    /* 008 */ u32 pos;
};

struct ModsFilterParams {
    /* 000 */ const u8 *luma;  /* 04 */
    /* 004 */ const u8 *chroma;
    /* 008 */ u8 *dstLuma;  /* 0c */
    /* 00c */ u8 *dstChroma;
    /* 010 */ u32 width;  /* 14 */
    /* 014 */ u32 height;
    /* 018 */ u32 quantizer;  /* index of the strength tables behind the code */
    /* 01c */ const u8 *clampTable;
    /* 020 */ u32 singlePass;  /* 1: only the first of the two passes */
};

struct ModsKeyFrame {
    /* 000 */ u32 unk_0;
    /* 004 */ u32 unk_4;
};

struct ModsPictureContext {
    /* 000 */ u8 *src;  /* stream position, moved on by picture and audio decoding */
    /* 004 */ u32 width;
    /* 008 */ u32 height;
    /* 00c */ u8 *lumaRefs[6];  /* [0] = picture to decode, [1..5] = older ones; line width 100 */
    /* 024 */ u8 *chromaRefs[6];  /* Co in the left, Cg in the right 80 bytes of each line */
    /* 03c */ const void *coeffTableA;  /* ModsCoeffTable */
    /* 040 */ const void *coeffTableB;
    /* 044 */ const u8 *clampTable;  /* table + 40 */
    /* 048 */ u8 pad_48[0x36c];
    /* 3b4 */ u32 quantizer;  /* kept for the filter, which reads its strength tables with it */
    /* 3b8 */ u8 pad_3b8[0x9c];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kModsCoeffTableB[];

BOOL ModsDecoder_Init(UnkStruct_0205f710_ModsDecoder_Init *p, UnkStream_0205f710 *s, u32 n);
void ModsDecoder_Shutdown(UnkStruct_0205fcb4_ModsDecoder_Shutdown *p);
s32 ModsDecoder_GetSampleRate(u8 *p0);
s32 ModsDecoder_GetFrameRate(u8 *p0);
s32 ModsDecoder_GetFrameCount(u8 *p0);
s32 ModsDecoder_GetSamplesPerBlock(u8 *p0);
BOOL ModsDecoder_NextFrame(UnkStruct_0205fe58_ModsDecoder_NextFrame *p);
BOOL ModsDecoder_DecodeFrame(ModsDecoder *p);
BOOL ModsDecoder_DrawFrame(ModsDecoder *s, u32 a1, u32 a2, u32 mode);
s32 ModsDecoder_SkipFrame(u8 *p0);
s32 ModsDecoder_GetAudioBlockCount(u8 *p0);
BOOL ModsDecoder_DecodeAudioBlock(ModsDecoder *p, u32 a);
u32 arm_020eda8c(ModsAudioChannel *e);
void arm_020ee44c(ModsAudioChannel *e);
void arm_020f9f94(ModsFilterParams *p);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MOBICLIP_MODS_MODSDECODER_H */
