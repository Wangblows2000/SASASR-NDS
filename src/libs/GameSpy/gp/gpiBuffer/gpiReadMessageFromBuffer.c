#include <nitro/types.h>

#pragma thumb on

extern char data_02110424[];
extern char data_0211042c[];
extern char data_02110430[];
char *strchr(const char *s, int c);
int strncmp(const char *a, const char *b, int n);
BOOL gpiValueForKey(const char *src, const char *key, char *dst, int n);
int atoi(const char *s);

typedef struct {
    char *data;
    s32 cap;
    s32 len;
    s32 pos;
} Buf_020a5cc0;

int gpiReadMessageFromBuffer(void *p, Buf_020a5cc0 *b, char **body, s32 *code, s32 *size) {
    char tmp[16];
    char *nl;
    s32 v;
    s32 i;
    *body = 0;
    if (b->len < 5)
        return 0;
    nl = strchr(b->data, '\n');
    if (nl != 0) {
        if (strncmp(nl - 5, data_02110424, 5) != 0)
            return 3;
        *nl = 0;
        if (!gpiValueForKey(b->data, data_0211042c, tmp, 16))
            return 3;
        *code = atoi(tmp);
        if (!gpiValueForKey(b->data, data_02110430, tmp, 16))
            return 3;
        v = atoi(tmp);
        i = v + 1;
        if (b->len > i + (nl - b->data)) {
            if (nl[i] != 0)
                return 3;
            *body = nl + 1;
            *size = v;
            b->pos = i + (nl - b->data) + 1;
        } else {
            *nl = '\n';
        }
    }
    return 0;
}

#pragma thumb reset
