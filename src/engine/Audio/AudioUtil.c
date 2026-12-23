#include <nitro/types.h>
#include "engine/Audio/AudioUtil.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/printf.h"
#include "libs/MSL/common/rand.h"
#include "libs/MSL/common/scanf.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"

#pragma thumb on
void AudioUtil_ParseFixed(s32 *out, const char *s) {
    float f;
    sscanf((char *)s, data_02109304, &f);
    *out = (s32)((f > 0.0f) ? (f * 4096.0f + 0.5f) : (f * 4096.0f - 0.5f));
}

s32 AudioUtil_ParseInt(const char *s) {
    return ((s32 (*)(const char *))atoi)(s);
}

void AudioUtil_SPrintf(void *dst, const char *fmt, ...) {
    __builtin_va_list ap;
    __builtin_va_start(ap, fmt);
    ((int (*)(char *, const char *, __builtin_va_list))vsprintf)((char *)dst, fmt, ap);
    __builtin_va_end(ap);
}

void AudioUtil_SNPrintf(char *buf, u32 n, const char *fmt, ...) {
    __builtin_va_list ap;
    __builtin_va_start(ap, fmt);
    ((int (*)(char *, u32, const char *, __builtin_va_list))vsnprintf)(buf, n, fmt, ap);
    __builtin_va_end(ap);
}

s32 AudioUtil_StrCmp(const char *a, const char *b) {
    return strcmp(a, b);
}

#pragma thumb reset

static inline s32 lower_02057018(s32 c) {
    if (c >= 0 && c < 0x80) {
        c = __upper_mapC[c];
    }
    return c;
}

#pragma thumb on
s32 AudioUtil_StrCaseCmp(const char *a, const char *b) {
    s32 len = strlen(a);
    s32 i;
    if (len != strlen(b)) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        s32 cb = lower_02057018(b[i]);
        s32 ca = lower_02057018(a[i]);
        if (ca != cb) {
            return -1;
        }
    }
    return 0;
}

s32 AudioUtil_StrLen(const char *s) {
    return strlen(s);
}

void *AudioUtil_MemChr(const void *src, s32 c, u32 n) {
    return memchr(src, c, n);
}

void *AudioUtil_MemCpy(void *dst, const void *src, u32 n) {
    return memcpy(dst, src, n);
}

char *AudioUtil_StrCpy(char *dst, const char *src) {
    return strcpy(dst, src);
}

char *AudioUtil_StrNCpy(char *dst, const char *src, u32 n) {
    return strncpy(dst, src, n);
}

char *AudioUtil_StrStr(const char *s, const char *pat) {
    return strstr(s, pat);
}

s32 AudioUtil_Rand(void) {
    return rand();
}

s32 AudioUtil_VolumeToAttenuation(s32 *p)
{
    UnkTab_020570a4 t = kAttenuationTable;
    s32 i;
    t.e[0].minGain = 4003;
    t.e[1].minGain = 3898;
    t.e[2].minGain = 3781;
    t.e[3].minGain = 3651;
    t.e[4].minGain = 3507;
    t.e[5].minGain = 3348;
    t.e[6].minGain = 3175;
    t.e[7].minGain = 2986;
    t.e[8].minGain = 2783;
    t.e[9].minGain = 2566;
    t.e[10].minGain = 2338;
    t.e[11].minGain = 2101;
    t.e[12].minGain = 1857;
    t.e[13].minGain = 1612;
    t.e[14].minGain = 1369;
    t.e[15].minGain = 1135;
    t.e[16].minGain = 915;
    t.e[17].minGain = 714;
    t.e[18].minGain = 537;
    t.e[19].minGain = 387;
    t.e[20].minGain = 266;
    t.e[21].minGain = 172;
    t.e[22].minGain = 105;
    t.e[23].minGain = 59;
    t.e[24].minGain = 31;
    t.e[25].minGain = 14;
    t.e[26].minGain = 6;
    t.e[27].minGain = 2;
    t.e[28].minGain = 1;
    for (i = 0; i < 30; i++) {
        if (*p > t.e[i].minGain) {
            return t.e[i].attenuation;
        }
    }
    return 10000;
}

s32 AudioUtil_MemCmp(const void *a, const void *b, u32 n) {
    return memcmp(a, b, n);
}

void *AudioUtil_MemSet(void *dst, s32 c, u32 n) {
    return ((void *(*)(void *, s32, u32))memset)(dst, c, n);
}

#pragma thumb reset

