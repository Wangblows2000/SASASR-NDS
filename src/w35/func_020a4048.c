#include <nitro/types.h>

#pragma thumb on

extern char data_02110160[];
extern char data_0211016c[];
extern char data_02110178[];
extern char data_02110188[];
extern char data_02110190[];
void func_020a57e0(void *p, void *buf, const char *s);
void func_020a57fc(void *p, void *buf, u32 v);

typedef struct {
    u32 a;
    u8 pad[0x10];
    char *s;
} Info_020a4048;

int func_020a4048(u8 **p, Info_020a4048 *info) {
    u8 *o = *p;
    func_020a57e0(p, o + 0x210, data_02110160);
    func_020a57e0(p, o + 0x210, data_0211016c);
    func_020a57fc(p, o + 0x210, *(u32 *)(o + 0x198));
    func_020a57e0(p, o + 0x210, data_02110178);
    func_020a57fc(p, o + 0x210, info->a);
    func_020a57e0(p, o + 0x210, data_02110188);
    func_020a57e0(p, o + 0x210, info->s);
    func_020a57e0(p, o + 0x210, data_02110190);
    return 0;
}

#pragma thumb reset
