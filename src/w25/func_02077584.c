// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/pkt.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x14];
    u8 *f14;
} UnkStruct_0211dd74;

typedef struct {
    u8 pad0[0x10];
    u8 f10[8];
} UnkStruct_02077584;

extern UnkStruct_0211dd74 data_0211dd74;
extern char data_0210d4dc[];

void func_02077bd4(void *dst, s32 v, u32 n);
void func_020779fc(void *p, u32 n, const char *key, u32 keylen);
void func_020776d0(u8 *buf, u32 a, u32 b, u32 c, u32 d, u32 e, void *key);
void func_02077728(u8 *buf, u32 a, u32 b, void *c);

s32 func_02077584(void *a, UnkStruct_02077584 *b, void *c) {
    u8 *buf = data_0211dd74.f14;
    u8 key[8];
    func_02077bd4(buf, 0, 0x5dc);
    func_02077bc4(key, b->f10, 8);
    func_020779fc(key, 8, data_0210d4dc, func_02077cf8(data_0210d4dc));
    func_020776d0(buf, 0x3000, 0, 0, 0, 0x11, key);
    func_02077728(buf, 0x18, 0, c);
    return 0;
}

#pragma thumb reset
