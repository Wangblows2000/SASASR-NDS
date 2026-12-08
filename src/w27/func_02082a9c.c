#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *f38;      /* 0x38 */
    u8 pad3c[4];
    u16 h40;        /* 0x40 */
    u8 pad42[0xf];
    u8 f51;         /* 0x51 */
    u8 pad52[7];
    u8 f59;         /* 0x59 */
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 data_021202f8;
void func_02089254(s32 a);
void *func_0208e360(s32 a, void (*cb)(void), s32 c, s32 d);
void func_020828b4(void);

void func_02082a9c(void) {
    if (data_021202f8.f2 == data_021202f8.obj->h40 || data_021202f8.obj->f51 <= 4) {
        if (data_021202f8.obj->f59 == 0) {
            func_02089254(9);
            data_021202f8.obj->f59 = 1;
        }
    } else {
        func_02089254(0x13);
        data_021202f8.obj->f38 = func_0208e360(0, func_020828b4, 0, 0x78);
    }
}

#pragma thumb reset
