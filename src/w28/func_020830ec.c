#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *win;      /* 0x00 */
    u32 *oam;       /* 0x04 */
    u8 text[0x21];  /* 0x08 */
    u8 f29;         /* 0x29 */
    u8 f2a;         /* 0x2a */
} UnkObj_02120300;

typedef struct {
    void (*fn[2])(u8 *);
} UnkTab_0210de0c;

extern UnkObj_02120300 *data_02120300;
extern UnkTab_0210de0c data_0210de0c;
BOOL func_0208a084(void);
void func_0207f11c(void (*cb)(void));
void func_0207f15c(s32 *out, s32 a);
void func_02082ccc(void);
void func_02082f24(void);

void func_020830ec(void) {
    UnkTab_0210de0c tab = data_0210de0c;
    s32 idx;
    if (func_0208a084() == 0) {
        if (data_02120300->f2a == 0) {
            *data_02120300->oam &= 0xc1fffcff;
            func_0207f11c(func_02082ccc);
            return;
        }
        func_0207f15c(&idx, 0);
        tab.fn[idx](data_02120300->text);
        func_0207f11c(func_02082f24);
    }
}

#pragma thumb reset
