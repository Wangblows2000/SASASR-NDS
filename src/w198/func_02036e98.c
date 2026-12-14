#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x4d];
    u8 sleeping;   /* 0x4d */
    u8 f4e;        /* 0x4e */
    u8 f4f;        /* 0x4f */
    u8 f50;        /* 0x50 */
} UnkStruct_02036e98;

typedef struct {
    u8 pad0[0x78c];
    u8 f78c;
} UnkG_02036e98;

extern void *data_021145d4;
extern void *data_02118ba8;
extern void *data_027e018c;
extern UnkG_02036e98 *data_027e006c;
extern u8 data_02114f1c;

BOOL func_020060c8(void *p);
void func_0205ee58(void *p);
BOOL func_0204316c(void *p);
void func_020da6fc(s32 a, s32 b, s32 c);
BOOL func_020daa50(s32 a);
u8 func_0205f000(void *p);
void func_020373d8(s32 a);
void func_0205efe0(void *p);
BOOL func_020daa74(void);
void func_020d8488(void);
void func_020ce394(void);
void func_0205eff0(void *p);
void func_0205ef24(void *p);

void func_02036e98(UnkStruct_02036e98 *p) {
    BOOL r = FALSE;
    if ((*(vu16 *)0x02ffffa8 & 0x8000) >> 15) {
        if (p->sleeping == 0) {
            p->f4e = 0;
            p->f4f = 0;
            if (func_020060c8(data_021145d4) != 0 || p->f50 != 0) return;
            if (data_02118ba8 != 0) func_0205ee58(data_02118ba8);
            if (func_0204316c(data_027e018c) == 0) {
                func_020da6fc(0xc, 0, 0);
                r = TRUE;
            } else {
                func_020daa50(0);
                p->sleeping = 1;
                p->f4e = func_0205f000(data_02118ba8);
                p->f4f = data_02114f1c;
                func_020373d8(1);
                if (p->f4e == 0) func_0205efe0(data_02118ba8);
            }
        }
    } else if (p->sleeping != 0) {
        r = TRUE;
        if (func_020daa74() == 0) {
            if (func_020daa50(r) == 0) {
                do {
                    func_020d8488();
                } while (func_020daa50(1) == 0);
            }
            func_020ce394();
            if (data_02118ba8 != 0 && p->f4e == 0) func_0205eff0(data_02118ba8);
            if (p->f4f == 0) func_020373d8(0);
        }
        p->sleeping = 0;
    }
    if (r && data_02118ba8 != 0) {
        if (data_027e006c != 0) {
            if (data_027e006c->f78c == 0) func_0205ef24(data_02118ba8);
        } else {
            func_0205ef24(data_02118ba8);
        }
    }
}

#pragma thumb reset
