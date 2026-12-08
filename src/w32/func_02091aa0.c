#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad[2];
    s32 f4;
} UnkStruct_02091a04;

extern void *data_0212047c[0x20];

UnkStruct_02091a04 *func_020ad778(void *p);
void *func_02091a94(s32 i);

void *func_02091aa0(s32 v) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if (data_0212047c[i] != NULL && v == func_020ad778(data_0212047c[i])->f4) {
            return func_02091a94(i);
        }
    }
    return NULL;
}

#pragma thumb reset
