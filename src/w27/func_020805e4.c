#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 v;
    u16 pad[3];
} UnkEntry_020fd93c;

typedef struct {
    u32 a;
    u32 b;
} UnkRect_020fd924;

typedef struct {
    u8 f0;
    u8 f1;
} UnkStruct_021202c8;

extern UnkStruct_021202c8 data_021202c8;
extern UnkRect_020fd924 data_020fd924[];
extern UnkEntry_020fd93c data_020fd93c[];
extern UnkEntry_020fd93c data_020fd93e[];
extern UnkEntry_020fd93c data_020fd940[];
extern UnkEntry_020fd93c data_020fd942[];
BOOL func_0208d9e8(UnkRect_020fd924 *r);
void func_0207c3bc(s32 a);
void func_0207c9d0(u16 a, u16 b, u16 c, u16 d);
BOOL func_0208d8f8(s32 a);
BOOL func_0208d928(s32 a);
void func_02080804(s32 a);

void func_020805e4(void) {
    u32 i;
    for (i = 0; i < 3; i++) {
        if (func_0208d9e8(&data_020fd924[i])) {
            func_0207c3bc(1);
            data_021202c8.f0 = i;
            func_0207c9d0(data_020fd93c[data_021202c8.f0].v, data_020fd940[data_021202c8.f0].v,
                          data_020fd93e[data_021202c8.f0].v, data_020fd942[data_021202c8.f0].v);
            return;
        }
    }
    if (func_0208d8f8(1)) {
        func_0207c3bc(1);
    } else if (func_0208d8f8(2)) {
        func_0207c3bc(0);
    } else if (func_0208d928(0x40)) {
        func_02080804(1);
    } else if (func_0208d928(0x80)) {
        func_02080804(3);
    }
}

#pragma thumb reset
