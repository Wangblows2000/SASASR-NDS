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
u32 func_020e378c(const char *s);
char *func_020e3818(char *d, const char *s, u32 n);
char *func_020e3a28(const char *s, const char *k);
s32 func_020e49ac(const char *s);

BOOL func_02072980(W60Http_02072980 *o, const char *url) {
    char *port = NULL;
    char *p;

    if (func_020e378c(url) >= 0x100) {
        return port;
    }
    func_020e3818(o->url, url, 0x100);
    if (func_020e378c(url) != func_020e378c(o->url)) {
        return port;
    }
    if (func_020e3a28(o->url, data_0210c450)) {
        o->host = o->url + 7;
        o->ssl = (s32)port;
        o->port = 80;
    } else {
        p = func_020e3a28(o->url, data_0210c458);
        if (p == NULL) {
            return port;
        }
        o->host = p + 8;
        o->ssl = 1;
        o->port = 443;
    }
    p = func_020e3a28(o->host, data_0210c464);
    if (p != NULL) {
        port = p + 1;
        *p = 0;
    }
    p = func_020e3a28(o->host, data_0210c468);
    if (p == NULL) {
        o->path = NULL;
    } else {
        *p = 0;
        o->path = p + 1;
    }
    if (port != NULL) {
        o->port = func_020e49ac(port);
    }
    return TRUE;
}

#pragma thumb reset
