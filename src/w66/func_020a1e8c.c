#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x14];
    char *url;
    char *host;
    u8 pad2[0x20 - 0x1c];
    u16 port;
    u8 pad3[2];
    char *path;
    s32 secure;
} Url_020a1e8c;

extern char data_0210fc18[];
extern char data_0210fc20[];
extern char data_0210fc2c[];
extern char data_0210fc30[];

int func_020e392c(const char *a, const char *b, u32 n);
u32 func_020e39ac(const char *s, const char *set);
char *func_0209c140(const char *s);
int func_020e49ac(const char *s);
char *func_020e3954(const char *s, int c);

BOOL func_020a1e8c(Url_020a1e8c *u) {
    char *p;
    u32 n;
    s8 c;
    char *q;
    BOOL r;
    if (u == 0)
        return FALSE;
    p = u->url;
    if (p == 0)
        return FALSE;
    if (func_020e392c(p, data_0210fc18, 7) == 0) {
        u->secure = 0;
        p += 7;
    } else if (func_020e392c(p, data_0210fc20, 8) == 0) {
        u->secure = 1;
        p += 8;
    } else {
        return FALSE;
    }
    n = func_020e39ac(p, data_0210fc2c);
    c = p[n];
    p[n] = 0;
    u->host = func_0209c140(p);
    if (u->host == 0)
        return FALSE;
    p[n] = c;
    p += n;
    if (*p == ':') {
        p++;
        u->port = func_020e49ac(p);
        if (*(volatile u16 *)&u->port == 0)
            return FALSE;
        do {
            p++;
        } while (*p != 0 && *p != '/');
    } else {
        u->port = (u->secure == 1) ? 443 : 80;
    }
    if (*p == 0)
        p = data_0210fc30;
    p = func_0209c140(p);
    u->path = p;
    while ((q = func_020e3954(p, ' ')) != 0) {
        *q = '+';
        p = u->path;
    }
    r = FALSE;
    if (p != 0)
        r = TRUE;
    return r;
}

#pragma thumb reset
