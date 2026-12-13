// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w55/wlhost.h>

struct HostV_020480c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

typedef struct {
    u8 pad0[2];
    u16 err;
    u8 pad4[4];
    u16 type;
    u8 fa[6];
    u16 f10;
} UnkEvent_020480c0;

typedef struct {
    u32 lo : 8;
    u32 mid : 8;
    u32 size : 16;
    u16 f4;
} UnkMsg_020480c0;

extern "C" {

s32 func_020de764(void);
s32 func_020de71c(void);
void func_020d86f4(void);
void func_020df0e8(void (*cb)(void), u32 a, u16 an, u32 b, u16 bn, u32 c);
s32 func_02040e18(u32 h, u8 *mac);
void func_020deea4(u32 a, u16 aid);
void func_02041fb8(u32 h, u8 aid);
void func_02042138(u32 h, u8 aid);
u32 func_02041fa4(u32 h);
u32 func_02041f9c(u32 h);
void *func_02043720(void *heap, u32 size);
void func_02043748(void *heap, void *ptr);
u32 func_020df19c(void (*cb)(void), s32 a, void *buf, u16 size, u16 mask, u16 port, u16 flag);
void func_020482cc(void);
void func_02047ff8(void);
void func_020480c0(UnkStruct_wlhost *p, UnkEvent_020480c0 *ev);

}

#pragma thumb on

void func_020480c0(UnkStruct_wlhost *p, UnkEvent_020480c0 *ev) {
    u32 err = ev->err;
    BOOL send;

    if (err == 0 && ev->type == 2) {
        return;
    }
    LatchHostError(p, err);
    send = FALSE;
    switch (ev->type) {
    case 0: {
        s32 a;
        s32 b;
        p->f31d0 = 1;
        p->f31d2 = 1;
        a = func_020de764();
        b = func_020de71c();
        if (a >= 0x400) {
            func_020d86f4();
        }
        if (b >= 0x400) {
            func_020d86f4();
        }
        func_020df0e8(func_020482cc, p->f31bc, a, p->f31c0, b, 1);
        break;
    }
    case 2:
        break;
    case 7:
        if (p->f31dc != 0 && func_02040e18(p->f31dc, ev->fa) == 0) {
            func_020deea4(send, ev->f10);
        } else {
            p->f31d0 = 1;
            send = TRUE;
            func_02041fb8(p->h, ev->f10);
        }
        break;
    case 9:
        p->f31d0 = 1;
        func_02042138(p->h, ev->f10);
        if (func_02041fa4(p->h) == 0 && p->f31d7 != 0) {
            ((HostV_020480c0 *)p)->v4();
        }
        send = TRUE;
        break;
    case 0x1a:
        p->f31d0 = 1;
        send = TRUE;
        func_02042138(p->h, ev->f10);
        break;
    }
    if (send) {
        u16 x = func_02041f9c(p->h);
        u16 n = func_02041fa4(p->h);
        if (n != 0) {
            UnkMsg_020480c0 *m = (UnkMsg_020480c0 *)func_02043720(p->sub, 8);
            u32 r;
            m->size = 8;
            m->lo = 0x39;
            m->f4 = x;
            r = func_020df19c(func_02047ff8, 0, m, 8, n, 12, 1);
            if (r != 2) {
                func_02043748(p->sub, m);
                LatchHostError(p, r);
            }
        }
    }
}

#pragma thumb reset
