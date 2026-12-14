#include <nitro/types.h>

typedef struct {
    vu16 f0;
    u8 pad2[2];
    vu32 f4;
} UnkStruct_0211dd00;

extern UnkStruct_0211dd00 data_0211dd00;
extern vu8 data_0211dd20;

s32 func_020d88dc(s32 tag, u32 data, s32 err);
u64 func_020d7dd8(void);
void func_020d74f4(const volatile void *p, u32 size);
void WaitByLoop(s32 n);
u64 _ll_udiv(u64 a, u64 b);
u64 _ull_mul(u64 a, u64 b);

static inline BOOL Read_020740cc(u32 addr, u32 size, u32 buf)
{
    if (func_020d88dc(4, 0x02002300 | ((addr >> 16) & 0xff), 0) < 0) {
        return FALSE;
    }
    if (func_020d88dc(4, 0x10000 | (addr & 0xffff), 0) < 0) {
        return FALSE;
    }
    if (func_020d88dc(4, 0x20000 | (size >> 16), 0) < 0) {
        return FALSE;
    }
    if (func_020d88dc(4, 0x30000 | (size & 0xffff), 0) < 0) {
        return FALSE;
    }
    if (func_020d88dc(4, 0x40000 | (buf >> 16), 0) < 0) {
        return FALSE;
    }
    {
        s32 e = func_020d88dc(4, 0x01050000 | (buf & 0xffff), 0);
        BOOL r = FALSE;
        if (e >= 0) {
            r = TRUE;
        }
        return r;
    }
}

static inline BOOL Write_020740cc(u32 addr, u32 size, u32 buf)
{
    if (func_020d88dc(4, 0x02002500 | ((addr >> 16) & 0xff), 0) < 0) {
        return FALSE;
    }
    if (func_020d88dc(4, 0x10000 | (addr & 0xffff), 0) < 0) {
        return FALSE;
    }
    if (func_020d88dc(4, 0x20000 | size, 0) < 0) {
        return FALSE;
    }
    if (func_020d88dc(4, 0x30000 | (buf >> 16), 0) < 0) {
        return FALSE;
    }
    {
        s32 e = func_020d88dc(4, 0x01040000 | (buf & 0xffff), 0);
        BOOL r = FALSE;
        if (e >= 0) {
            r = TRUE;
        }
        return r;
    }
}

static inline BOOL Status_020740cc(u32 p)
{
    if (func_020d88dc(4, 0x02002200 | (p >> 24), 0) < 0) {
        return FALSE;
    }
    if (func_020d88dc(4, 0x10000 | ((p >> 8) & 0xffff), 0) < 0) {
        return FALSE;
    }
    {
        s32 e = func_020d88dc(4, 0x01020000 | ((p << 8) & 0xff00), 0);
        BOOL r = FALSE;
        if (e >= 0) {
            r = TRUE;
        }
        return r;
    }
}

static inline BOOL Cmd_020740cc(u32 w)
{
    {
        s32 e = func_020d88dc(4, w, 0);
        BOOL r = FALSE;
        if (e >= 0) {
            r = TRUE;
        }
        return r;
    }
}

#pragma opt_loop_invariants off
#pragma thumb on

BOOL func_020740cc(s32 state, u32 addr, u32 size, u32 buf)
{
    BOOL ok = FALSE;
    u64 start;
    u8 st;

    for (;;) {
        if (!ok) {
            data_0211dd00.f4 = 0;
            switch (state) {
            case 0:
                break;
            case 1:
                ok = Read_020740cc(addr, size, buf);
                break;
            case 2:
                ok = Cmd_020740cc(0x03002000);
                break;
            case 3:
                ok = Write_020740cc(addr, size, buf);
                start = func_020d7dd8();
                break;
            case 4:
            case 5:
                ok = Status_020740cc((u32)&data_0211dd20);
                break;
            case 6:
                ok = Cmd_020740cc(0x03002d00);
                break;
            case 7:
                ok = Cmd_020740cc(0x03002100);
                break;
            }
        } else if (data_0211dd00.f4 == 1) {
            ok = FALSE;
            if (data_0211dd00.f0 != 0) {
                break;
            }
            switch (state) {
            case 0:
                break;
            case 1:
                return TRUE;
            case 2:
                state = 4;
                break;
            case 3:
                state = 5;
                break;
            case 4:
            case 5:
                func_020d74f4(&data_0211dd20, 1);
                if (state == 4) {
                    if (data_0211dd20 & 2) {
                        state = 3;
                        break;
                    }
                    return FALSE;
                }
                st = data_0211dd20;
                if (!(st & 1)) {
                    return TRUE;
                }
                if ((st & 0x20) || _ll_udiv(_ull_mul(func_020d7dd8() - start, 64), 0x82ea) > 4000) {
                    state = 6;
                } else {
                    WaitByLoop(0x4000);
                }
                break;
            case 6:
                return FALSE;
            case 7:
                return TRUE;
            }
        }
    }
    return ok;
}

#pragma thumb reset
