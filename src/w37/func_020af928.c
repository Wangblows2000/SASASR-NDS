#include <nitro/types.h>

#pragma thumb on

typedef struct { s32 w[0x15]; } UnkStruct_020af928;
typedef struct { s32 list; } UnkStruct_020af928_g;

extern UnkStruct_020af928_g data_0212170c;
s32 func_0209adf8(s32, s32, s32);
void func_0209ae78(s32, void *);
s32 func_0209ae5c(s32);
UnkStruct_020af928 *func_0209ae60(s32, s32);

UnkStruct_020af928 *func_020af928(void) {
    UnkStruct_020af928 e = {0};
    if (data_0212170c.list == 0) {
        data_0212170c.list = func_0209adf8(0x54, 4, 0);
    }
    func_0209ae78(data_0212170c.list, &e);
    return func_0209ae60(data_0212170c.list, func_0209ae5c(data_0212170c.list) - 1);
}

#pragma thumb reset
