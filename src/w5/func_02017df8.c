#include <nitro/types.h>
typedef struct { u32 v; } UnkHash;
extern u32 data_021149e8;
extern UnkHash data_021149f4;
extern char data_0210449c[];
u32 func_0203b000(UnkHash *h, const char *s);

#pragma thumb on
void func_02017df8(UnkHash *out) {
    if (!(data_021149e8 & 1)) {
        data_021149f4.v = func_0203b000(&data_021149f4, data_0210449c);
        data_021149e8 |= 1;
    }
    *out = data_021149f4;
}
#pragma thumb reset
