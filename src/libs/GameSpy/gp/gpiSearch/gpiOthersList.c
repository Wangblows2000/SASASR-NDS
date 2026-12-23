#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x14c];
    u32 a;
    u32 b;
} Msg_020aa2b4;

int gpiInitSearchData(u8 **p, Msg_020aa2b4 **out, s32 type);
int gpiStartSearch(u8 **p, Msg_020aa2b4 *a, u32 b, u32 c, u32 e);

int gpiOthersList(u8 **p, u32 a, u32 b, u32 c, u32 d, u32 e) {
    Msg_020aa2b4 *m;
    int ret = gpiInitSearchData(p, &m, 9);
    if (ret != 0) {
        return ret;
    }
    m->a = a;
    m->b = b;
    ret = gpiStartSearch(p, m, c, d, e);
    if (ret != 0) {
        return ret;
    }
    return 0;
}

#pragma thumb reset
