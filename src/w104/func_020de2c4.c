#include <nitro/types.h>

typedef void (*UnkCb_020de2c4)(void *);

typedef struct UnkSub_020de2c4 {
    u8 pad00[0x72];
    u16 f72;
} UnkSub_020de2c4;

typedef struct UnkWork_020de2c4 {
    u8 pad00[4];
    UnkSub_020de2c4 *sub;      /* 0x004 */
    u8 pad08[8];
    void *buf;                 /* 0x010 */
    u8 pad14[2];
    u16 f16;                   /* 0x016 */
    UnkCb_020de2c4 apiCb[0x2c]; /* 0x018 */
    UnkCb_020de2c4 cb80;       /* 0x0c8 */
    UnkCb_020de2c4 portCb[16]; /* 0x0cc */
    u32 portArg[16];           /* 0x10c */
    u32 mask;                  /* 0x14c */
    u16 f150;                  /* 0x150 */
} UnkWork_020de2c4;

typedef struct UnkSys_020de2c4 {
    u16 f0;
    u8 pad02[2];
    UnkWork_020de2c4 *work;
} UnkSys_020de2c4;

typedef struct UnkInd_020de2c4 {
    u16 apiid;   /* 0x00 */
    u16 err;     /* 0x02 */
    u16 state;   /* 0x04 */
    u16 port;    /* 0x06 */
    u32 f08;     /* 0x08 */
    u32 f0c;     /* 0x0c */
    u16 f10;     /* 0x10 */
    u16 f12;     /* 0x12 */
    u8 pad14[6];
    u16 f1a;     /* 0x1a */
    u32 arg;     /* 0x1c */
    u16 f20;     /* 0x20 */
    u16 f22;     /* 0x22 */
    u8 pad24[0x3c - 0x24];
    u16 f3c;     /* 0x3c */
} UnkInd_020de2c4;

#define H(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define W(p, o) (*(u32 *)((u8 *)(p) + (o)))

extern UnkSys_020de2c4 data_0212b748;
extern UnkInd_020de2c4 data_0212b7a8;
extern u8 data_0212b7bc[];
extern u8 data_0212b7cc[];
extern u16 data_0212b7e8[];

void func_020d74f4(void *p, u32 n);
void func_020d7510(void *p, u32 n);
void func_020d5174(void *p, u32 v, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);
void func_020d5058(const void *src, void *dst, u32 n);
void func_020d5040(u32 v, void *dst, u32 n);
void func_020d86f4(void);
void func_020de0cc(void);
void func_020de564(void);
void func_020de60c(void);

#pragma thumb on

void func_020de2c4(u32 tag, u32 data, BOOL err) {
    UnkInd_020de2c4 *cb = (UnkInd_020de2c4 *)data;
    UnkWork_020de2c4 *w = data_0212b748.work;
    UnkCb_020de2c4 f;
    u16 api;

    if (err) {
        return;
    }
    func_020d74f4(w->buf, 0x100);
    if (w->f16 == 0) {
        func_020d74f4(w->sub, 0x800);
    }
    if (cb != w->buf) {
        func_020d74f4(cb, 0x100);
    }
    api = cb->apiid;
    if (api >= 0x2c) {
        if (api == 0x80) {
            if (cb->err == 0x13) {
                func_020d86f4();
            }
            f = w->cb80;
            if (f != NULL) {
                f(cb);
            }
        } else if (api == 0x82) {
            if (w->portCb[cb->port] != NULL) {
                cb->arg = w->portArg[cb->port];
                cb->f22 = w->mask;
                func_020d74f4((void *)cb->f08, w->sub->f72);
                w->portCb[cb->port](cb);
            }
        } else if (api == 0x81) {
            cb->apiid = 0xf;
            f = (UnkCb_020de2c4)((UnkInd_020de2c4 *)data)->arg;
            if (f != NULL) {
                f(cb);
            }
        }
    } else {
        u16 state;
        u16 s14, s10;
        u8 *pa;
        u8 *pb;
        u16 s4, s0;
        u16 aid;
        if (api == 0xe && (cb->state == 11 || cb->state == 12) && cb->err == 0) {
            func_020d74f4((void *)cb->f08, w->sub->f72);
        }
        if (((cb->apiid == 4 || cb->apiid == 2) && cb->err == 0) ||
            ((cb->apiid == 3 || cb->apiid == 0) && cb->err != 0)) {
            func_020de60c();
        }
        if (cb->apiid == 2 && cb->err == 0) {
            f = w->apiCb[cb->apiid];
            func_020de0cc();
            if (f != NULL) {
                f(cb);
            }
            return;
        }
        f = w->apiCb[cb->apiid];
        if (f != NULL) {
            f(cb);
            if (data_0212b748.f0 == 0) {
                return;
            }
        }
        if (cb->apiid != 8 && cb->apiid != 12) {
            goto end;
        }
        if (cb->apiid == 8) {
            state = H(cb, 8);
            aid = 0;
            s14 = H(cb, 0x10);
            pa = (u8 *)cb + 0xa;
            pb = (u8 *)cb + 0x14;
            s10 = H(cb, 0x12);
            s4 = H(cb, 0x2c);
            s0 = H(cb, 0x2e);
        } else if (cb->apiid == 12) {
            state = H(cb, 8);
            s14 = 0;
            pa = (u8 *)cb + 0x10;
            pb = NULL;
            aid = H(cb, 0xa);
            s10 = H(cb, 0xc);
            s4 = H(cb, 0x16);
            s0 = H(cb, 0x18);
        }
        if (state == 7 || state == 9 || state == 0x1a) {
            u16 i;
            if (state == 7) {
                w->mask |= 1 << s14;
            } else {
                w->mask &= ~(1 << s14);
            }
            w->f150 = aid;
            func_020d5174(&data_0212b7a8, 0, 0x44);
            data_0212b7a8.apiid = 0x82;
            data_0212b7a8.err = 0;
            data_0212b7a8.state = state;
            data_0212b7a8.f08 = 0;
            data_0212b7a8.f0c = 0;
            data_0212b7a8.f10 = 0;
            data_0212b7a8.f12 = s14;
            data_0212b7a8.f20 = aid;
            data_0212b7a8.f22 = w->mask;
            data_0212b7a8.f1a = 0xffff;
            data_0212b7a8.f3c = s10;
            func_020d5208(pa, data_0212b7bc, 6);
            if (pb != NULL) {
                func_020d5058(pb, data_0212b7cc, 0x18);
            } else {
                func_020d5040(0, data_0212b7cc, 0x18);
            }
            data_0212b7e8[0] = aid == 0 ? s4 : s0;
            if (aid != 0) {
                s0 = s4;
            }
            data_0212b7e8[1] = s0;
            for (i = 0; i < 16; i++) {
                data_0212b7a8.port = i;
                if (w->portCb[i] != NULL) {
                    data_0212b7a8.arg = w->portArg[i];
                    w->portCb[i](&data_0212b7a8);
                }
            }
        }
    }
end:
    func_020d74f4(w->buf, 0x100);
    func_020de564();
    if (cb != w->buf) {
        cb->apiid |= 0x8000;
        func_020d7510(cb, 0x100);
    }
}

#pragma thumb reset
