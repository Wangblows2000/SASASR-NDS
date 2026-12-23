// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"

typedef struct W20Node W20Node;

struct W20Node {
    u32 f0;
    W20Node *next;
    W20Node *prev;
};

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#define W20_V8(a) virtual s32 v##a##0(...); virtual s32 v##a##1(...); virtual s32 v##a##2(...); virtual s32 v##a##3(...); \
    virtual s32 v##a##4(...); virtual s32 v##a##5(...); virtual s32 v##a##6(...); virtual s32 v##a##7(...);
#define W20_VTABLE \
    W20_V8(0) W20_V8(1) W20_V8(2) W20_V8(3) W20_V8(4) W20_V8(5) W20_V8(6) W20_V8(7)

struct W20Obj {
    W20_VTABLE
    u8 pad4[0x20];
    W20Node node;      /* +0x24 */
    u8 f30[0xb];       /* +0x30 */
    u8 f3b;
    s32 f3c;
    s32 f40;
    u8 pad44[0xa];
    u16 f4e;
    u8 pad50[8];
    u32 f58;
    s32 f5c;
    s32 f60;
    s32 f64;
    s32 f68;
    u8 pad6c[0xc2 - 0x6c];
    u16 fc2;
    u8 padc4[4];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;         /* +0xce */
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 fcf : 8;        /* +0xcf */
    u8 padd0[4];
    void *fd4;
    struct W20Obj *fd8;
    u8 paddc[4];
    struct W20Obj *fe0;
    u8 pade4[4];
    u8 *fe8;
    u8 padec[0xc];
    u8 ff8[4];
    u8 padfc[0x148 - 0xfc];
    s32 f148;
    s32 f14c;
};

struct UnkObj_020636b8 {
    W20_VTABLE
    u8 pad4[0x5c - 4];
    s32 f5c;
    s32 f60;
    s32 f64;
    s32 f68;
    u32 f6c[4];
    s32 f7c[4];
    s32 f8c[4];
    u32 f9c[4];
    s32 fac[4];
    u8 fbc[4];
    s16 fc0;
    s16 fc2;
    u8 fc4;
    u8 padc5[3];
    s32 fc8;
    u8 padcc[2];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 3;
};

extern "C" u8 gUiSceneManager[];
extern "C" s32 UiSceneManager_PlayLoopingAnim(void *p, u32 key, u32 a, s32 b, s32 c, u8 d, s32 e, u8 f);

#pragma thumb on

extern "C" void UiObject_StepAnim(UnkObj_020636b8 *o) {
    BOOL hit;
    BOOL done;
    s32 cur;
    s32 a;
    s32 b;
    s32 c;
    a = o->f5c;
    b = o->f60;
    hit = FALSE;
    done = FALSE;
    cur = o->f68;
    c = o->f64;
    if (a != b) {
        cur += (a < b) ? 1 : -1;
        if (a < b && cur >= b) {
            hit = TRUE;
        } else if (a >= b) {
            if (cur <= b) {
                hit = TRUE;
            }
        } else if (cur >= b) {
            hit = TRUE;
        }
        if (hit) {
            if (o->fc2 != -1) {
                o->fc2--;
            }
            if (o->fc2 == 0) {
                o->b3 = 0;
                if (o->fc4) {
                    done = TRUE;
                    o->fc4 = 0;
                }
            } else {
                cur = o->f64;
            }
        }
    } else if (cur != b || c != b) {
        if (o->fc8 == 0) {
            cur += (a < c) ? 1 : -1;
            if (cur == c) {
                o->fc8 = 1;
            }
        } else if (o->fc8 == 1) {
            cur += (c < b) ? 1 : -1;
            if (cur == b) {
                if (o->fc2 != -1) {
                    o->fc2--;
                }
                if (o->fc2 == 0) {
                    o->b3 = 0;
                    o->fc8 = 0;
                    if (o->fc4) {
                        done = TRUE;
                        o->fc4 = 0;
                    }
                } else if (b == a) {
                    cur = a;
                    o->fc8 = 0;
                } else {
                    cur = c;
                }
            }
        }
    }
    o->f68 = cur;
    if (done) {
        s32 i;
        for (i = 0; i < o->fc0; i++) {
            UiSceneManager_PlayLoopingAnim(gUiSceneManager, o->f9c[i], o->f6c[i], o->f8c[i], o->f7c[i], o->fbc[i], o->fac[i], 1);
        }
        o->fc0 = 0;
        o->fc4 = 0;
    }
    o->v50();
    o->b4 = 1;
}
#pragma thumb reset
