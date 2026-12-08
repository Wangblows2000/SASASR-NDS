// cc: 2.0/sp2p3
#include <nitro/types.h>

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    u32 fc;
    u8 *f10;
    u32 f14;
    u8 *f18;
    u32 f1c;
    void *f20;
} UnkStruct_02118bac;

extern UnkStruct_02118bac data_02118bac;
extern u8 data_020fa660[];

void func_020d5104(void *dst, const void *src, u32 size);

void *func_02060bfc(void) {
    if (data_02118bac.f0 == NULL) {
        if (data_02118bac.fc >= 0x300) {
            data_02118bac.f0 = data_02118bac.f10;
            func_020d5104(data_020fa660, data_02118bac.f10, 0x300);
            data_02118bac.f10 += 0x300;
            data_02118bac.fc -= 0x300;
        } else {
            return data_020fa660;
        }
    }
    return data_02118bac.f0;
}
