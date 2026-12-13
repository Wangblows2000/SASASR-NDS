#include <nitro/types.h>

typedef struct UnkInd_020de654 {
    u16 apiid;   /* 0x00 */
    u16 err;     /* 0x02 */
    u16 state;   /* 0x04 */
    u16 port;    /* 0x06 */
    u32 f08;     /* 0x08 */
    u32 f0c;     /* 0x0c */
    u16 f10;     /* 0x10 */
    u16 f12;     /* 0x12 */
    u8 mac[6];   /* 0x14 */
    u16 f1a;     /* 0x1a */
    u32 arg;     /* 0x1c */
    u16 f20;     /* 0x20 */
    u16 f22;     /* 0x22 */
    u8 pad24[0x44 - 0x24];
} UnkInd_020de654;

typedef void (*UnkCb_020de654)(void *);

typedef struct UnkWork_020de654 {
    u8 pad00[0xcc];
    UnkCb_020de654 portCb[16]; /* 0x0cc */
    u32 portArg[16];           /* 0x10c */
} UnkWork_020de654;

void func_020d5174(void *dst, s32 v, u32 n);
void func_020d8564(u8 *mac);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
s32 func_020de234(void);
UnkWork_020de654 *func_020de228(void);
u16 func_020de5c0(void);
u16 func_020de59c(void);

#pragma thumb on

s32 func_020de654(u16 port, UnkCb_020de654 cb, u32 arg) {
    UnkInd_020de654 ind;
    u32 e;
    s32 r;
    UnkWork_020de654 *w;
    if (cb != NULL) {
        func_020d5174(&ind, 0, sizeof(ind));
        ind.apiid = 0x82;
        ind.err = 0;
        ind.state = 0x19;
        ind.port = port;
        ind.f08 = 0;
        ind.f0c = 0;
        ind.f10 = 0;
        ind.f1a = 0xffff;
        ind.arg = arg;
        ind.f12 = 0;
        func_020d8564(ind.mac);
    }
    e = func_020d83fc();
    r = func_020de234();
    if (r != 0) {
        func_020d8410(e);
        return r;
    }
    w = func_020de228();
    w->portCb[port] = cb;
    w->portArg[port] = arg;
    if (cb != NULL) {
        ind.f22 = func_020de5c0();
        ind.f20 = func_020de59c();
        cb(&ind);
    }
    func_020d8410(e);
    return 0;
}

#pragma thumb reset
