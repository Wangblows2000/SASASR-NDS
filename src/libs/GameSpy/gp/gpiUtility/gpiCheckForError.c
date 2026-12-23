#include <nitro/types.h>

#pragma thumb on

extern char data_021114f0[];
extern char data_021114f8[];
extern char data_02111500[];
extern char data_0211150c[];

s32 strncmp(const void *a, const void *b, u32 n);
BOOL gpiValueForKey(const char *src, const char *key, char *dst, int n);
int atoi(const char *s);
char *strstr(const char *s, const char *sub);
void gpiCallErrorCallback(void *p, u32 a, s32 type);

BOOL gpiCheckForError(u8 **p, const char *s, s32 flag) {
    u8 *o = *p;
    char buf[0x10];
    if (strncmp(s, data_021114f0, 7) == 0) {
    if (gpiValueForKey(s, data_021114f8, buf, 0x10)) {
        *(s32 *)(o + 0x5b8) = atoi(buf);
    }
    if (!gpiValueForKey(s, data_02111500, (char *)o, 0x100)) {
            o[0] = 0;
        }
        if (flag) {
            BOOL b = strstr(s, data_0211150c) != 0 ? TRUE : FALSE;
            gpiCallErrorCallback(p, 4, b ? 1 : 0);
        }
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
