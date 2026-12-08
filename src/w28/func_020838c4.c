#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *win;      /* 0x00 */
    u32 *oam;       /* 0x04 */
    u8 text[0xd];   /* 0x08 */
    u8 f15;         /* 0x15 */
} UnkObj_02120304;

typedef struct {
    void (*fn[5])(u8 *);
} UnkTab_0210de98;

extern UnkObj_02120304 *data_02120304;
extern UnkTab_0210de98 data_0210de98;
BOOL func_0208a084(void);
void func_0207f11c(void (*cb)(void));
void func_0207f15c(s32 *out, s32 a);
void func_02083428(void);
void func_02083764(void);

void func_020838c4(void) {
    UnkTab_0210de98 tab = data_0210de98;
    s32 idx;
    if (func_0208a084() == 0) {
        if (data_02120304->f15 == 0) {
            *data_02120304->oam &= 0xc1fffcff;
            func_0207f11c(func_02083428);
            return;
        }
        func_0207f15c(&idx, 0);
        tab.fn[idx](data_02120304->text);
        func_0207f11c(func_02083764);
    }
}

#pragma thumb reset
