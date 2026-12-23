#include <nitro/types.h>
typedef struct { u8 pad[0x34]; u16 mode; u16 pad36; u16 x; u16 y; u8 id; u8 pad3d[3]; u8 b40; u8 b41; } UnkStruct_020c676c;
typedef struct { UnkStruct_020c676c *obj; } UnkHandle_020c676c;
#pragma thumb on
void NNS_SndHandleReleaseSeq(UnkStruct_020c676c * volatile *h) {
    if (*h) {
        *(s32 *)*h = 0;
        *h = 0;
    }
}
#pragma thumb reset
