#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u8 pad4[4];
    u32 ip;
    u16 port;
    u8 padE[2];
    s32 f10;
    u8 pad14[0x1c - 0x14];
    char *f1c;
    u8 pad20[4];
    s32 f24;
    u8 pad28[4];
    u8 buf[1];
} Conn_020a8f2c;

extern char data_02110d28[];
extern char data_02110d08[];
extern char data_02110d10[];
extern char data_02110d18[];
extern char data_02110d20[];
extern char data_02110d84[];
extern char data_02110d30[];
extern char data_02110d5c[];

void gsUdpEngineGetPeerState(u32 ip, u16 port, s32 *st);
char *strstr(const char *s, const char *sub);
int strncmp(const char *a, const char *b, u32 n);
BOOL gpiValueForKey(const char *src, const char *key, char *dst, int n);
int atoi(const char *s);
int OS_SPrintf(char *buf, const char *fmt, ...);
u32 strlen(const char *s);
void MD5Digest(const char *s, u32 len, char *out);
int strcmp(const char *a, const char *b);
void gpiAppendStringToBuffer(void *p, void *buf, const char *s);
int gpiSendBufferToPeer(u8 **p, u32 a1, u16 a2, void *b, s32 *out, BOOL compact);

int gpiProcessPeerAcceptingConnection(u8 **p, Conn_020a8f2c *c) {
    char str[0x103];
    char pid[0x10];
    char nick[0x1f];
    char sig[0x21];
    char hash[0x21];
    s32 st;
    s32 tmp;
    u8 *o;
    char *q;
    char *s;
    s32 num;
    o = *p;
    if (c->state != 0x68)
        return 3;
    gsUdpEngineGetPeerState(c->ip, c->port, &st);
    if (st == 3) {
        c->state = 0x6a;
        return 0;
    }
    q = strstr(c->f1c, data_02110d28);
    if (q != 0) {
        *q = 0;
        s = c->f1c;
        if (strncmp(s, data_02110d08, 6) == 0) {
            if (!gpiValueForKey(s, data_02110d10, pid, 0x10)) {
                c->state = 0x6a;
                return 0;
            }
            num = atoi(pid);
            if (!gpiValueForKey(c->f1c, data_02110d18, nick, 0x1f)) {
                c->state = 0x6a;
                return 0;
            }
            if (!gpiValueForKey(c->f1c, data_02110d20, sig, 0x21)) {
                c->state = 0x6a;
                return 0;
            }
            OS_SPrintf(str, data_02110d84, o + 0x177, *(s32 *)(o + 0x1a0), num);
            MD5Digest(str, strlen(str), hash);
            if (strcmp(sig, hash) != 0) {
                gpiAppendStringToBuffer(p, c->buf, data_02110d30);
                gpiAppendStringToBuffer(p, c->buf, data_02110d28);
                gpiSendBufferToPeer(p, c->ip, c->port, c->buf, &tmp, 1);
                c->state = 0x6a;
                return 0;
            }
            gpiAppendStringToBuffer(p, c->buf, data_02110d5c);
            gpiAppendStringToBuffer(p, c->buf, data_02110d28);
            c->state = 0x69;
            c->f10 = num;
        } else {
            c->state = 0x6a;
            return 0;
        }
        c->f24 = 0;
    }
    return 0;
}

#pragma thumb reset
