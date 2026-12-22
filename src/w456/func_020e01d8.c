#include <nitro/types.h>

typedef struct {
    u32 busy;
    u32 irq;
} UnkLock_020e01d8;

typedef struct {
    u32 speed;
    u32 phi;
} UnkSave_020e01d8;

typedef struct {
    vu16 ack;
    u16 lockId;
} UnkSync_020e01d8;

typedef struct {
    u16 makerCode;
    u8 gameCode[3];
    u8 _5;
    u16 f6;
    u32 f8;
} UnkBoot_020e01d8;

/* Fixed main RAM address, placed with the CodeWarrior absolute-address syntax:
 * a plain integer constant is rematerialised after the loop instead of kept. */
extern UnkBoot_020e01d8 hwBoot : 0x02fffc30;

extern u32 data_0212c288;
extern UnkSync_020e01d8 data_0212c284;
extern u8 data_0212c2c0[];
extern u8 data_0212c2c4[];

u32 func_020d647c(u32 mask);
void func_020e0074(u16 id, UnkLock_020e01d8 *l);
void func_020e0018(UnkSave_020e01d8 *p);
void func_020e004c(UnkSave_020e01d8 *p);
void func_020e00b0(u16 id, UnkLock_020e01d8 *l);
void func_020d74f4(void *p, u32 size);
void func_020d4b04(u32 dma, const void *src, void *dst, u32 size, BOOL flag);
BOOL func_020dff74(void);
void func_020d5088(const void *src, void *dst, u32 size);
void func_020d74c0(void);
void func_020e00c8(u32 data);
void WaitByLoop(s32 n);

#pragma thumb on
#pragma opt_rotateloops off
#pragma opt_common_subs off
void func_020e01d8(void)
{
    UnkLock_020e01d8 lock;
    UnkSave_020e01d8 save;
    u32 oldMask;
    u32 buf;
    u16 oldIme;
    s32 wait;
    int i;
    UnkBoot_020e01d8 *boot;
    u32 hdr;

    if (data_0212c288 != 0) {
        return;
    }
    data_0212c288 = 1;
    if (!(*(vu16 *)0x04000300 & 1)) {
        return;
    }
    oldMask = func_020d647c(0x40000);
    oldIme = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    func_020e0074(data_0212c284.lockId, &lock);
    wait = (*(vu16 *)0x04000204 & 0x8000) >> 15;
    func_020e0018(&save);
    *(vu16 *)0x04000204 &= ~0x8000;
    buf = (u32)data_0212c2c0;
    func_020d74f4((void *)(buf + 0x80), 0x40);
    buf += 0x80;
    func_020d4b04(1, (void *)0x08000080, (void *)buf, 0x40, 1);
    *(vu16 *)0x04000204 = (u16)((*(vu16 *)0x04000204 & ~0x8000) | (wait << 15));
    func_020e004c(&save);
    func_020e00b0(data_0212c284.lockId, &lock);
    if (*(u8 *)0x02ffff9b != 0 || *(u8 *)0x02ffff9a == 0) {
        hdr = (u32)data_0212c2c0;
        boot = &hwBoot;
        boot->makerCode = *(u16 *)(hdr + 0xbe);
        for (i = 0; i < 3; i++) {
            *(u8 *)((u32)boot + i + 2) = *(u8 *)(hdr + i + 0xb5);
        }
        boot->f6 = *(u16 *)(hdr + 0xb0);
        boot->f8 = *(u32 *)(hdr + 0xac);
        *(u8 *)0x02ffff9b = func_020dff74() ? 1 : 0;
        *(u8 *)0x02ffff9a = 1;
    }
    func_020d5088((void *)0xffff0020, data_0212c2c4, 0x9c);
    func_020d74c0();
    func_020e00c8((((u32)data_0212c2c0 - 0x02000000) >> 5) << 6 | 1);
    while (data_0212c284.ack != 1) {
        WaitByLoop(1);
    }
    {
        u16 prev = *(vu16 *)0x04000208;
        *(vu16 *)0x04000208 = oldIme;
        (void)prev;
    }
    func_020d647c(oldMask);
}
#pragma thumb reset
