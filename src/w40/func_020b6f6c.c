#include <nitro/types.h>
#include <w40/soc.h>

typedef struct {
    void *buf;
    u8 pad[0x14];
    s32 total;
    u8 pad2[4];
    s32 freeCount;
} UnkStruct_02121c10;

extern UnkStruct_02121c10 data_02121c10;

#pragma thumb on

s32 func_020b6f6c(void) {
    if (data_02121c10.freeCount < data_02121c10.total) {
        return -1;
    }
    data_021136cc->free(data_02121c10.buf);
    data_02121c10.buf = NULL;
    return 0;
}

#pragma thumb reset
