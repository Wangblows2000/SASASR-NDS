#include <nitro/types.h>

#pragma thumb on

extern char data_02110198[];
extern char data_0211016c[];
extern char data_021102d4[];
extern char data_021101ec[];
extern char data_02110190[];
void strzcpy(char *dst, const char *src, u32 n);
void gpiAppendStringToBuffer(void *p, void *buf, const char *s);
void gpiAppendIntToBuffer(void *p, void *buf, u32 v);

int gpiSendServerBuddyMessage(u8 **p, u32 a1, u32 a2, const char *a3) {
    u8 *o = *p;
    char buf[0xdad];
    strzcpy(buf, a3, 0xdad);
    gpiAppendStringToBuffer(p, o + 0x210, data_02110198);
    gpiAppendIntToBuffer(p, o + 0x210, a2);
    gpiAppendStringToBuffer(p, o + 0x210, data_0211016c);
    gpiAppendIntToBuffer(p, o + 0x210, *(u32 *)(o + 0x198));
    gpiAppendStringToBuffer(p, o + 0x210, data_021102d4);
    gpiAppendIntToBuffer(p, o + 0x210, a1);
    gpiAppendStringToBuffer(p, o + 0x210, data_021101ec);
    gpiAppendStringToBuffer(p, o + 0x210, buf);
    gpiAppendStringToBuffer(p, o + 0x210, data_02110190);
    return 0;
}

#pragma thumb reset
