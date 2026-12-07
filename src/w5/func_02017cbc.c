#include <w5/param.h>
extern u32 data_021149cc;
extern UnkHash data_021149e4;
extern char data_021043e8[];
u32 func_0203b000(UnkHash *h, const char *s);

#pragma thumb on
void func_02017cbc(UnkHash *out) {
    if (!(data_021149cc & 1)) {
        data_021149e4.v = func_0203b000(&data_021149e4, data_021043e8);
        data_021149cc |= 1;
    }
    *out = data_021149e4;
}
#pragma thumb reset
