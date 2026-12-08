#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212022c;
extern u8 data_0210d5dc[];
extern void *data_021202b8;
void func_020cf088(void *buf, int offs, u32 size);
void func_0207c7f0(void *name, void (*load)(void *buf, int offs, u32 size));
void *func_0208cf4c(int a, int b);
void *func_0207f278(void *a, void *b, void *c, void *d);
void *func_0207c928(void);
void func_0208d204(void *w, int x, int y, int wd, int ht, int pal, void *font, void *text);
void func_0208d2e4(void *w);

BOOL func_0207c708(void *a, void *b, void *c) {
    void *w;
    void *text;
    if (data_0212022c) {
        return FALSE;
    }
    func_0207c7f0(data_0210d5dc, func_020cf088);
    *(vu32 *)0x04001010 = 0x01920000;
    w = func_0208cf4c(1, 0);
    text = func_0207f278(data_021202b8, a, b, c);
    func_0208d204(w, 0x14, 0, 0xd8, 0x40, 2, func_0207c928(), text);
    func_0208d2e4(w);
    data_0212022c = 1;
    return TRUE;
}

#pragma thumb reset
