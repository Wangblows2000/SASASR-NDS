#include <nitro/types.h>

typedef struct {
    u8 pad[0xa0];
    void *list0;
    u8 *ctx;
    u8 pad2[4];
    volatile s16 flags;
    u8 pad3;
    s8 type;
} UnkStruct_Sock;

typedef struct {
    void *func;
    UnkStruct_Sock *sock;
} UnkStruct_Msg;

void func_020d6cf4(void *p);
void func_020bb5b8(void);
void func_020bb5e0(void);
void func_020bb4a0(void);
void func_020bb400(void);
s32 func_020b7000(void *list, void *p);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020b8924(UnkStruct_Sock *s);
void func_020b8914(UnkStruct_Sock *s);

#pragma thumb on

static inline BOOL IsTcp(UnkStruct_Sock *s) {
    s8 t = s->type;
    BOOL r = TRUE;
    if (t != 0 && t != 4) {
        r = FALSE;
    }
    return r;
}

s32 func_020b8250(UnkStruct_Msg *msg) {
    UnkStruct_Sock *s = msg->sock;
    u32 e;

    if (IsTcp(s)) {
        func_020d6cf4(s->ctx + 0x20);
        func_020bb5b8();
        func_020bb5e0();
        func_020bb4a0();
    }
    func_020bb400();
    s->flags &= ~6;
    func_020b7000(s->type == 2 ? (void *)s->ctx : s->list0, NULL);
    e = func_020d83fc();
    func_020b8924(s);
    func_020b8914(s);
    func_020d8410(e);
    s->flags |= 0x20;
    return 0;
}

#pragma thumb reset
