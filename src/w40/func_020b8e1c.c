#include <nitro/types.h>

typedef struct {
    u32 addr;
} UnkStruct_InAddr;

extern char data_02121c7c[16];
char *func_020b8e78(s32 af, const void *src, char *dst, u32 size);

#pragma thumb on

char *func_020b8e1c(UnkStruct_InAddr in) {
    func_020b8e78(2, &in, data_02121c7c, 16);
    return data_02121c7c;
}

#pragma thumb reset
