#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

typedef struct { u8 pad[8]; W41Sock *list; } UnkStruct_02129724;
extern UnkStruct_02129724 data_02129724;

u16 func_020bb360(void) {
    BOOL used;
    W41Sock *s;
    W41Sock *list;
    W41Pcb *c;
    do {
        used = FALSE;
        data_02121dd8.port++;
        if (data_02121dd8.port < 0x400 || data_02121dd8.port >= 5000) data_02121dd8.port = 0x400;
        for (s = data_02129724.list; s != 0; s = s->next) {
            c = s->pcb;
            if (c != 0 && c->owner != 0 && c->lport == data_02121dd8.port) {
                used = TRUE;
                break;
            }
        }
    } while (used);
    return data_02121dd8.port;
}

#pragma thumb reset
