#include <nitro/types.h>
typedef struct { u32 v; } UnkHash;
extern u32 data_021149bc;
extern UnkHash data_021149c0;
extern char data_02104344[];
u32 func_0203b000(UnkHash *h, const char *s);

#pragma thumb on
void func_02017b28(UnkHash *out) {
    if (!(data_021149bc & 1)) {
        data_021149c0.v = func_0203b000(&data_021149c0, data_02104344);
        data_021149bc |= 1;
    }
    *out = data_021149c0;
}
#pragma thumb reset
