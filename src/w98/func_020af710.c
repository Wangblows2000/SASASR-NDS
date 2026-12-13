#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 privIp;     /* 0x0 */
    u16 privPort;   /* 0x4 */
    u8 pad6[2];
    u32 pubIp;      /* 0x8 */
    u16 pubPort;    /* 0xc */
    u8 padE[2];
} Probe_020af710;

typedef struct {
    u8 pad0[0x80];
    s32 portOpen;               /* 0x80 */
    s32 ipOpen;                 /* 0x84 */
    s32 promiscuity;            /* 0x88 */
    s32 natType;                /* 0x8c */
    s32 mapping;                /* 0x90 */
    Probe_020af710 probes[4];   /* 0x94 */
    s32 fd4;                    /* 0xd4 */
} Neg_020af710;

int func_020e07c0(int x);

BOOL func_020af710(Neg_020af710 *n) {
    s32 ipOpen;
    s32 portOpen;

    n->natType = 6;
    n->promiscuity = 4;
    n->fd4 = 1;
    if (n->probes[0].pubIp == 0 || n->probes[1].pubIp == 0 || n->probes[2].pubIp == 0)
        return FALSE;
    ipOpen = n->ipOpen;
    if (ipOpen == 0 && n->portOpen == 0 && n->probes[0].pubIp == n->probes[0].privIp) {
        n->natType = 0;
    } else if (n->probes[0].pubIp == n->probes[0].privIp) {
        n->natType = 1;
    } else {
        portOpen = n->portOpen;
        if (portOpen == 0 && ipOpen == 0 &&
            func_020e07c0(n->probes[2].pubPort - n->probes[1].pubPort) >= 1) {
            n->natType = 5;
            n->promiscuity = 0;
        } else if (portOpen != 0 && ipOpen == 0 &&
                   func_020e07c0(n->probes[2].pubPort - n->probes[1].pubPort) >= 1) {
            n->natType = 5;
            n->promiscuity = 2;
        } else if (portOpen == 0 && ipOpen != 0 &&
                   func_020e07c0(n->probes[2].pubPort - n->probes[1].pubPort) >= 1) {
            n->natType = 5;
            n->promiscuity = 3;
        } else if (portOpen != 0 && ipOpen != 0 &&
                   func_020e07c0(n->probes[2].pubPort - n->probes[1].pubPort) >= 1) {
            n->natType = 5;
            n->promiscuity = 1;
        } else if (ipOpen != 0) {
            n->natType = 4;
        } else if (portOpen != 0 && ipOpen == 0) {
            n->natType = 3;
        } else if (portOpen == 0 && ipOpen == 0) {
            n->natType = 2;
        } else {
            n->natType = 6;
        }
    }
    if (n->probes[0].pubPort == n->probes[0].privPort &&
        n->probes[1].pubPort == n->probes[1].privPort &&
        n->probes[2].pubPort == n->probes[2].privPort)
        n->mapping = 1;
    else if (n->probes[0].pubPort == n->probes[1].pubPort &&
             n->probes[1].pubPort == n->probes[2].pubPort)
        n->mapping = 2;
    else if (n->probes[0].pubPort == n->probes[0].privPort &&
             n->probes[2].pubPort - n->probes[1].pubPort == 1)
        n->mapping = 4;
    else if (n->probes[2].pubPort - n->probes[1].pubPort == 1)
        n->mapping = 3;
    else
        n->mapping = 0;
    if (n->probes[3].pubPort != 0 && n->probes[0].pubPort != n->probes[3].pubPort)
        n->fd4 = 0;
    return TRUE;
}

#pragma thumb reset
