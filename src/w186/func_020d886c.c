#include <nitro/types.h>

typedef void (*PxiCb)(u32 tag, u32 data, BOOL err);

typedef struct {
    u8 pad[0x388];
    u32 ready[2];
} UnkStruct_02fffc00;

extern PxiCb data_02129aa0[32];
u32 func_020d83fc(void);
u32 func_020d8410(u32 e);

#pragma thumb on
void func_020d886c(u32 tag, PxiCb cb) {
    UnkStruct_02fffc00 *w = (UnkStruct_02fffc00 *)0x02fffc00;
    u32 e = func_020d83fc();
    data_02129aa0[tag] = cb;
    if (cb) {
        w->ready[0] |= 1 << tag;
    } else {
        w->ready[0] &= ~(1 << tag);
    }
    func_020d8410(e);
}
#pragma thumb reset
