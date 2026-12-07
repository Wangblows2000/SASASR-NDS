#include <nitro/types.h>
typedef struct { u32 v; } UnkHash;
extern u32 data_021149c4;
extern UnkHash data_021149c8;
extern char data_02104398[];
u32 func_0203b000(UnkHash *h, const char *s);

#pragma thumb on
void func_02017b98(UnkHash *out) {
    if (!(data_021149c4 & 1)) {
        data_021149c8.v = func_0203b000(&data_021149c8, data_02104398);
        data_021149c4 |= 1;
    }
    *out = data_021149c8;
}
#pragma thumb reset
