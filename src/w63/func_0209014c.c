#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[12];
} UnkEnt_0209014c;

typedef struct {
    u8 pad[0x18];
    UnkEnt_0209014c *f18;
    u8 pad1c;
    u8 f1d;
} UnkSub_0209014c;

typedef struct {
    u8 pad[0xc];
    UnkSub_0209014c *fc;
} UnkStruct_0212043c;

extern UnkStruct_0212043c data_0212043c;

s32 func_0208fd10(s32 i);
s32 func_02074e40(UnkEnt_0209014c *e);
void func_02075400(UnkEnt_0209014c *e, s32 k);
BOOL func_02074dc8(UnkEnt_0209014c *e);
void func_02074e74(UnkEnt_0209014c *e);
BOOL func_02074da8(UnkEnt_0209014c *e);
void func_02074ed0(UnkEnt_0209014c *e, u32 v);
void func_020900a4(UnkEnt_0209014c *tab, s32 j, s32 i);

s32 func_0209014c(UnkEnt_0209014c *tab, s32 n, s32 key) {
    s32 found = -1;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < n; i++) {
        k = func_0208fd10(i);
        if (k == 0) {
            continue;
        }
        if (k == key) {
            found = i;
        }
        for (j = i + 1; j < n; j++) {
            if (k != func_0208fd10(j)) {
                continue;
            }
            if (func_02074e40(&tab[i]) == 2 && func_02074e40(&tab[j]) == 3) {
                func_02075400(&tab[i], k);
            }
            if (func_02074dc8(&tab[j])) {
                func_02074e74(&tab[i]);
                if (func_02074da8(&data_0212043c.fc->f18[i])) {
                    func_02074ed0(&data_0212043c.fc->f18[i], 1);
                }
            }
            func_020900a4(tab, j, i);
            data_0212043c.fc->f1d = 1;
        }
    }
    return found;
}

#pragma thumb reset
