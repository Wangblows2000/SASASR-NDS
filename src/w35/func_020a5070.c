#include <nitro/types.h>

#pragma thumb on

extern char data_02110198[];
extern char data_0211016c[];
extern char data_021102d4[];
extern char data_021101ec[];
extern char data_02110190[];
void func_020abc04(char *dst, const char *src, u32 n);
void func_020a57e0(void *p, void *buf, const char *s);
void func_020a57fc(void *p, void *buf, u32 v);

int func_020a5070(u8 **p, u32 a1, u32 a2, const char *a3) {
    u8 *o = *p;
    char buf[0xdad];
    func_020abc04(buf, a3, 0xdad);
    func_020a57e0(p, o + 0x210, data_02110198);
    func_020a57fc(p, o + 0x210, a2);
    func_020a57e0(p, o + 0x210, data_0211016c);
    func_020a57fc(p, o + 0x210, *(u32 *)(o + 0x198));
    func_020a57e0(p, o + 0x210, data_021102d4);
    func_020a57fc(p, o + 0x210, a1);
    func_020a57e0(p, o + 0x210, data_021101ec);
    func_020a57e0(p, o + 0x210, buf);
    func_020a57e0(p, o + 0x210, data_02110190);
    return 0;
}

#pragma thumb reset
