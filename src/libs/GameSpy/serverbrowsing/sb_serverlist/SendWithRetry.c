#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x80];
    s32 len;
    u8 pad84[0x6b4 - 0x84];
    void *conn;
} UnkStruct_020b3c38;

int send(void *c, void *a, int b, int d);
void SBServerListDisconnect(UnkStruct_020b3c38 *o);
int SBServerListConnectAndQuery(UnkStruct_020b3c38 *o, int a, int b, int c, int d);
void ErrorDisconnect(UnkStruct_020b3c38 *o);

int SendWithRetry(UnkStruct_020b3c38 *o, void *a, int b) {
    int res;
    int r;
    int tries = 1;
    do {
        tries--;
        r = send(o->conn, a, b, 0);
        if (r > 0 || tries < 0 || o->len > 0) {
            break;
        }
        SBServerListDisconnect(o);
        res = SBServerListConnectAndQuery(o, 0, 0, 2, 0);
        if (res != 0) {
            ErrorDisconnect(o);
            return res;
        }
    } while (tries >= 0);
    if (r <= 0) {
        return 3;
    }
    return 0;
}

#pragma thumb reset
