// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    void (*free)(void *p);  /* 0x0c */
    s32 x10;                /* 0x10 */
    u8 pad14[0x30 - 0x14];
    void *x30;              /* 0x30 */
    u8 pad34[4];
    s32 x38;                /* 0x38 */
    u8 pad3c[0x64 - 0x3c];
    s32 x64;                /* 0x64 */
    u8 pad68[0x74 - 0x68];
    s32 x74;                /* 0x74 */
} UnkStruct_0211ecf0;

extern UnkStruct_0211ecf0 data_0211ecf0;
extern u8 data_0211ed9c[];
void func_020d6ec8(int ms);
BOOL func_020d6d1c(void *m);
void func_020d6da8(void *m);
void func_020d6cf4(void *m);
void func_0207c198(void);
s32 func_020791e0(void);

s32 func_0207c0b8(void) {
    if (data_0211ecf0.x64 != 0) {
        s32 old = data_0211ecf0.x38;
        data_0211ecf0.x10 = 1;
        while (data_0211ecf0.x38 >= 1 && data_0211ecf0.x38 <= 5) {
            func_020d6ec8(100);
        }
        func_020d6ec8(500);
        while (!func_020d6d1c(data_0211ed9c)) {
            func_020d6da8(data_0211ed9c);
            func_020d6cf4(data_0211ed9c);
        }
        if (data_0211ecf0.x30 != NULL) {
            data_0211ecf0.free(data_0211ecf0.x30);
            data_0211ecf0.x30 = NULL;
        }
        data_0211ecf0.x64 = 0;
        if (old != data_0211ecf0.x38) {
            func_0207c198();
        }
    }
    if (data_0211ecf0.x74 > 0) {
        s32 r = func_020791e0();
        data_0211ecf0.x74 = 0;
        return r;
    }
    return -10;
}

#pragma thumb reset
