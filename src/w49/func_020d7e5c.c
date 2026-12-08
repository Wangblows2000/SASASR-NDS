#include <nitro/types.h>

typedef struct { u8 pad[0xc]; u64 fire; } UnkStruct_020d7e5c;

u64 func_020d7dd8(void);
void func_020d644c(u32 idx, void (*func)(void), u32 arg);
void func_020d80a8(void);
u32 func_020d649c(u32 mask);

#pragma thumb on

void func_020d7e5c(UnkStruct_020d7e5c *alarm) {
    u64 now = func_020d7dd8();
    s64 delta;
    u16 count = 0;
    *(volatile u16 *)0x04000106 = 0;
    delta = alarm->fire - now;
    func_020d644c(1, func_020d80a8, 0);
    if (delta < 0) {
        count = 0xfffe;
    } else if (delta < 0x10000) {
        count = (u16)~delta;
    }
    *(volatile u16 *)0x04000104 = count;
    *(volatile u16 *)0x04000106 = 0xc1;
    func_020d649c(0x10);
}

#pragma thumb reset
