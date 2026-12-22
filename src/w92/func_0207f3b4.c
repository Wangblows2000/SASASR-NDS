// bss: 0x021202b0-0x021202b4
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 buf[0x1e280];
    u8 info[0x18];  /* 0x1e280 */
    void (*cb)(s32 ev); /* 0x1e298 */
    void *task;    /* 0x1e29c */
    u8 f1e2a0;
    u8 f1e2a1;
    u8 pad[2];
} UnkObj_021202b0;

UnkObj_021202b0 *data_021202b0 = 0;
void func_0208bad4(void);
void func_0208bd3c(u8 *state, u8 *flag);
void *func_0208bd74(void);
void func_020d5058(const void *src, void *dst, u32 n);
void func_0208e3c8(s32 a, void *task);
void func_0208d650(void *p);

void func_0207f3b4(void *task) {
    u8 st[2];
    func_0208bad4();
    if (data_021202b0->f1e2a0 && !data_021202b0->f1e2a1) {
        if (data_021202b0->cb) {
            data_021202b0->cb(0);
        }
        return;
    }
    func_0208bd3c(&st[1], &st[0]);
    switch (st[1]) {
    case 1: case 2: case 3: case 4:
        break;
    case 5:
        if (st[0]) {
            u8 *dst = data_021202b0->info;
            void *src = func_0208bd74();
            func_020d5058(src, dst, 0x16);
            if (data_021202b0->cb) {
                data_021202b0->cb(0);
            } else {
                data_021202b0->f1e2a0 = 1;
            }
        }
        break;
    case 13:
        if (st[0]) {
            if (data_021202b0->cb) {
                data_021202b0->cb(1);
            } else {
                data_021202b0->f1e2a0 = 1;
            }
        }
        break;
    case 20:
    case 0x17:
        if (st[0]) {
            if (data_021202b0->cb) {
                data_021202b0->cb(3);
            } else {
                data_021202b0->f1e2a0 = 1;
            }
        }
        break;
    case 0x1a:
    case 0x1d:
        if (st[0]) {
            if (data_021202b0->cb) {
                data_021202b0->cb(4);
            } else {
                data_021202b0->f1e2a0 = 1;
            }
        }
        break;
    case 12:
        if (st[0]) {
            if (data_021202b0->cb) {
                data_021202b0->cb(2);
            } else {
                data_021202b0->f1e2a0 = 1;
            }
        }
        break;
    case 0x22:
        func_0208e3c8(0, task);
        func_0208d650(&data_021202b0);
        break;
    }
}

#pragma thumb reset
