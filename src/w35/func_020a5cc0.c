#include <nitro/types.h>

#pragma thumb on

extern char data_02110424[];
extern char data_0211042c[];
extern char data_02110430[];
char *func_020e3954(const char *s, int c);
int func_020e392c(const char *a, const char *b, int n);
BOOL func_020abca8(const char *src, const char *key, char *dst, int n);
int func_020e49ac(const char *s);

typedef struct {
    char *data;
    s32 cap;
    s32 len;
    s32 pos;
} Buf_020a5cc0;

int func_020a5cc0(void *p, Buf_020a5cc0 *b, char **body, s32 *code, s32 *size) {
    char tmp[16];
    char *nl;
    s32 v;
    s32 i;
    *body = 0;
    if (b->len < 5)
        return 0;
    nl = func_020e3954(b->data, '\n');
    if (nl != 0) {
        if (func_020e392c(nl - 5, data_02110424, 5) != 0)
            return 3;
        *nl = 0;
        if (!func_020abca8(b->data, data_0211042c, tmp, 16))
            return 3;
        *code = func_020e49ac(tmp);
        if (!func_020abca8(b->data, data_02110430, tmp, 16))
            return 3;
        v = func_020e49ac(tmp);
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
