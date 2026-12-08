#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

typedef struct { u8 pad[8]; W41Sock *list; } UnkStruct_02129724;
extern UnkStruct_02129724 data_02129724;
extern u8 data_02121e68[];
s32 func_020d83fc(void);
void func_020d8410(s32 e);
u32 func_020d7dd8(void);
void func_020ba5bc(W41Pcb *c, s32 mode);
void func_020d8054(void *alarm);
void func_020d7fc0(void *alarm, u64 tick, void (*h)(void *), void *arg);
void func_020bbf44(void *arg);

void func_020bbe74(void) {
    u32 min = (u32)-1;
    s32 en = func_020d83fc();
    u32 now = func_020d7dd8();
    W41Sock *s;
    W41Pcb *c;
    u32 el;
    for (s = data_02129724.list; s != 0; s = s->next) {
        c = s->pcb;
        if (c != 0 && c->owner != 0 && c->type == 4 && c->retry != 0) {
            el = now - c->time;
            if (el >= 0x1991b) {
                func_020ba5bc(c, 1);
            } else if ((u64)0x1991b - el < min) {
                min = 0x1991b - el;
            }
        }
    }
    if (min != (u32)-1) {
        func_020d8054(data_02121e68);
        func_020d7fc0(data_02121e68, min, func_020bbf44, 0);
    }
    func_020d8410(en);
}

#pragma thumb reset
