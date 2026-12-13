#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    u32 wake;   /* 0x0c */
    void *pre;  /* 0x10 */
    u32 f14;
    void *post; /* 0x18 */
} UnkPm_020da6fc;

extern UnkPm_020da6fc data_0212b6e0;

void func_020dab50(void *list);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
u32 func_020d64c0(u32 mask);
BOOL func_020d7d8c(void);
u32 func_020d647c(u32 mask);
u16 func_020d849c(void);
BOOL func_020dff74(void);
u32 func_020daa74(void);
BOOL func_020da634(u32 *a, u32 *b);
void func_020d8478(u32 t);
BOOL func_020da584(u32 a, u32 b);
void func_020da28c(void);
void func_020da690(void);
void func_020da428(u16 trigger, u16 key);
void func_020d871c(void);
u32 func_020da90c(u32 a, u32 b, u32 c, u32 d);
BOOL func_020da50c(u32 a);
void func_020da5e8(void);

#define REG_IME (*(volatile u16 *)0x04000208)
#define REG_IF (*(volatile u32 *)0x04000214)
#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

static inline u16 SetIme_020da6fc(u16 v) {
    u16 old = REG_IME;
    REG_IME = v;
    return old;
}

void func_020da6fc(u32 trigger, u32 logic, u16 key) {
    u32 a;
    u32 b;
    u32 irq;
    u32 mask;
    u32 dispA;
    u32 dispB;
    u32 lcd;
    u16 ime;
    BOOL aborted = FALSE;
    u32 f1;
    u32 f2;

    func_020dab50(data_0212b6e0.pre);
    ime = SetIme_020da6fc(0);
    irq = func_020d83fc();
    mask = func_020d64c0(0x003fffff);
    func_020d647c(0x40000 | (func_020d7d8c() ? 8 : 0));
    func_020d8410(irq);
    SetIme_020da6fc(1);
    if (trigger & 8) {
        u16 t = func_020d849c();
        if (t == 2 || t == 3) {
            trigger &= ~8;
        }
    }
    if (trigger & 0x10) {
        if (!func_020dff74()) {
            trigger &= ~0x10;
        }
    }
    dispA = REG_DISPCNT;
    dispB = REG_DB_DISPCNT;
    lcd = func_020daa74();
    while (func_020da634(&a, &b)) {
        func_020d8478(0x51d23);
    }
    while (func_020da584(2, 0)) {
        func_020d8478(0x51d23);
    }
    func_020da28c();
    REG_DISPCNT &= 0xfffcffff;
    REG_DB_DISPCNT &= 0xfffeffff;
    func_020da28c();
    func_020da28c();
    func_020da690();
    data_0212b6e0.wake = 0;
    f1 = b ? 0x80 : 0;
    f2 = a ? 0x40 : 0;
    func_020d647c(0x40000);
    func_020da428((u16)(trigger | f2 | f1), (u16)(logic | key));
    while (data_0212b6e0.wake == 0) {
        func_020d871c();
    }
    func_020d647c(0x40000 | (func_020d7d8c() ? 8 : 0));
    if ((trigger & 8) && (REG_IF & 0x100000)) {
        aborted = TRUE;
    }
    if (!aborted) {
        if (lcd == 1) {
            while (func_020da90c(1, 1, 1, 1) != 1) {
            }
        } else {
            while (func_020da50c(1)) {
                func_020d8478(0x51d23);
            }
        }
        REG_DISPCNT = dispA;
        REG_DB_DISPCNT = dispB;
    }
    func_020d8478(0x360000);
    SetIme_020da6fc(0);
    func_020d647c(mask);
    func_020d8410(irq);
    SetIme_020da6fc(ime);
    if (aborted) {
        func_020da5e8();
    }
    func_020dab50(data_0212b6e0.post);
}

#pragma thumb reset
