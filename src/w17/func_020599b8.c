#include <nitro/types.h>

typedef struct {
    void **arr;
    s32 count;
    s32 cap;
    s32 cur;
} UnkSet_020599b8;

typedef struct {
    void *vt;
    u8 pad4[0x2c];
    UnkSet_020599b8 set[5];
    u8 pad80[0x81a0];
    u8 f8220;
} UnkStruct_020599b8;

extern u8 data_021099a8[];
extern char data_02118aec[];
UnkStruct_020599b8 *func_02057194(UnkStruct_020599b8 *o);
void func_0205708c(char *dst, const char *src, s32 n);
void *func_020567ac(s32 a, s32 size, s32 b);

#pragma thumb on
UnkStruct_020599b8 *func_020599b8(UnkStruct_020599b8 *o, s32 unused, const char *name) {
    void **p;
    s32 i;
    func_02057194(o);
    o->vt = data_021099a8;
    if (name != NULL) {
        func_0205708c(data_02118aec, name, 0x40);
    } else {
        data_02118aec[0] = 0;
    }
    p = func_020567ac(4, 8, 0);
    if (p != NULL) {
        *p = NULL;
    }
    o->set[0].arr = p;
    for (i = 0; i < 8; i++) {
        o->set[0].arr[i] = NULL;
    }
    o->set[0].cap = 8;
    p = func_020567ac(4, 200, 0);
    if (p != NULL) {
        *p = NULL;
    }
    o->set[3].arr = p;
    for (i = 0; i < 200; i++) {
        o->set[3].arr[i] = NULL;
    }
    o->set[3].cap = 200;
    o->f8220 = 0;
    return o;
}
#pragma thumb reset
