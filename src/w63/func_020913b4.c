#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x24];
    s32 f24;
    u8 pad28[0x80 - 0x28];
    u32 f80;
    u32 f84;
} UnkWork_020913b4;

typedef struct {
    u32 f0;
    UnkWork_020913b4 *w;
} UnkStruct_02120454;

extern UnkStruct_02120454 data_02120454;

BOOL func_02075744(void);
void func_02091a70(void);
void func_02091b08(u32 v);
void func_020922a0(u32 v);
s32 func_0208fcfc(void);
u32 func_0208f65c(u32 max);
void func_02092a0c(u32 a0, u8 *list, s32 n, u8 c, void *fn, u32 z, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11, u32 a12);
void func_02091d10(void);

BOOL func_020913b4(u32 a0, u8 *list, s32 n, u8 b, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11, u32 a12) {
    u8 out[0x40];
    u8 order[0x40];
    s32 i;
    s32 k;

    if (func_02075744() || data_02120454.w->f24 != 3) {
        return FALSE;
    }
    func_02091a70();
    data_02120454.w->f80 = a4;
    data_02120454.w->f84 = a5;
    func_02091b08(4);
    func_020922a0(1);
    if (list) {
        func_02092a0c(a0, list, n, (u8)(b - 1), func_02091d10, 0, a6, a7, a8, a9, a10, a11, a12);
    } else {
        n = 0;
        for (i = 0; i < func_0208fcfc(); i++) {
            order[i] = i;
        }
        for (i = 0; i < func_0208fcfc(); i++) {
            k = func_0208f65c(func_0208fcfc() - i);
            out[i] = order[k];
            n++;
            for (; k < func_0208fcfc() - i - 1; k++) {
                order[k] = order[k + 1];
            }
        }
        func_02092a0c(a0, out, n, (u8)(b - 1), func_02091d10, 0, a6, a7, a8, a9, a10, a11, a12);
    }
    return TRUE;
}

#pragma thumb reset
