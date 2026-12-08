#include <nitro/types.h>

typedef struct {
    u8 pad[0xa4];
    u8 *ctx;
    u8 pad2[4];
    s16 flags;
    u8 pad3;
    s8 type;
} UnkStruct_Sock;

typedef struct {
    void *func;
    UnkStruct_Sock *sock;
} UnkStruct_Msg;

void func_020bb3f0(void *s);
void func_020bb4b8(void *p);
void func_020bb46c(void);
void func_020bb410(void);
void func_020bb4cc(void *cb);
void func_020b7b18(void);

#pragma thumb on

s32 func_020b718c(UnkStruct_Msg *msg) {
    UnkStruct_Sock *s = msg->sock;
    u8 *ctx;

    func_020bb3f0(s);
    ctx = s->ctx;
    switch (s->type) {
    case 0:
    case 4:
        func_020bb4b8(ctx + 0x20);
        func_020bb46c();
        break;
    case 1:
        func_020bb46c();
        func_020bb410();
        func_020bb4cc(func_020b7b18);
        break;
    case 2:
        func_020bb410();
        break;
    case 3:
        break;
    }
    s->flags = 1;
    return 0;
}

#pragma thumb reset
