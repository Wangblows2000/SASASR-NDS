#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad[2];
    s32 f4;
} UnkStruct_02091a04;

typedef struct {
    u32 f0;
    u32 f4;
} UnkStruct_02120454;

extern UnkStruct_02120454 data_02120454;
extern void *data_0212047c[0x20];

UnkStruct_02091a04 *func_020ad778(void *p);

void *func_02091a04(u32 id) {
    s32 i;
    if (data_02120454.f4 == 0) {
        return NULL;
    }
    for (i = 0; i < 0x20; i++) {
        if (data_0212047c[i] != NULL && id == func_020ad778(data_0212047c[i])->f1) {
            return data_0212047c[i];
        }
    }
    return NULL;
}

#pragma thumb reset
