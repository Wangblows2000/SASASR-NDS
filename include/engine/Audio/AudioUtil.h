#ifndef ENGINE_AUDIO_AUDIOUTIL_H
#define ENGINE_AUDIO_AUDIOUTIL_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AttenuationEntry AttenuationEntry;
typedef struct Statics_020ebe3c Statics_020ebe3c;
typedef struct UnkTab_020570a4 UnkTab_020570a4;

struct AttenuationEntry {
    /* 000 */ s32 attenuation;  /* 1/100 dB, 10000 = silent */
    /* 004 */ s32 minGain;  /* fx12; the code writes 29 of these again on its stack copy */
};

struct Statics_020ebe3c {
    fx32 degToRad, full, two, pi;
};

struct UnkTab_020570a4 {
    AttenuationEntry e[30];
};

#ifdef __cplusplus
extern "C" {
#endif

extern const UnkTab_020570a4 kAttenuationTable;
extern u8 __upper_mapC[];
extern Statics_020ebe3c sAngleConstants_AudioUtil;
extern char data_02109304[];

void AudioUtil_ParseFixed(s32 *out, const char *s);
void AudioUtil_ParseInt(void);
void AudioUtil_SPrintf(void *dst, const char *fmt, ...);
void AudioUtil_SNPrintf(char *buf, u32 n, const char *fmt, ...);
void AudioUtil_StrCmp(void);
s32 AudioUtil_StrCaseCmp(const char *a, const char *b);
void AudioUtil_StrLen(void);
void AudioUtil_MemChr(void);
void AudioUtil_MemCpy(void);
void AudioUtil_StrCpy(void);
void AudioUtil_StrNCpy(void);
void AudioUtil_StrStr(void);
void AudioUtil_Rand(void);
s32 AudioUtil_VolumeToAttenuation(s32 *p);
void AudioUtil_MemCmp(void);
void AudioUtil_MemSet(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_AUDIOUTIL_H */
