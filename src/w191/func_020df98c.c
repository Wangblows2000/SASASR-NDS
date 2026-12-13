#include <nitro/types.h>

typedef struct {
    u8 buf[4][0x200];
    u16 seq[4];       /* 0x800 */
    u16 cur;          /* 0x808 */
    u16 sendIdx;      /* 0x80a */
    u8 _80c[0x814 - 0x80c];
    u16 size;         /* 0x814 */
    u8 _816[0x81c - 0x816];
    u16 state;        /* 0x81c */
} UnkCtx_020df98c;

typedef struct {
    u16 apiid;
    u16 err;          /* 0x02 */
    u16 cmd;          /* 0x04 */
    u8 _6[6];
    u16 *data;        /* 0x0c */
    u16 len;          /* 0x10 */
    u8 _12[0x1a - 0x12];
    u16 seq;          /* 0x1a */
    UnkCtx_020df98c *ctx;  /* 0x1c */
} UnkArg_020df98c;

s32 func_020de59c(void);
void func_020d5058(const void *src, void *dst, u32 size);

#pragma thumb on
void func_020df98c(UnkArg_020df98c *a) {
    UnkCtx_020df98c *c = a->ctx;

    if (c == NULL) {
        return;
    }
    if (a->err == 0) {
        switch (a->cmd) {
        case 7:
        case 9:
        case 0x19:
        case 0x1a:
            break;
        case 0x15: {
            u16 *data = a->data;
            u32 len = a->len;
            u16 bits = *data;
            s32 aid = func_020de59c();
            if (len != c->size && len > 0x200) {
                len = 0x200;
            }
            if (len < 4) {
                return;
            }
            if (!(bits & (1 << aid))) {
                return;
            }
            func_020d5058(data, c->buf[c->cur], len);
            c->seq[c->cur] = a->seq >> 1;
            c->cur = (c->cur + 1) & 3;
            break;
        }
        }
    } else {
        c->state = 5;
    }
}
#pragma thumb reset
