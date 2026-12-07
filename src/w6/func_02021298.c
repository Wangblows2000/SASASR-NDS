#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
} UnkHash_02021298;

extern u32 data_02114ce4;
extern UnkHash_02021298 data_02114ce8;
extern char data_021046f8[];
extern void *data_027e0060;
extern u8 *data_027e0064;
u32 func_0203b000(UnkHash_02021298 *, const char *);
u8 *func_0200f718(void *, u32);

static inline UnkHash_02021298 GetHash_02021298(void) {
    if (!(data_02114ce4 & 1)) {
        data_02114ce8.v = func_0203b000(&data_02114ce8, data_021046f8);
        data_02114ce4 |= 1;
    }
    return data_02114ce8;
}

void func_02021298(void) {
    u8 *r;
    UnkHash_02021298 h = GetHash_02021298();
    r = func_0200f718(data_027e0060, h.v);
    if (r != NULL) {
        *(u32 *)(data_027e0064 + 0xbe4) = *(u32 *)(r + 0x68);
    }
}

#pragma thumb reset
