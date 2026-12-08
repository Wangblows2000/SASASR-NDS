// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/pkt.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u32 f4;
} UnkStruct_02077728;

typedef struct {
    u8 pad0[0x34];
    u32 f34;
} UnkStruct_0211dd74;

typedef struct {
    u8 pad0[0x1c];
    s8 f1c;
} UnkStruct_0211dd94;

extern UnkStruct_0211dd74 data_0211dd74;
extern UnkStruct_0211dd94 data_0211dd94;

void func_02077bd4(void *dst, s32 v, u32 n);
u32 func_02077c78(u32 v);
s32 func_02077c48(void *dst, void *buf, u32 len, u32 x, void *hdr, u32 hlen);

s32 func_02077728(void *buf, u32 len, s32 flag, void *dst) {
    UnkStruct_02077728 hdr;
    func_02077bd4(&hdr, 0, sizeof(hdr));
    hdr.f1 = 2;
    hdr.f2 = func_02077ca0(0x5790);
    hdr.f4 = func_02077c78(data_0211dd74.f34);
    if (flag == 0xff || data_0211dd94.f1c == 0) {
        hdr.f4 = -1;
    }
    return func_02077c48(dst, buf, len, 0, &hdr, 8);
}

#pragma thumb reset
