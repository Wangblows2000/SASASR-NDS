#include <nitro/types.h>

typedef struct { u32 v; } Hash_0202be68;

typedef struct {
    u8 pad0[0x900];
    fx32 f900;
} UnkStruct_0202be68;

extern u32 data_02114da8;
extern Hash_0202be68 data_02105f84;
extern char data_0210678c[];
u32 func_0203b000(Hash_0202be68 *h, const char *s);

#pragma thumb on

void func_0202be68(UnkStruct_0202be68 *p, Hash_0202be68 h, s32 a2, s32 a3, u16 *out)
{
    if (!(data_02114da8 & 1)) {
        data_02105f84.v = func_0203b000(&data_02105f84, data_0210678c);
        data_02114da8 |= 1;
    }
    if (h.v == data_02105f84.v)
        *out += (u16)(((s64)p->f900 * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
}

#pragma thumb reset
