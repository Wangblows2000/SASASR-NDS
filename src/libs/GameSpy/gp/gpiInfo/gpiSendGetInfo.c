#include <nitro/types.h>

#pragma thumb on

extern char data_02110bd4[];
extern char data_02110954[];
extern char data_02110bec[];
extern char data_02110a8c[];
void gpiAppendStringToBuffer(void *p, void *buf, const char *s);
void gpiAppendIntToBuffer(void *p, void *buf, u32 v);

int gpiSendGetInfo(u8 **p, u32 a1, u32 a2) {
    u8 *o = *p;
    gpiAppendStringToBuffer(p, o + 0x210, data_02110bd4);
    gpiAppendIntToBuffer(p, o + 0x210, *(u32 *)(o + 0x198));
    gpiAppendStringToBuffer(p, o + 0x210, data_02110954);
    gpiAppendIntToBuffer(p, o + 0x210, a1);
    gpiAppendStringToBuffer(p, o + 0x210, data_02110bec);
    gpiAppendIntToBuffer(p, o + 0x210, a2);
    gpiAppendStringToBuffer(p, o + 0x210, data_02110a8c);
    return 0;
}

#pragma thumb reset
