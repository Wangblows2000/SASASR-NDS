#ifndef W55_WLERR_H
#define W55_WLERR_H
/* w55: shared error-latch inline for UnkStruct_wlchild. */
#include <w55/wlchild.h>
#ifdef __cplusplus
extern "C" {
#endif

void NetErrorScreen_Show(s32 a);
void NetEventQueue_PushSimple(u32 q, s32 code);

static inline BOOL IsMultiBootChild(void) {
    if (*(vu16 *)0x02fffc40 == 2) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static inline void LatchError(UnkStruct_wlchild *p, u32 code) {
    if (p->f31a8 == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            if (IsMultiBootChild()) {
                NetErrorScreen_Show(0);
            }
            NetEventQueue_PushSimple(p->fc, 0xf);
            p->f31a8 = code;
            break;
        }
    }
}

#ifdef __cplusplus
}
#endif
#endif
