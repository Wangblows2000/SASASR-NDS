#include <nitro/types.h>

#pragma thumb on

extern char data_0210ff5c[];
extern char data_02110050[];
void gpiSetErrorString(void *p, const char *msg);
int gpiSendBuddyMessage(void *p, int a1, int a2, int a3, int a4, int a5);

int gpSendBuddyMessageA(u8 **p, int a1, int a2) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0)
        return 0;
    if (*(u32 *)(o + 0x1f4) == 4) {
        gpiSetErrorString(p, data_0210ff5c);
        return 2;
    }
    if (a2 == 0) {
        gpiSetErrorString(p, data_02110050);
        return 2;
    }
    return gpiSendBuddyMessage(p, a1, 1, a2, 0, 0);
}

#pragma thumb reset
