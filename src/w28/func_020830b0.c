#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *win;      /* 0x00 */
    u32 *oam;       /* 0x04 */
    u8 text[0x21];  /* 0x08 */
    u8 f29;         /* 0x29 */
    u8 f2a;         /* 0x2a */
} UnkObj_02120300;

extern UnkObj_02120300 *data_02120300;
u8 func_0208a074(void);
void func_02089254(s32 a);
void func_0208a04c(void);
void func_0207f11c(void (*cb)(void));
void func_020830ec(void);

void func_020830b0(void) {
    s32 a;
    data_02120300->f2a = func_0208a074();
    switch (data_02120300->f2a) {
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
    func_0207f11c(func_020830ec);
}

#pragma thumb reset
