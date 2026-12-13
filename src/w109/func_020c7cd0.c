// bss: 0x02126df8-0x02126e34
#include <nitro/types.h>

typedef struct {
    u8 pad0[0x38];
    u32 numWaves;
} UnkWaveArc_020c7cd0;

UnkWaveArc_020c7cd0 data_02126df8 = {0};

UnkWaveArc_020c7cd0 *func_020c7804(s32 no);
s32 func_020c774c(s32 no, void *buf, s32 size, s32 ofs);
u32 func_020c74ec(void);
UnkWaveArc_020c7cd0 *func_020c794c(void *heap, u32 size, void (*cb)(void *), u32 arg, s32 no);
void func_020c7e2c(void *arg);
void func_020d5208(const void *src, void *dst, u32 size);
void func_020d5174(u32 val, void *dst, u32 size);
void func_020d7510(const void *addr, u32 size);
void func_020c7824(s32 no, void *data);

#pragma thumb on
UnkWaveArc_020c7cd0 *func_020c7cd0(s32 no, void *heap, BOOL flag)
{
    u32 sz;
    UnkWaveArc_020c7cd0 *p;
    u32 tbl;
    u32 group;
    s32 rd;

    p = func_020c7804(no);
    if (p == NULL) {
        group = 0;
        if (func_020c774c(no, &data_02126df8, 0x3c, 0) != 0x3c) {
            return (UnkWaveArc_020c7cd0 *)group;
        }
        tbl = data_02126df8.numWaves * 4;
        {
            u32 two = tbl * 2;
            sz = two + 0x3c;
        }
        if (heap == NULL) {
            return (UnkWaveArc_020c7cd0 *)group;
        }
        if (flag) {
            group = func_020c74ec();
        }
        p = func_020c794c(heap, sz + 0x20, func_020c7e2c, group, no);
        if (p == NULL) {
            return NULL;
        }
        rd = func_020c774c(no, p, tbl + 0x3c, 0);
        if (rd != tbl + 0x3c) {
            return NULL;
        }
        func_020d5208((u8 *)p + 0x3c, (u8 *)p + 0x3c + p->numWaves * 4, tbl);
        func_020d5174((u32)((u8 *)p + 0x3c), 0, tbl);
        func_020d7510(p, sz);
        if (flag) {
            func_020c7824(no, p);
        }
    }
    return p;
}
#pragma thumb reset
