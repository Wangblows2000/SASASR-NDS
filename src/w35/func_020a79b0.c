#include <nitro/types.h>

#pragma thumb on

extern char data_02110a68[];
extern char data_02110a80[];
extern char data_02110a8c[];
extern char data_02110a94[];
void func_020a57e0(void *p, void *buf, const char *s);
void func_020a57fc(void *p, void *buf, u32 v);

int func_020a79b0(u8 **p, void *buf) {
    u8 *o = *p;
    if (*(s32 *)(o + 0x5e8) > 0) {
        func_020a57e0(p, buf, data_02110a68);
        func_020a57fc(p, buf, *(u32 *)(o + 0x198));
        func_020a57e0(p, buf, *(char **)(o + 0x5e0));
        func_020a57e0(p, buf, data_02110a80);
        func_020a57fc(p, buf, *(u32 *)(o + 0x1a4));
        func_020a57e0(p, buf, data_02110a8c);
        *(s32 *)(o + 0x5e8) = 0;
    }
    if (*(s32 *)(o + 0x5f8) > 0) {
        func_020a57e0(p, buf, data_02110a94);
        func_020a57fc(p, buf, *(u32 *)(o + 0x198));
        func_020a57e0(p, buf, *(char **)(o + 0x5f0));
        func_020a57e0(p, buf, data_02110a8c);
        *(s32 *)(o + 0x5f8) = 0;
    }
    return 0;
}

#pragma thumb reset
