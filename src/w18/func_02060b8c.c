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
extern u8 data_020f18f8[];

void func_020d5104(void *dst, const void *src, u32 size);

void *func_02060b8c(void) {
    if (data_02118bac.f4 == NULL) {
        if (data_02118bac.fc >= 0x2100) {
            data_02118bac.f4 = data_02118bac.f10;
            func_020d5104(data_020f18f8, data_02118bac.f10, 0x2100);
            data_02118bac.f10 += 0x2100;
            data_02118bac.fc -= 0x2100;
        } else {
            return data_020f18f8;
        }
    }
    return data_02118bac.f4;
}
