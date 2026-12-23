#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1024];
    char url[0x100];      /* 0x1024 */
    char *host;           /* 0x1124 */
    char *path;           /* 0x1128 */
    u32 f112c;
    s32 ssl;              /* 0x1130 */
    u16 port;             /* 0x1134 */
} W60Http_02072980;

extern char data_0210c450[];
extern char data_0210c458[];
extern char data_0210c464[];
extern char data_0210c468[];
u32 strlen(const char *s);
char *strncpy(char *d, const char *s, u32 n);
char *strstr(const char *s, const char *k);
s32 atoi(const char *s);

BOOL DWCi_Http_ParseUrl(W60Http_02072980 *o, const char *url) {
    char *port = NULL;
    char *p;

    if (strlen(url) >= 0x100) {
        return port;
    }
    strncpy(o->url, url, 0x100);
    if (strlen(url) != strlen(o->url)) {
        return port;
    }
    if (strstr(o->url, data_0210c450)) {
        o->host = o->url + 7;
        o->ssl = (s32)port;
        o->port = 80;
    } else {
        p = strstr(o->url, data_0210c458);
        if (p == NULL) {
            return port;
        }
        o->host = p + 8;
        o->ssl = 1;
        o->port = 443;
    }
    p = strstr(o->host, data_0210c464);
    if (p != NULL) {
        port = p + 1;
        *p = 0;
    }
    p = strstr(o->host, data_0210c468);
    if (p == NULL) {
        o->path = NULL;
    } else {
        *p = 0;
        o->path = p + 1;
    }
    if (port != NULL) {
        o->port = atoi(port);
    }
    return TRUE;
}

#pragma thumb reset
