#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1335];
    u8 f1335;
} UnkObj_020519a8;

typedef struct {
    u32 f0;
    UnkObj_020519a8 *f4;
} UnkG_020519a8;

typedef struct {
    u8 pad0[0x14];
    u8 f14[1];
} UnkReq_020519a8;

extern UnkG_020519a8 data_021189c0;
void func_0206c68c(void *, u32);

#pragma thumb on
void func_020519a8(void *unused, UnkReq_020519a8 *o)
{
    UnkObj_020519a8 *obj = data_021189c0.f4;
    if (obj != 0) {
        u8 n = obj->f1335;
        u32 pages = n / 6u;
        if (n % 6u != 0)
            pages++;
        func_0206c68c(o->f14, pages);
    }
}
#pragma thumb reset
