#include <nitro/types.h>
typedef struct { u32 v; } UnkHash;
typedef struct {
    u8 pad0[0x50];
    u16 h50;
    u16 h52;
} UnkStruct_02017da0;
extern UnkHash data_02104480[];

#pragma thumb on
void func_02017da0(UnkStruct_02017da0 *p, UnkHash h, u16 v) {
    if (h.v == data_02104480[1].v) {
        p->h50 = v;
    } else if (h.v == data_02104480[0].v) {
        p->h52 = v;
    }
}
#pragma thumb reset
