#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 pad[0x174]; u8 f174[0xf8]; u8 f26c[4]; } UnkG_0204e488;
typedef struct { u8 pad[0x1304]; u32 flags; } UnkObj_0204e488;
extern UnkG_0204e488 *data_027e0064;
BOOL func_02015864(void *, u32);
BOOL func_02014d84(void *, u32);
static inline BOOL Any_0204e488(void) {
    u32 i;
    for (i = 0; i < 64; i++) {
        if (func_02015864(data_027e0064->f26c, i)) {
            return TRUE;
        }
    }
    return FALSE;
}
u8 func_0204e488(UnkObj_0204e488 *o, u32 x) {
    u8 cnt = 0;
    if (!(o->flags & 1)) {
        cnt++;
    }
    if (!(o->flags & 2)) {
        if (Any_0204e488()) {
            cnt++;
        }
    }
    if (!(o->flags & 4)) {
        cnt++;
        if (func_02014d84(data_027e0064->f174, x)) {
            cnt++;
        }
    }
    return cnt;
}
#pragma thumb reset
