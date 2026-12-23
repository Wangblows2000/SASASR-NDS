#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

typedef struct { u8 pad[8]; W41Sock *list; } UnkStruct_02129724;
extern UnkStruct_02129724 OSi_ThreadInfo;

u16 CPS_SocGetEport(void) {
    BOOL used;
    W41Sock *s;
    W41Sock *list;
    W41Pcb *c;
    do {
        used = FALSE;
        wfailed.port++;
        if (wfailed.port < 0x400 || wfailed.port >= 5000) wfailed.port = 0x400;
        for (s = OSi_ThreadInfo.list; s != 0; s = s->next) {
            c = s->pcb;
            if (c != 0 && c->owner != 0 && c->lport == wfailed.port) {
                used = TRUE;
                break;
            }
        }
    } while (used);
    return wfailed.port;
}

#pragma thumb reset
