#include <nitro/types.h>

typedef struct {
    u16 bitmap;
    u8 _2[0x1fe];
} UnkBuf_020dfabc;

typedef struct {
    UnkBuf_020dfabc buf[4];
    u16 fail[4];      /* 0x800 */
    u16 cur;          /* 0x808 */
    u16 cnt;          /* 0x80a */
    u16 _80c;
    u16 mask;         /* 0x80e */
    u8 _810[4];
    u16 size;         /* 0x814 */
    u16 _816;         /* 0x816 */
    u16 mode;         /* 0x818 */
    u8 _81a[2];
    u16 state;        /* 0x81c */
} UnkCtx_020dfabc;

u32 func_020d83fc(void);
void func_020d8410(u32 e);
u32 func_020de5c0(void);
void func_020d5040(u32 data, void *dst, u32 size);
s32 func_020df19c(void (*cb)(void *), void *arg, void *data, u16 size, u16 a, u16 b, u16 c);
void func_020df838(void *arg);

#pragma thumb on
void func_020dfabc(UnkCtx_020dfabc *c, u32 flag) {
    u32 e;
    u32 aids;
    u16 cur;
    u16 next;
    u32 fill;
    s32 r;

    e = func_020d83fc();
    if (c->buf[c->cur].bitmap == 0) {
        aids = func_020de5c0();
        cur = c->cur;
        next = (cur + 1) & 3;
        fill = (c->mode == 1) ? (u16)((next + 1) & 3) : next;
        func_020d5040(0, &c->buf[fill], sizeof(UnkBuf_020dfabc));
        c->buf[fill].bitmap = c->mask & (aids | 1);
        c->cur = next;
        c->buf[cur].bitmap = c->mask;
        if (flag == 1) {
            c->buf[cur].bitmap &= 0xfffe;
        }
        func_020d8410(e);
        r = func_020df19c(func_020df838, c, &c->buf[cur], c->size, aids & c->mask, c->_816, 1);
        if (r == 7) {
            c->fail[cur] = 0xffff;
            c->cnt = (c->cnt + 1) & 3;
            return;
        }
        if (r != 0 && r != 2) {
            c->state = 5;
        }
    } else {
        func_020d8410(e);
    }
}
#pragma thumb reset
