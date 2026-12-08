#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x28];
    u8 f28;
    u8 pad29;
} UnkEntry_020823b4;

typedef struct {
    UnkEntry_020823b4 *entries; /* 0x00 */
    u8 pad4[0x34];
    void *f38;                  /* 0x38 */
    u8 pad3c[0x16];
    u8 f52;                     /* 0x52 */
    u8 f53;
    u8 f54;                     /* 0x54 */
    u8 pad55[2];
    u8 f57;                     /* 0x57 */
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 data_021202f8;
s32 func_0207c3ac(void);
void func_02089254(s32 a);
void func_02082af4(void);
s32 func_020cda5c(s32 a, s32 b);
void func_020882d4(void);
void func_0207c410(void);
void func_02089e50(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_0207f11c(void (*cb)(void));
void func_02082b14(void);
void func_02082468(void);

void func_020823b4(void) {
    s32 idx;
    if (data_021202f8.obj->f38 != NULL || data_021202f8.obj->f57 != 0) {
        return;
    }
    switch (func_0207c3ac()) {
    case 0:
        func_02089254(7);
        break;
    case 1:
        if (data_021202f8.f0 == 4) {
            data_021202f8.obj->f54 = 1;
            func_02089254(6);
            func_02082af4();
            break;
        }
        idx = data_021202f8.f0 + func_020cda5c(data_021202f8.f2, 0x1c);
        if (data_021202f8.obj->entries[idx].f28 == 2) {
            func_02089254(9);
            func_020882d4();
            func_0207c410();
            func_02089e50(0xe, 1, 1, -1, 0);
            func_0207f11c(func_02082b14);
            return;
        }
        data_021202f8.obj->f54 = 1;
        data_021202f8.obj->f52 = idx;
        func_02089254(6);
        break;
    default:
        return;
    }
    func_0207f11c(func_02082468);
}

#pragma thumb reset
