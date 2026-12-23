#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkC;
    u16 unkE;
    u8 pad10[6];
    u8 unk16;
    u8 unk17;
    u8 pad18[0xc];
    u32 unk24;
} UnkEnt_02097410;

u8 *func_020996c0(void);
BOOL func_02099adc(void);
BOOL func_02099df4(void);
s32 func_02099778(void);
UnkEnt_02097410 *func_020999a4(s32);
void *func_020758c0(u32, u32);
void func_020758ec(u32, void *, u32);
void func_0209a144(s32, s32, void *, u32);
u64 func_020d7dd8(void);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

void func_02097410(s32 a, u8 b) {
    u32 buf[2];
    u32 size = 4;
    u32 *p = buf;
    UnkEnt_02097410 *e;
    s32 n;
    u8 i;
    s32 j;
    u64 t;

    switch (b) {
    case 2:
        if (func_02099adc() && a == F8(0x56a)) {
            *p = 1;
            break;
        }
        size = 0x1c;
        p = func_020758c0(4, 0x1c);
        if (p == NULL) {
            return;
        }
        p[0] = 0;
        e = (UnkEnt_02097410 *)(func_020996c0() + 0x554);
        p[1] = ((e->unk17 << 16) & 0xffff0000) | e->unk16;
        p[2] = e->unk0;
        p[3] = e->unk4;
        p[4] = e->unk8;
        p[5] = ((e->unkC << 16) & 0xffff0000) | e->unkE;
        p[6] = e->unk24;
        break;
    case 3:
        ((u8 *)p)[0] = *(u16 *)(func_020996c0() + 0x630);
        ((u8 *)p)[1] = *(u16 *)(func_020996c0() + 0x630) >> 8;
        break;
    case 4:
        if (func_02099adc() && a == F8(0x56a)) {
            if (func_02099df4()) {
                n = 0;
            } else {
                n = func_02099778() - 1;
            }
            if (n == 0) {
                ((u8 *)p)[0] = 0;
                ((u8 *)p)[1] = 0;
                ((u8 *)p)[2] = 0;
                ((u8 *)p)[3] = 0;
                p[1] = F32(0x7c8);
                size = 8;
                break;
            }
            size = n * 0x18;
            size += 8;
            p = func_020758c0(4, size);
            if (p == NULL) {
                return;
            }
            p[0] = n;
            j = 1;
            for (i = 0; i < n; i++) {
                e = func_020999a4(i + 1);
                p[(u32)j++] = ((e->unk17 << 16) & 0xffff0000) | e->unk16;
                p[(u32)j++] = e->unk0;
                p[(u32)j++] = e->unk4;
                p[(u32)j++] = e->unk8;
                p[(u32)j++] = ((e->unkC << 16) & 0xffff0000) | e->unkE;
                p[(u32)j++] = e->unk24;
            }
            p[(u32)j] = F32(0x7c8);
        } else {
            size = 8;
            ((u8 *)p)[0] = 0;
            ((u8 *)p)[1] = 0;
            ((u8 *)p)[2] = 0;
            ((u8 *)p)[3] = 0;
            p[1] = F32(0x7c8);
        }
        break;
    }
    func_0209a144(b, a, p, size);
    if (p != buf) {
        func_020758ec(4, p, 0);
    }
    t = func_020d7dd8();
    *(u64 *)(func_020996c0() + 0x658) = t;
}

#pragma thumb reset
