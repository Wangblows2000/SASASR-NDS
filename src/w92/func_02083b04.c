#include <nitro/types.h>

#pragma thumb on

extern s32 data_02120308;
extern u8 data_020fda5c[];
extern void *data_021202b8;
extern char data_0210df38[];
extern const u16 data_020fda6c[];
extern const u16 data_020fda6e[];

void func_0207f15c(s32 *a, s32 *b);
s32 func_0207f178(void);
void *func_0208cf4c(s32 a, s32 b);
void *func_0207f268(void *p, s32 i);
s32 func_020d683c(char *buf, u32 n, const char *fmt, ...);
void func_0208e070(u16 *dst, const char *src, s32 n);
void func_0208d190(void *w, s32 a, s32 b, s32 c, s32 d, u16 *s, s32 e);
void *func_0207c928(void);
void func_0208d204(void *w, s32 a, s32 b, s32 c, s32 d, s32 e, void *f, void *text);
void func_0208d2e4(void *w);

void func_02083b04(void) {
    u16 wbuf[8];
    s32 mode;
    char buf[8];
    s32 icon = 0;
    s32 v;
    void *win;
    void *text;
    s32 y;
    s32 x;

    func_0207f15c(NULL, &mode);
    v = data_02120308;
    if (v >= -20099) {
    } else if (v >= -20100) {
        icon = 0x2;
    } else if (v >= -20101) {
        icon = 0x13;
    } else if (v >= -20107) {
        icon = 0x2;
    } else if (v >= -20108) {
        icon = 0x12;
    } else if (v >= -20109) {
        icon = 0x2;
    } else if (v >= -20110) {
        icon = 0x3;
    } else if (v >= -20999) {
        icon = 0x2;
    } else if (v >= -22999) {
    } else if (v >= -23999) {
        icon = 0x13;
    } else if (v >= -49999) {
    } else if (v >= -50002) {
        icon = 0x7;
    } else if (v >= -50003) {
        icon = 0x5;
    } else if (v >= -50098) {
    } else if (v >= -50099) {
        if (mode == 2) {
            icon = 5;
        } else {
            icon = 7;
        }
    } else if (v >= -51098) {
    } else if (v >= -51099) {
        if (mode == 2) {
            icon = 5;
        } else {
            icon = 8;
        }
    } else if (v >= -51102) {
        icon = 0x9;
    } else if (v >= -51103) {
        icon = 0x5;
    } else if (v >= -51199) {
    } else if (v >= -51299) {
        icon = 0x14;
    } else if (v >= -51302) {
        icon = 0x15;
    } else if (v >= -51303) {
        icon = 0x4;
    } else if (v >= -51999) {
    } else if (v >= -52002) {
        icon = 0xa;
    } else if (v >= -52003) {
        icon = 0x16;
    } else if (v >= -52099) {
    } else if (v >= -52103) {
        icon = 0xb;
    } else if (v >= -52199) {
    } else if (v >= -52203) {
        icon = 0xb;
    } else if (v >= -52299) {
    } else if (v >= -52399) {
        icon = 0x2;
    } else if (v >= -52999) {
    } else if (v >= -53299) {
        icon = 0x2;
    }
    win = func_0208cf4c(0, data_020fda5c[func_0207f178()]);
    text = func_0207f268(data_021202b8, icon);
    func_020d683c(buf, 8, data_0210df38, -data_02120308);
    func_0208e070(wbuf, buf, 8);
    y = data_020fda6e[func_0207f178() * 2];
    x = data_020fda6c[func_0207f178() * 2];
    func_0208d190(win, x, y, 2, 10, wbuf, 0);
    func_0208d204(win, 0xd, 0x3c, 0xe6, 0x5e, 2, func_0207c928(), text);
    func_0208d2e4(win);
}

#pragma thumb reset
