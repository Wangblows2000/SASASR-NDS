#include <nitro/types.h>

typedef struct {
    u8 pad[0x10];
    u32 f10;
    u8 pad14[8];
    u32 f1c;
    u8 pad20[0xc];
    u32 f2c;
    u8 pad30[0x14];
    void (*free)(void *p);
    u32 f48;
    u32 f4c;
    u32 f50;
    u8 pad54[0x1c];
    u32 f70;
    u32 f74;
} UnkStruct_02121dd8;

typedef struct {
    void *thread;
    u32 waiting;
    u8 state;
} UnkStruct_Tcb;

typedef struct UnkStruct_Sock {
    u8 pad[0x68];
    struct UnkStruct_Sock *next;
    u8 pad2[0x38];
    UnkStruct_Tcb *tcb;
} UnkStruct_Sock;

typedef struct {
    u8 pad[8];
    UnkStruct_Sock *list;
} UnkStruct_02129724;

typedef struct {
    u8 pad[4];
    u16 used;
    u8 pad2[0x2e];
    void *buf;
} UnkStruct_021225d0;

extern UnkStruct_02121dd8 data_02121dd8;
extern u8 data_02121ef0[0x60];
extern UnkStruct_02129724 data_02129724;
extern UnkStruct_021225d0 data_021225d0[8];
void func_020d5174(void *dst, s32 v, u32 n);
void func_020d6da8(void *thread);
void func_020becb0(void);

#pragma thumb on

void func_020b8f88(u32 a) {
    BOOL wasUp = TRUE;
    UnkStruct_Sock *s;
    s32 i;

    if (data_02121dd8.f50 == 0) {
        wasUp = FALSE;
    }
    data_02121dd8.f4c = a;
    data_02121dd8.f50 = 0;
    data_02121dd8.f10 = 0;
    data_02121dd8.f2c = 0;
    data_02121dd8.f70 = 0;
    data_02121dd8.f74 = 0;
    data_02121dd8.f1c = 0;
    if (wasUp) {
        func_020d5174(data_02121ef0, 0, 0x60);
        for (s = data_02129724.list; s != NULL; s = s->next) {
            UnkStruct_Tcb *tcb = s->tcb;
            if (tcb != NULL && tcb->thread != NULL) {
                if (tcb->state != 10 && tcb->state != 11) {
                    tcb->state = 0;
                }
                if (tcb->waiting != 0) {
                    tcb->waiting = 0;
                    func_020d6da8(tcb->thread);
                }
            }
        }
        for (i = 0; i < 8; i++) {
            if (data_021225d0[i].used != 0) {
                data_02121dd8.free(data_021225d0[i].buf);
                data_021225d0[i].used = 0;
            }
        }
        func_020becb0();
    }
}

#pragma thumb reset
