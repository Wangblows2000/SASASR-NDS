#include <nitro/types.h>
#include <w46/strm.h>

#pragma thumb on

extern u8 data_021288b8[];
extern u8 *data_02126e34[];
void func_020d72bc(void *m);
void func_020d72f8(void *m);
void func_020c8808(UnkStrm_02127200 *e);
void func_020c6d40(UnkStrm_02127200 *e);

void func_020c8a10(void *buf, u32 a, UnkStrm_02127200 *e) {
    if (buf == e->buf) {
        func_020d72bc(data_021288b8);
        if (data_02126e34[1] != 0) {
            func_020d72bc(data_02126e34[1] + 0x10c8);
        }
        func_020c8808(e);
        e->buf = 0;
        e->size = 0;
        e->len = 0;
        if (e->n128 > 0) {
            func_020c6d40(e);
            e->n128 = 0;
        }
        func_020d72f8(data_021288b8);
        if (data_02126e34[1] != 0) {
            func_020d72f8(data_02126e34[1] + 0x10c8);
        }
    }
}

#pragma thumb reset
