#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
} Buf_020a96d4;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[0x3c - 0x18];
    void *f3c;
} Conn_020a96d4;

extern char data_02110e34[];
extern char data_02110e38[];
extern char data_02110e40[];

u32 func_020e378c(const char *s);
int func_020a57e0(u8 **p, Buf_020a96d4 *b, const char *s);
int func_020a57fc(u8 **p, Buf_020a96d4 *b, u32 v);
int func_020a5770(u8 **p, Buf_020a96d4 *b, const char *s, u32 len);
int func_020a5728(u8 **p, Buf_020a96d4 *b, s32 a);
void func_0209ae78(void *q, Buf_020a96d4 *b);
s32 func_0209c0c0(s32 a);

int func_020a96d4(u8 **p, Conn_020a96d4 *c, u32 type, const char *s) {
    u32 len;
    int r;
    if (c == 0)
        return 3;
    if (s == 0)
        return 3;
    len = func_020e378c(s);
    {
    Buf_020a96d4 b = {0};
    b.f10 = type;
    if ((r = func_020a57e0(p, &b, data_02110e34)) != 0)
        return r;
    if ((r = func_020a57fc(p, &b, type)) != 0)
        return r;
    if ((r = func_020a57e0(p, &b, data_02110e38)) != 0)
        return r;
    if ((r = func_020a57fc(p, &b, len)) != 0)
        return r;
    if ((r = func_020a57e0(p, &b, data_02110e40)) != 0)
        return r;
    b.f14 = b.f8;
    if ((r = func_020a5770(p, &b, s, len)) != 0)
        return r;
    if ((r = func_020a5728(p, &b, 0)) != 0)
        return r;
    func_0209ae78(c->f3c, &b);
    c->f14 = func_0209c0c0(0) + 10000;
    return 0;
    }
}

#pragma thumb reset
