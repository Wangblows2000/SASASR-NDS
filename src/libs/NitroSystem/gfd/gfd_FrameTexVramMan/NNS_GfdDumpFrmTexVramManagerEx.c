#include <nitro/types.h>

typedef struct {
    u32 start;
    u32 end;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 ofs;
} UnkRegion_020c0920;

typedef void (*UnkCb_020c0920)(s32 i, u32 start, u32 end, u32 size, u32 f8, void *arg);

extern UnkRegion_020c0920 vramRegions_[5];

#pragma thumb on
void NNS_GfdDumpFrmTexVramManagerEx(UnkCb_020c0920 cb, void *arg) {
    s32 i;
    for (i = 0; i < 5; i++) {
        UnkRegion_020c0920 *r = &vramRegions_[i];
        cb(i, r->start + r->ofs, r->end + r->ofs, r->fc != 0 ? 0x10000 : 0x20000, r->f8, arg);
    }
}
#pragma thumb reset
