#include <nitro/types.h>
#include <w55/wlhost.h>

#pragma thumb on

typedef struct {
    u32 pad : 12;
    u32 mask : 4;
    u32 size : 16;
} UnkMsg_020483ac;

typedef struct {
    u8 pad0[2];
    u16 err;
    u16 type;
    u16 port;
    u8 pad8[4];
    UnkMsg_020483ac *data;
    u16 size;
    u16 aid;
} UnkEvent_020483ac;

void func_02047ff8(void);
void func_020d74f4(void *p, u32 n);
void *func_02043720(void *heap, u32 size);
void func_02043748(void *heap, void *ptr);
void func_020d5208(const void *src, void *dst, u32 n);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
u32 func_020df19c(void (*cb)(void), s32 a, void *buf, u16 size, u16 mask, u16 port, u16 flag);
void func_02042374(u32 h, UnkMsg_020483ac *m, u32 size);

void func_020483ac(UnkStruct_wlhost *p, UnkEvent_020483ac *ev) {
    if (ev->err == 0 && ev->type == 0x15) {
        UnkMsg_020483ac *m;
        func_020d74f4(ev->data, ev->size);
        m = ev->data;
        if (m->mask != 1) {
            u16 dst = m->mask & ~1 & ~(1 << ev->aid);
            if (dst) {
                void *buf = func_02043720(p->sub, ev->size);
                u32 r;
                func_020d5208(ev->data, buf, ev->size);
                if (ev->port == 4) {
                    u32 en = func_020d83fc();
                    p->f31b8++;
                    func_020d8410(en);
                }
                r = func_020df19c(func_02047ff8, 0, buf, ev->size, dst, ev->port, 0);
                if (r != 2) {
                    func_02043748(p->sub, buf);
                    LatchHostError(p, r);
                    if (ev->port == 4) {
                        u32 en = func_020d83fc();
                        p->f31b8--;
                        func_020d8410(en);
                    }
                }
            }
        }
        if (m->mask & 1) {
            func_02042374(p->h, ev->data, ev->size);
        }
    }
}

#pragma thumb reset
