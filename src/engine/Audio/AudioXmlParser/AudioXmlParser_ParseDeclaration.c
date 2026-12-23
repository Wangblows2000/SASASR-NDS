#include <nitro/types.h>

extern char data_021092ac[];
extern char data_021092b4[];
extern char data_021092b8[];
extern char data_021092c0[];
extern const char *kXmlEncodings[];
s32 AudioUtil_MemCmp(const char *a, const char *b, u32 n);
char *AudioMemory_Find(const char *s, u32 n, const char *key, u32 keylen);
char *AudioUtil_MemChr(const char *s, s32 c, u32 n);
void AudioUtil_ParseFixed(s32 *out, const char *s);

#pragma thumb on
char *AudioXmlParser_ParseDeclaration(void *unused, char *s, u32 len, s32 *out1, u32 *out2)
{
    char *end;
    u32 n;
    char *p;
    char *q;

    if (AudioUtil_MemCmp(s, data_021092ac, 5) != 0) {
        return NULL;
    }
    end = AudioMemory_Find(s, len, data_021092b4, 2);
    if (end == NULL) {
        return NULL;
    }
    n = end - s;
    p = AudioMemory_Find(s, n, data_021092b8, 7);
    if (p != NULL) {
        q = AudioUtil_MemChr(p, '"', end - p);
        if (q != NULL) {
            char *q1 = q + 1;
            if (AudioUtil_MemChr(q1, '"', end - q1) != NULL) {
                s32 v;
                AudioUtil_ParseFixed(&v, q1);
                *out1 = v;
            }
        }
    }
    p = AudioMemory_Find(s, n, data_021092c0, 8);
    if (p != NULL) {
        q = AudioUtil_MemChr(p, '"', end - p);
        if (q != NULL) {
            char *q1 = q + 1;
            char *r = AudioUtil_MemChr(q1, '"', end - q1);
            if (r != NULL) {
                u32 i;
                u32 l;
                i = 0;
                l = r - q1;
                for (; i < 2; i++) {
                    if (AudioUtil_MemCmp(q1, kXmlEncodings[i], l) == 0) {
                        *out2 = i;
                        break;
                    }
                }
            }
        }
    }
    return end + 2;
}
#pragma thumb reset
