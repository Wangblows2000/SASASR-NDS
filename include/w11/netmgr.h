/* w11: manager object at data_027e018c (0x02042b38 ctor). C++-only helpers. */
#ifndef W11_NETMGR_H
#define W11_NETMGR_H

#include <nitro/types.h>

typedef void (*UnkCb_w11)(void *, void *);

#ifdef __cplusplus
extern "C" {
#endif
void *NetEventQueue_Peek(void *q);
void NetEventQueue_Remove(void *q, void *m);
void *NetHeap_Alloc(void *heap, u32 size, s32 tag);
void *_ZnwmPv(u32 size, void *mem);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
struct UnkObj_w11 {
    virtual void v0();
};
#else
typedef struct UnkObj_w11 UnkObj_w11;
#endif

struct UnkMgr_w11 {
    void *f0;
    u8 *f4;
    void *f8;
    void *fc;
    void *f10;
    void *f14;
    u8 *f18;
    u8 *f1c;
    void *f20;
    u32 f24;
    UnkObj_w11 *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u8 q[8];
    u8 pad38[4];
    void *f3c;
#ifdef __cplusplus
    /* Inline member: CW keeps the `if (cb)` test when inlined with cb == 0. */
    inline void flush(void *ctx, UnkCb_w11 cb)
    {
        void *m;
        while ((m = NetEventQueue_Peek(q)) != 0) {
            if (cb != 0) {
                cb(ctx, m);
            }
            NetEventQueue_Remove(q, m);
        }
    }
#endif
};

#endif
