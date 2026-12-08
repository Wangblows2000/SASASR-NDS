// bss: 0x0212027c-0x02120280
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0[3][4];
    void *f30[0x2f];
    void *fec[4];
    u32 ffc[2];
    u32 f104[4];
} UnkStruct_0212027c;

UnkStruct_0212027c *data_0212027c = 0;
void func_0208e3c8(s32 a, void *task);
void func_0208c7f0(u32 h);
void func_0208cf2c(u32 h);
void func_0208ddfc(void *p);
void func_0208d650(void **p);

void func_0207de60(void *task) {
    s32 i;
    s32 j;
    func_0208e3c8(0, task);
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 4; i++) {
            func_0208cf2c(data_0212027c->f0[j][i]);
            if (j == 0) {
                func_0208c7f0(data_0212027c->f104[i]);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        func_0208c7f0(data_0212027c->ffc[i]);
    }
    for (i = 0; i < 4; i++) {
        func_0208ddfc(data_0212027c->fec[i]);
    }
    for (i = 0; i < 0x2f; i++) {
        func_0208ddfc(data_0212027c->f30[i]);
    }
    func_0208d650((void **)&data_0212027c);
}

#pragma thumb reset
