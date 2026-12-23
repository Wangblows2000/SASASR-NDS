#include <nitro/types.h>

typedef struct {
    u8 pad[0x388];
    u32 ready[2];
} UnkStruct_02fffc00;

#pragma thumb on
BOOL PXI_IsCallbackReady(u32 tag, u32 proc) {
    u32 mask = 1 << tag;
    UnkStruct_02fffc00 *w = (UnkStruct_02fffc00 *)0x02fffc00;
    return (w->ready[proc] & mask) ? TRUE : FALSE;
}
#pragma thumb reset
