#include <nitro/types.h>

#pragma thumb on

extern char data_02110bd4[];
extern char data_02110954[];
extern char data_02110bec[];
extern char data_02110a8c[];
void func_020a57e0(void *p, void *buf, const char *s);
void func_020a57fc(void *p, void *buf, u32 v);

int func_020a831c(u8 **p, u32 a1, u32 a2) {
    u8 *o = *p;
    func_020a57e0(p, o + 0x210, data_02110bd4);
    func_020a57fc(p, o + 0x210, *(u32 *)(o + 0x198));
    func_020a57e0(p, o + 0x210, data_02110954);
    func_020a57fc(p, o + 0x210, a1);
    func_020a57e0(p, o + 0x210, data_02110bec);
    func_020a57fc(p, o + 0x210, a2);
    func_020a57e0(p, o + 0x210, data_02110a8c);
    return 0;
}

#pragma thumb reset
