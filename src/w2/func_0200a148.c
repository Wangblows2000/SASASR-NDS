// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

typedef struct {
    void *vt;
    u8 pad4[0x14 - 4];
    void *f14;
    void *arr[10];
} UnkStruct_0200a148;

extern u8 data_021035d8[];
void func_0203f118(void *p);


#pragma thumb on
UnkStruct_0200a148 *func_0200a148(UnkStruct_0200a148 *s) {
    s32 i;
    s->vt = data_021035d8;
    if (s->f14 != NULL) {
        func_0203f118(s->f14);
    }
    for (i = 0; i < 10; i++) {
        if (s->arr[i] != NULL) {
            func_0203f118(s->arr[i]);
        }
    }

    return s;
}
#pragma thumb reset
