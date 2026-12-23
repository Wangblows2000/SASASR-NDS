// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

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
