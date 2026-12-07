// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

typedef struct {
    void *vt;
    u8 pad4[0x24 - 4];
    void *f24;
    void *objs[3];
} UnkStruct_0200ac64;

extern u8 data_021036f4[];
void func_0203f118(void *p);
void func_02038344(void *p);

#pragma thumb on
UnkStruct_0200ac64 *func_0200ac64(UnkStruct_0200ac64 *s) {
    s32 i;
    s->vt = data_021036f4;
    if (s->f24 != NULL) {
        func_0203f118(s->f24);
    }
    for (i = 0; i < 3; i++) {
        if (s->objs[i] != NULL) {
            func_0203f118(s->objs[i]);
        }
    }
    func_02038344(s);
    return s;
}
#pragma thumb reset
