#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 v[8];
} UnkRect_020fdbb0;

typedef struct {
    u8 f0;
} UnkStruct_0212032c;

extern UnkStruct_0212032c data_0212032c;
extern UnkRect_020fdbb0 data_020fdbb0[];
BOOL func_0208d9e8(UnkRect_020fdbb0 *r);
void func_0207c3bc(s32 a);
void func_02086a08(void);
BOOL func_0208d8f8(s32 a);
BOOL func_0208d928(s32 a);
void func_02086a54(s32 a);

void func_02086708(void) {
    u32 i;
    for (i = 0; i < 7; i++) {
        if (func_0208d9e8(&data_020fdbb0[i])) {
            func_0207c3bc(1);
            data_0212032c.f0 = i;
            func_02086a08();
            return;
        }
    }
    if (func_0208d8f8(1)) {
        func_0207c3bc(1);
        return;
    }
    if (func_0208d8f8(2)) {
        func_0207c3bc(0);
        return;
    }
    if (func_0208d928(0x40)) {
        func_02086a54(1);
        return;
    }
    if (func_0208d928(0x80)) {
        func_02086a54(3);
        return;
    }
    if (func_0208d928(0x20)) {
        func_02086a54(0);
        return;
    }
    if (func_0208d928(0x10)) {
        func_02086a54(2);
    }
}

#pragma thumb reset
