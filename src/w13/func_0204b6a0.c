#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u8 f8[0x40]; } UnkEnt_0204b6a0;
typedef struct { u8 pad[0x14]; s32 f14; } UnkStruct_0204b6a0;
extern UnkStruct_0204b6a0 data_02118480;
extern u8 data_02118498[];
extern UnkEnt_0204b6a0 *volatile data_021184d8[];
void *func_02054010(void *, u32);
void func_020544d8(void *, void *, s32);
BOOL func_020544ec(void *, void *);
void func_02054568(void *, s32);
void *func_0204b6a0(u32 key, u32 x) {
    void *r;
    s32 i;
    r = func_02054010(data_02118498, key);
    for (i = 0; i < 6; i++) {
        UnkEnt_0204b6a0 *e = data_021184d8[i];
        if (e->f0 == 0) {
            e->f0 = key;
            data_021184d8[i]->f4 = x;
            func_020544d8(data_021184d8[i]->f8, r, 1);
            e = data_021184d8[i];
            if (func_020544ec(e->f8, e)) {
                func_02054568(data_021184d8[i]->f8, 0);
                data_021184d8[i]->f0 = 0;
            } else {
                data_02118480.f14 = i;
            }
            return data_021184d8[i]->f8;
        }
    }
    return NULL;
}
#pragma thumb reset
