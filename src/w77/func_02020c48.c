#include <nitro/types.h>

#define G32(o) (*(u32 *)(data_027e0064 + (o)))
#define GS32(o) (*(s32 *)(data_027e0064 + (o)))
#define G8(o) (*(u8 *)(data_027e0064 + (o)))

typedef struct {
    u8 pad0[8];
    u8 f8;
} UnkStruct_02020c48;

extern u8 *data_027e006c;
extern u8 *data_027e0064;
extern void *data_021189c0;

u8 *func_02031e64(void *);
void func_0200dcf4(void *, s32);
fx32 func_020ce1a4(fx32 a, fx32 b);
u8 func_02014ddc(void *, u8);
u32 func_02015260(void *, u8);
u32 func_02015180(void *, u8);
void *func_0202c534(u8 *racer);
u32 func_0202c548(u8 *racer);
void func_02015228(void *, u8, u32);
void func_02015234(void *, u8, u8);
void func_02015240(void *, u8, u8);
void func_020152fc(void *, u8, u32);
void func_0201530c(void *, u8, u8);
void func_0201531c(void *, u8, u8);
u32 func_020152bc(void *, u8);
void func_02014da4(void *, u8);
void func_020132d4(void *, s32);
BOOL func_02014dfc(void *);
void func_020d5368(const void *src, void *dst, u32 n);
void func_020148f0(void *, u8);
u32 func_0204dc58(void *, s32);
void func_0204dc28(void *, s32, u32);
void func_0204dc7c(void *, s32, s32);
void func_0204dcb4(void *, u8, s32);

#pragma thumb on

void func_02020c48(UnkStruct_02020c48 *o)
{
    u8 *racer;
    u32 best;
    void *data;
    u32 size;
    u8 idx;
    u32 v;
    u32 sum;
    s32 i;
    s32 n;
    s32 id;

    racer = func_02031e64(data_027e006c);
    func_0200dcf4(*(void **)(data_027e006c + 0x58), 0);
    best = G32(0xbec);
    if (G32(0xbf0) < best) {
        best = G32(0xbf0);
    }
    if (G32(0xbf4) < best) {
        best = G32(0xbf4);
    }
    func_020ce1a4(*(u32 *)(racer + 0x7b8) / (best / 60), 0x399a);
    if (!o->f8) {
        u8 *save;
        u8 *race;
        save = data_027e0064 + 0x58;
        idx = G32(0xbd8);
        race = data_027e0064 + 0xacc;
        race[0x11c] = func_02014ddc(data_027e0064 + 0x174, idx);
        G32(0xbdc) = func_02015260(save, idx);
        G32(0xbe0) = func_02015180(save, idx);
        data = func_0202c534(racer);
        size = func_0202c548(racer);
        G8(0x1485) = idx;
        if (*(s32 *)(racer + 0xac0) >= GS32(0xb10) && GS32(0xb08) == 1) {
            v = func_02015180(save, idx);
            if (best < v || v == 0) {
                func_02015228(save, idx, best);
                func_02015234(save, idx, *(u32 *)(racer + 0x83c));
                func_02015240(save, idx, G8(0x1484) + 1);
            }
            race = data_027e0064 + 0xacc;
            n = *(s32 *)(race + 0x44);
            if (n > 5) {
                n = 5;
            }
            sum = 0;
            for (i = 0; i < n; i++) {
                sum += ((u32 *)(race + 0x120))[i];
            }
            v = func_02015260(save, idx);
            if (sum < v || v == 0) {
                func_020152fc(save, idx, sum);
                func_0201530c(save, idx, *(u32 *)(racer + 0x83c));
                func_0201531c(save, idx, G8(0x1484) + 1);
            }
            if (sum < func_020152bc(save, idx)) {
                func_02014da4(data_027e0064 + 0x174, idx);
                func_020132d4(data_027e0064 + 0x174, 0xc);
                if (func_02014dfc(data_027e0064 + 0x174)) {
                    func_020132d4(data_027e0064 + 0x174, 0xd);
                }
            }
        }
        {
            u16 *rec = (u16 *)(data_027e0064 + 0xc08);
            *rec = size;
            func_020d5368(data, rec + 1, size);
        }
        o->f8 = 1;
    }
    if (GS32(0xb08) == 1) {
        func_020148f0(data_027e0064 + 0x174, G32(0xbd8));
    }
    if (data_021189c0 != NULL && racer != NULL && GS32(0xb08) == 1) {
        id = GS32(0xbd8);
        v = func_0204dc58(data_021189c0, id);
        if (v == 0 || v > best) {
            func_0204dc28(data_021189c0, id, best);
            func_0204dc7c(data_021189c0, id, *(s32 *)(racer + 0x83c));
            func_0204dcb4(data_021189c0, id, 1);
            func_02015260(data_027e0064 + 0x58, id);
        }
    }
}
#pragma thumb reset
