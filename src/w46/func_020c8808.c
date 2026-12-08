#include <nitro/types.h>
#include <w46/strm.h>

#pragma thumb on

extern u8 data_021288b8[];
extern u8 *data_02126e34[];
void func_020d72bc(void *m);
void func_020d72f8(void *m);
void func_020c6ea4(UnkStrm_02127200 *e);
void func_020c8874(UnkStrm_02127200 *e);

void func_020c8808(UnkStrm_02127200 *e) {
    func_020d72bc(data_021288b8);
    if (data_02126e34[1] != 0) {
        func_020d72bc(data_02126e34[1] + 0x10c8);
    }
    if (e->b1) {
        func_020c6ea4(e);
    }
    if (e->b0) {
        e->cb(e);
    }
    func_020c8874(e);
    func_020d72f8(data_021288b8);
    if (data_02126e34[1] != 0) {
        func_020d72f8(data_02126e34[1] + 0x10c8);
    }
}

#pragma thumb reset
