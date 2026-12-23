#include <nitro/types.h>

#pragma thumb on

extern char data_02110160[];
extern char data_0211016c[];
extern char data_02110178[];
extern char data_02110188[];
extern char data_02110190[];
void gpiAppendStringToBuffer(void *p, void *buf, const char *s);
void gpiAppendIntToBuffer(void *p, void *buf, u32 v);

typedef struct {
    u32 a;
    u8 pad[0x10];
    char *s;
} Info_020a4048;

int gpiSendAuthBuddyRequest(u8 **p, Info_020a4048 *info) {
    u8 *o = *p;
    gpiAppendStringToBuffer(p, o + 0x210, data_02110160);
    gpiAppendStringToBuffer(p, o + 0x210, data_0211016c);
    gpiAppendIntToBuffer(p, o + 0x210, *(u32 *)(o + 0x198));
    gpiAppendStringToBuffer(p, o + 0x210, data_02110178);
    gpiAppendIntToBuffer(p, o + 0x210, info->a);
    gpiAppendStringToBuffer(p, o + 0x210, data_02110188);
    gpiAppendStringToBuffer(p, o + 0x210, info->s);
    gpiAppendStringToBuffer(p, o + 0x210, data_02110190);
    return 0;
}

#pragma thumb reset
