#include <nitro/types.h>

typedef struct {
    u64 id;
    u8 unk8[0xc];
} UnkStruct_0208010c;

extern const char data_0210dcac[];
extern const char data_0210dccc[];
extern const char data_0210dce0[];

void *func_0208cf4c(s32 a, s32 b);
void func_020d8564(u8 *mac);
int func_020d683c(void *dst, u32 n, const char *fmt, ...);
void func_0208e070(u16 *dst, const char *src, u32 n);
void func_0208d204(void *w, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, u16 *str);
void func_0208d2e4(void *w);
void func_02073dec(UnkStruct_0208010c *p);

#pragma thumb on
void func_0208010c(void)
{
    UnkStruct_0208010c info;
    u32 d[4];
    u16 wbuf[21];
    char buf[20];
    u8 mac[6];
    void *win;
    u64 id;
    int i;

    win = func_0208cf4c(0, 0);
    func_020d8564(mac);
    func_020d683c(buf, 0x14, data_0210dcac, mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    func_0208e070(wbuf, buf, 0x14);
    func_0208d204(win, 8, 0x40, 0xf0, 0x1c, 2, 0x480, wbuf);
    func_02073dec(&info);
    id = info.id;
    if (id != 0) {
        d[3] = (u32)(id % 10 * 1000);
        id /= 10;
        for (i = 0; i < 3; i++) {
            d[2 - i] = (u32)(id % 10000);
            id /= 10000;
        }
        func_020d683c(buf, 0x14, data_0210dccc, d[0], d[1], d[2], d[3]);
        func_0208e070(wbuf, buf, 0x14);
    } else {
        func_020d683c(buf, 0x14, data_0210dce0);
        func_0208e070(wbuf, buf, 0x14);
    }
    func_0208d204(win, 8, 0x78, 0xf0, 0x1c, 2, 0x480, wbuf);
    func_0208d2e4(win);
}
#pragma thumb reset
