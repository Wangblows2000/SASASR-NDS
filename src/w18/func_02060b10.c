// cc: 2.0/sp2p3
#include <nitro/types.h>

typedef struct {
    u8 pad0[4];
    void *f4;
    void *f8;
    u32 fc;
    u8 *f10;
    u32 f14;
    u8 *f18;
} UnkStruct_02118bac;

extern UnkStruct_02118bac data_02118bac;
extern u8 data_020f39f8[];

void func_020d5104(void *dst, const void *src, u32 size);

void *func_02060b10(void) {
    if (data_02118bac.f8 == NULL) {
        if (data_02118bac.f14 >= 0x659c) {
            data_02118bac.f8 = data_02118bac.f18;
            func_020d5104(data_020f39f8, data_02118bac.f18, 0x659c);
            data_02118bac.f18 += 0x659c;
            data_02118bac.f14 -= 0x659c;
        } else {
            return data_020f39f8;
        }
    }
    return data_02118bac.f8;
}
