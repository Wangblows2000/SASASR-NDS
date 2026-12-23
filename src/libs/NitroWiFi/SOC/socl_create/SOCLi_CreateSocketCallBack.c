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

void CPS_SocRegister(void *s);
void CPS_SocDup(void *p);
void CPS_SocUse(void);
void CPS_SocDatagramMode(void);
void CPS_SetUdpCallback(void *cb);
void SOCLi_UdpRecvCallback(void);

#pragma thumb on

s32 SOCLi_CreateSocketCallBack(UnkStruct_Msg *msg) {
    UnkStruct_Sock *s = msg->sock;
    u8 *ctx;

    CPS_SocRegister(s);
    ctx = s->ctx;
    switch (s->type) {
    case 0:
    case 4:
        CPS_SocDup(ctx + 0x20);
        CPS_SocUse();
        break;
    case 1:
        CPS_SocUse();
        CPS_SocDatagramMode();
        CPS_SetUdpCallback(SOCLi_UdpRecvCallback);
        break;
    case 2:
        CPS_SocDatagramMode();
        break;
    case 3:
        break;
    }
    s->flags = 1;
    return 0;
}

#pragma thumb reset
