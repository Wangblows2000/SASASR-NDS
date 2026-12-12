#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 id;
    u8 flag;
    u16 unk2;
    char *name;
    u32 unk8;
} Slot;
extern Slot data_0212061c[];

s32 func_020e3870(const char *, const char *);
u32 func_02097ba8(void);
void func_020758ec(s32, void *, s32);
void *func_020758c0(s32, u32);
u32 func_020e378c(const char *);
char *func_020e37a0(char *, const char *);
void func_02093f80(s32, s32);
void func_020b1ee8(u32, char *);

u32 func_02092444(u32 id, const char *name, u32 a2) {
    u32 i;
    if (name == NULL || a2 == 0) {
        return 0;
    }
    if (id >= 100 && data_0212061c[(u32)(id - 100)].id != 0) {
        if (data_0212061c[(u32)(id - 100)].name != NULL && func_020e3870(data_0212061c[(u32)(id - 100)].name, name) != 0) {
            return 0;
        }
    } else {
        id = func_02097ba8();
        if (id == 0) {
            return 0;
        }
    }
    i = id - 100;
    data_0212061c[i].id = id;
    data_0212061c[i].flag = 1;
    data_0212061c[i].unk2 = 0;
    if (data_0212061c[i].name != NULL) {
        func_020758ec(4, data_0212061c[i].name, 0);
    }
    data_0212061c[i].name = func_020758c0(4, func_020e378c(name) + 1);
    if (data_0212061c[i].name == NULL) {
        func_02093f80(9, -80001);
        return 0;
    }
    func_020e37a0(data_0212061c[i].name, name);
    data_0212061c[i].unk8 = a2;
    func_020b1ee8(id, data_0212061c[i].name);
    return id;
}

#pragma thumb reset
