// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

typedef struct {
    void *vt;
    u8 pad4[0x2c - 4];
    void *objs[4];
} UnkStruct_0200a7e4;

extern u8 data_021036b4[];
void func_0203f118(void *p);
void func_02038344(void *p);

#define REG_BLDCNT (*(vu16 *)0x04000050)

#pragma thumb on
UnkStruct_0200a7e4 *func_0200a7e4(UnkStruct_0200a7e4 *s) {
    s32 i;
    s->vt = data_021036b4;
    for (i = 0; i < 4; i++) {
        if (s->objs[i] != NULL) {
            func_0203f118(s->objs[i]);
        }
    }
    REG_BLDCNT = 0;
    func_02038344(s);
    return s;
}
#pragma thumb reset
