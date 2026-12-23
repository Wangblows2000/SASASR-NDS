#include <nitro/types.h>

#pragma thumb on

extern char data_021116b4[];
extern char data_021116c0[];
extern char data_021116cc[];
extern char data_021116d8[];

s32 strncmp(const void *a, const void *b, u32 n);
void ProcessPlayerAuth(char *s, s32 len);
void ProcessGetPid(char *s, s32 len);
void ProcessGetData(char *s, s32 len);
void ProcessSetData(char *s, s32 len);

void ProcessStatement(char *s, s32 len) {
    s[len] = 0;
    if (strncmp(s, data_021116b4, 8) == 0) {
        ProcessPlayerAuth(s, len);
    } else if (strncmp(s, data_021116c0, 9) == 0) {
        ProcessGetPid(s, len);
    } else if (strncmp(s, data_021116c0, 9) == 0) {
        ProcessGetPid(s, len);
    } else if (strncmp(s, data_021116cc, 8) == 0) {
        ProcessGetData(s, len);
    } else if (strncmp(s, data_021116d8, 8) == 0) {
        ProcessSetData(s, len);
    }
}

#pragma thumb reset
