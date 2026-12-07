#include <nitro/types.h>
typedef struct { u8 id; u8 pad; u16 val; } UnkStruct_020ec314;
extern UnkStruct_020ec314 data_020ec314[];

static inline u16 lookup(u32 id) {
    u8 i;
    for (i = 0; i < 0x18; i++) {
        if (id == data_020ec314[i].id) {
            return data_020ec314[id].val;
        }
    }
    return 0;
}

#pragma thumb on
int func_020152bc(int unused, u32 id) {
    if (id < 0x18) {
        return (lookup(id) * 300) / 100;
    }
    return 0;
}
#pragma thumb reset
