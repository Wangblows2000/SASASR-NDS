#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *win;      /* 0x00 */
    u32 *oam;       /* 0x04 */
    u8 text[0xd];   /* 0x08 */
    u8 f15;         /* 0x15 */
} UnkObj_02120304;

extern UnkObj_02120304 *data_02120304;
u8 func_0208a074(void);
void func_02089254(s32 a);
void func_0208a04c(void);
void func_0207f11c(void (*cb)(void));
void func_020838c4(void);

void func_0208388c(void) {
    s32 a;
    data_02120304->f15 = func_0208a074();
    switch (data_02120304->f15) {
    case 0:
        a = 7;
        break;
    case 1:
        a = 0xe;
        break;
    default:
        return;
    }
    func_02089254(a);
    func_0208a04c();
    func_0207f11c(func_020838c4);
}

#pragma thumb reset
