#include <nitro/types.h>

extern char data_02109304[];
s32 sscanf(const char *s, const char *fmt, ...);

#pragma thumb on
void AudioUtil_ParseFixed(s32 *out, const char *s) {
    float f;
    sscanf(s, data_02109304, &f);
    *out = (s32)((f > 0.0f) ? (f * 4096.0f + 0.5f) : (f * 4096.0f - 0.5f));
}
#pragma thumb reset
