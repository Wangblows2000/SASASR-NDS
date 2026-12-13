#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
    u32 *f4;
    u8 ent[12];   /* 0x08 */
    u8 f14;         /* 0x14 */
    u8 f15;         /* 0x15 */
} UnkObj_02120304;

extern UnkObj_02120304 *data_02120304;

s32 func_0207e110(void);
void func_0207e120(s32 a);
void func_0207e130(s32 a);
void func_0207e140(s32 a);
void func_02089254(s32 se);
void func_020d5174(void *dst, s32 v, u32 n);
void func_0207f11c(void (*fn)(void));
void func_020836cc(void);
BOOL func_0208397c(void);
void func_02083854(void);
void func_02083934(void);
void func_020837dc(void);
BOOL func_02083670(s32 n);

void func_020834a8(void) {
    s32 key = func_0207e110();

    switch (key) {
    case 0:
        return;
    case 0x10:
        if (data_02120304->f14 == 0 && data_02120304->ent[2] == 0) {
            break;
        }
        func_02089254(3);
        if (data_02120304->ent[data_02120304->f14 * 3 + 2] == 0) {
            data_02120304->f14--;
        }
        func_020d5174(&data_02120304->ent[data_02120304->f14 * 3], 0, 3);
        if (data_02120304->f14 == 0 && data_02120304->ent[2] == 0) {
            func_0207e120(0);
        }
        func_0207e130(1);
        func_0207e140(0);
        break;
    case 0x11:
        if (data_02120304->f14 < 3 && data_02120304->ent[data_02120304->f14 * 3 + 2] != 0) {
            func_02089254(1);
            data_02120304->f14++;
            func_0207e140(0);
        }
        break;
    case 0x12:
        data_02120304->f15 = 0;
        func_02089254(7);
        func_0207f11c(func_020836cc);
        return;
    case 0x13:
        if (func_0208397c()) {
            func_02089254(6);
            data_02120304->f15 = 1;
        } else {
            data_02120304->f15 = 2;
            func_02089254(9);
        }
        data_02120304->f14 = 3;
        *data_02120304->f4 = (*data_02120304->f4 & 0xc1fffcff) | 0x200;
        func_02083854();
        func_02083934();
        func_0207f11c(func_020836cc);
        return;
    default:
        if (data_02120304->f14 == 3 && func_02083670(0x1a)) {
            break;
        }
        func_02089254(1);
        {
            u8 *e = data_02120304->ent;
            s32 n = data_02120304->f14 * 3;
            if (e[(u32)(n + 2)] == 0) {
                e[(u32)(n + 2)] = key;
            } else if (e[(u32)(n + 1)] == 0) {
                e[(u32)(n + 1)] = e[(u32)(n + 2)];
                e[(u32)(n + 2)] = key;
                if (func_02083670(0x1a) && data_02120304->f14 < 3) {
                    data_02120304->f14++;
                }
            } else {
                e[n] = e[(u32)(n + 1)];
                e[(u32)(n + 1)] = e[(u32)(n + 2)];
                e[(u32)(n + 2)] = key;
                if (data_02120304->f14 < 3) {
                    data_02120304->f14++;
                }
            }
        }
        func_0207e120(1);
        if (data_02120304->f14 < 3) {
            func_0207e140(1);
        } else {
            func_0207e140(0);
        }
        if (data_02120304->f14 == 3 && func_02083670(0x1a)) {
            func_0207e130(0);
        }
        break;
    }
    func_020837dc();
    func_02083854();
}

#pragma thumb reset
