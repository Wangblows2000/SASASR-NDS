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

int strncmp(const char *a, const char *b, u32 n);
u32 strcspn(const char *s, const char *set);
char *goastrdup(const char *s);
int atoi(const char *s);
char *strchr(const char *s, int c);

BOOL ghiParseURL(Url_020a1e8c *u) {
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
    if (strncmp(p, data_0210fc18, 7) == 0) {
        u->secure = 0;
        p += 7;
    } else if (strncmp(p, data_0210fc20, 8) == 0) {
        u->secure = 1;
        p += 8;
    } else {
        return FALSE;
    }
    n = strcspn(p, data_0210fc2c);
    c = p[n];
    p[n] = 0;
    u->host = goastrdup(p);
    if (u->host == 0)
        return FALSE;
    p[n] = c;
    p += n;
    if (*p == ':') {
        p++;
        u->port = atoi(p);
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
    p = goastrdup(p);
    u->path = p;
    while ((q = strchr(p, ' ')) != 0) {
        *q = '+';
        p = u->path;
    }
    r = FALSE;
    if (p != 0)
        r = TRUE;
    return r;
}

#pragma thumb reset
