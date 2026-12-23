#include <nitro/types.h>

#pragma thumb on

extern char data_02110a68[];
extern char data_02110a80[];
extern char data_02110a8c[];
extern char data_02110a94[];
void gpiAppendStringToBuffer(void *p, void *buf, const char *s);
void gpiAppendIntToBuffer(void *p, void *buf, u32 v);

int gpiAddLocalInfo(u8 **p, void *buf) {
    u8 *o = *p;
    if (*(s32 *)(o + 0x5e8) > 0) {
        gpiAppendStringToBuffer(p, buf, data_02110a68);
        gpiAppendIntToBuffer(p, buf, *(u32 *)(o + 0x198));
        gpiAppendStringToBuffer(p, buf, *(char **)(o + 0x5e0));
        gpiAppendStringToBuffer(p, buf, data_02110a80);
        gpiAppendIntToBuffer(p, buf, *(u32 *)(o + 0x1a4));
        gpiAppendStringToBuffer(p, buf, data_02110a8c);
        *(s32 *)(o + 0x5e8) = 0;
    }
    if (*(s32 *)(o + 0x5f8) > 0) {
        gpiAppendStringToBuffer(p, buf, data_02110a94);
        gpiAppendIntToBuffer(p, buf, *(u32 *)(o + 0x198));
        gpiAppendStringToBuffer(p, buf, *(char **)(o + 0x5f0));
        gpiAppendStringToBuffer(p, buf, data_02110a8c);
        *(s32 *)(o + 0x5f8) = 0;
    }
    return 0;
}

#pragma thumb reset
