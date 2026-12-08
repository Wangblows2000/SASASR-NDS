#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 v[2];
} UnkTab_020fda30;

typedef struct {
    u8 pad0[0x2a];
    u8 f2a;
} UnkObj_02120300;

extern UnkTab_020fda30 data_020fda30;
extern UnkObj_02120300 *data_02120300;
BOOL func_0207cf3c(void);
void func_02089e50(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_0207f15c(s32 *out, s32 *out2);
void func_0207f11c(void (*cb)(void));
void func_02082f24(void);
void func_02083234(void);
void func_020830b0(void);

void func_02082e9c(void) {
    UnkTab_020fda30 tab = data_020fda30;
    s32 mode;
    if (func_0207cf3c()) {
        return;
    }
    if (data_02120300->f2a == 0) {
        func_0207f11c(func_02082f24);
    } else if (data_02120300->f2a == 2) {
        func_02089e50(6, 3, 1, -1, 0);
        func_0207f11c(func_02083234);
    } else {
        func_0207f15c(NULL, &mode);
        func_02089e50(tab.v[mode], 2, 1, -1, 0);
        func_0207f11c(func_020830b0);
    }
}

#pragma thumb reset
