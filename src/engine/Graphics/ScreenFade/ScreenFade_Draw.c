#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x11];
    u8 f11;
    u8 pad12[6];
    s32 f18;
    s32 f1c;
    s32 f20;
} UnkStruct_0203c2fc;

void ScreenFade_Draw(UnkStruct_0203c2fc *p, int n) {
    int i;
    if (n < 1) {
        n = 1;
    }
    if (p->f11) {
        for (i = 0; i < n; i++) {
            if (p->f1c < p->f20) {
                p->f1c += p->f18;
                if (p->f1c >= p->f20) {
                    p->f1c = p->f20;
                    p->f11 = 0;
                }
            } else {
                p->f1c -= p->f18;
                if (p->f1c <= p->f20) {
                    p->f1c = p->f20;
                    p->f11 = 0;
                }
            }
        }
    }
}

#pragma thumb reset
