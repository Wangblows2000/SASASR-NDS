#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; } UnkEnt_0204b9c8;
extern UnkEnt_0204b9c8 data_021184c8[];
extern u8 data_02118c80[];
u32 func_020e378c(const char *);
u32 func_02060de8(const char *, u32, u32);
BOOL func_020655c8(void *, u32);
void func_02065740(void *, u32 *);
static inline void Release_0204b9c8(UnkEnt_0204b9c8 *e) {
    func_02065740(data_02118c80, &e->fc);
    e->fc = 0;
    e->f0 = 0;
    e->f4 = 0;
    e->f8 = 0;
}
BOOL func_0204b9c8(const char *s) {
    u32 crc;
    s32 i;
    crc = func_02060de8(s, func_020e378c(s), 0x04c11db7);
    for (i = 0; i < 1; i++) {
        if (crc == data_021184c8[i].f0 && data_021184c8[i].fc != 0 && func_020655c8(data_02118c80, data_021184c8[i].fc)) {
            Release_0204b9c8(&data_021184c8[i]);
            return TRUE;
        }
    }
    return FALSE;
}
#pragma thumb reset
