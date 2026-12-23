#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

typedef struct { u8 pad[8]; W41Sock *list; } UnkStruct_02129724;
extern UnkStruct_02129724 OSi_ThreadInfo;
BOOL check_socket(u8 *ip, u8 *tcp, W41Pcb *c);

W41Pcb *find_socket(u8 *ip, u8 *tcp) {
    W41Pcb *c;
    W41Sock *s;
    for (s = OSi_ThreadInfo.list; s != 0; s = s->next) {
        c = s->pcb;
        if (c != 0 && c->owner != 0 && check_socket(ip, tcp, c)) return c;
    }
    return 0;
}

#pragma thumb reset
