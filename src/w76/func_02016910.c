#include <nitro/types.h>

typedef struct { u32 v; } Hash_02016910;
typedef struct { u32 f0; u32 f4; void *f8; } Pool_02016910;
typedef struct { u8 pad[0x28]; void *f28; } Mgr_02016910;
typedef struct { u32 f0; u32 f4; } State_02016910;

extern void *data_021151ec;
extern void *data_021151e8;
extern Mgr_02016910 *data_027e018c;
extern void *data_02114f18;
extern void *data_027e0098;
extern u8 data_02104150[];
extern void *data_027e0188;
extern void *data_027e0060;
extern void *data_021145cc;
extern Pool_02016910 *data_021145c4;
extern void *data_02115168;
extern void *data_021151c4;
extern void *data_021145d4;
extern void *data_027e0064;
extern void *data_02118ba8;
extern void *data_027e0094;
extern void *data_021189c0;
extern void *data_02114d7c;
extern void *data_02114cec;
extern char data_02104154[];
extern char data_0210415c[];

void func_02005280(void);
void *func_02038328(u32 size);
void *func_0203c8f4(void *p);
void *func_02042b38(void *p);
void *func_02036e08(void *p, s32 a);
void func_02037110(void);
void *func_02038bb0(void *p);
void func_02038c4c(void);
void func_020d8578(void *p);
void *func_02043154(Mgr_02016910 *m);
void func_020417d4(void *a, void *b);
BOOL func_02042ed4(Mgr_02016910 *m);
void func_02042f38(Mgr_02016910 *m);
void *func_02042f34(Mgr_02016910 *m);
void func_020405a4(void *a, s32 b);
void *func_02043074(Mgr_02016910 *m);
void func_020d8488(void *p);
void func_02041254(s32 a);
void func_020435c4(void *p, s32 a);
void func_020cac10(void *p);
void *func_02039a48(void *p);
void *func_0200f130(void *p);
void func_0202fdf4(void);
void *func_020057f0(void *p);
void *func_020ea474(u32 a, s32 b, s32 c, void *d, s32 e);
void func_020170e4(void);
void *func_0203b0ac(void *p);
void *func_0203c278(void *p);
void func_02039b7c(void *a, void *b, s32 c);
void *func_02005f88(void *p, void *arg);
void *func_020159d0(void *p, void *arg);
void func_02015e34(void);
void *func_0205ea18(void *p);
void *func_02033e9c(void *p);
void *func_0201fc08(void *p);
void *func_02018638(void *p);
u32 func_0203b000(Hash_02016910 *h, const char *s);
void func_02005810(void *a, Hash_02016910 h, const char *s);

#pragma thumb on

static inline BOOL IsMode2_02016910(void) {
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void func_02016910(void *arg) {
    void *p;
    Pool_02016910 *pool;
    u32 tmp;
    Hash_02016910 h;

    func_02005280();
    p = func_02038328(1);
    if (p != NULL) p = func_0203c8f4(p);
    data_021151ec = p;
    data_021151e8 = func_02038328(1);
    p = func_02038328(0x40);
    if (p != NULL) p = func_02042b38(p);
    data_027e018c = p;
    p = func_02038328(0x54);
    if (p != NULL) p = func_02036e08(p, 1);
    data_02114f18 = p;
    func_02037110();
    p = func_02038328(0x34);
    if (p != NULL) p = func_02038bb0(p);
    data_027e0098 = p;
    func_02038c4c();
    if (IsMode2_02016910()) {
        u8 buf[0x50];
        u32 limit;
        func_020d8578(&tmp);
        func_020417d4(func_02043154(data_027e018c), buf);
        if (func_02042ed4(data_027e018c)) {
            func_02042f38(data_027e018c);
            func_020405a4(func_02042f34(data_027e018c), 0);
        }
        limit = *(vu32 *)0x02fffc3c + 0x4b0;
        while (((State_02016910 *)func_02042f34(data_027e018c))->f4 != 5) {
            func_020d8488(func_02043074(data_027e018c));
            if (*(vu32 *)0x02fffc3c > limit) {
                func_02041254(0);
            }
        }
        if (data_027e018c->f28 != NULL) {
            func_020435c4(data_027e018c->f28, 1);
        }
        func_020cac10(data_02104150);
    }
    p = func_02038328(0x20f4);
    if (p != NULL) p = func_02039a48(p);
    data_027e0188 = p;
    p = func_02038328(0x650);
    if (p != NULL) p = func_0200f130(p);
    data_027e0060 = p;
    func_0202fdf4();
    p = func_02038328(0x404);
    if (p != NULL) p = func_020057f0(p);
    data_021145cc = p;
    pool = func_02038328(0xc);
    if (pool != NULL) {
        pool->f0 = 0;
        pool->f4 = 0x200;
        pool->f8 = func_020ea474(pool->f4, 8, 0, func_020170e4, 0);
    }
    data_021145c4 = pool;
    p = func_02038328(0x24);
    if (p != NULL) p = func_0203b0ac(p);
    data_02115168 = p;
    p = func_02038328(0x24);
    if (p != NULL) p = func_0203c278(p);
    data_021151c4 = p;
    func_02039b7c(data_027e0188, p, 3);
    p = func_02038328(0x34c);
    if (p != NULL) p = func_02005f88(p, arg);
    data_021145d4 = p;
    p = func_02038328(0x1490);
    if (p != NULL) p = func_020159d0(p, arg);
    data_027e0064 = p;
    func_02015e34();
    p = func_02038328(0x8158);
    if (p != NULL) p = func_0205ea18(p);
    data_02118ba8 = p;
    p = func_02038328(0x24);
    if (p != NULL) p = func_02033e9c(p);
    data_027e0094 = p;
    data_021189c0 = func_02038328(1);
    p = func_02038328(0x368);
    if (p != NULL) p = func_0201fc08(p);
    data_02114d7c = p;
    p = func_02038328(0x14);
    if (p != NULL) p = func_02018638(p);
    data_02114cec = p;
    h.v = func_0203b000(&h, data_02104154);
    func_02005810(data_021145cc, h, data_0210415c);
}

#pragma thumb reset
