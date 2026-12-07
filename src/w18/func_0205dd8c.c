#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    void *f4;
    void *f8;
    u32 fc;
    void *f10;
    u32 f14;
} UnkStruct_02118b74;

extern UnkStruct_02118b74 data_02118b74;
extern u16 data_0210a3b4;

void *func_02038338(u32 size);

s32 func_0205dd8c(u16 a, u32 size1, u32 size2, void *buf1, void *buf2, s8 f) {
    data_02118b74.f4 = NULL;
    data_02118b74.f2 = 0;
    data_02118b74.f0 = 0;
    data_0210a3b4 = a;
    data_02118b74.fc = size1;
    if (buf1 != NULL) {
        data_02118b74.f10 = buf1;
    } else {
        data_02118b74.f10 = func_02038338(size1);
        if (data_02118b74.f10 == NULL) {
            return 1;
        }
        data_02118b74.f2 = 1;
    }
    data_02118b74.f14 = size2;
    if (buf2 != NULL) {
        data_02118b74.f8 = buf2;
    } else {
        data_02118b74.f8 = func_02038338(size2);
        if (data_02118b74.f8 == NULL) {
            return 1;
        }
        data_02118b74.f0 = 1;
    }
    data_02118b74.f1 = f;
    return 0;
}

#pragma thumb reset
