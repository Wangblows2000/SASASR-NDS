// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021039a4[];
void func_0203f118(void *);
void func_02038344(void *);

typedef struct {
    u8 pad0[0x20];
    void *obj;
} UnkEntry_0200bdf8;

typedef struct {
    void *vt;
    u8 pad4[4];
    UnkEntry_0200bdf8 entries[16];
} UnkStruct_0200bdf8;

UnkStruct_0200bdf8 *func_0200bdf8(UnkStruct_0200bdf8 *p) {
    s32 i;
    p->vt = data_021039a4;
    for (i = 0; i < 16; i++) {
        if (p->entries[i].obj != NULL) {
            func_0203f118(p->entries[i].obj);
        }
    }
    func_02038344(p);
    return p;
}

#pragma thumb reset
