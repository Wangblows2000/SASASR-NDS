#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x80];
    s32 len;
    u8 pad84[0x6b4 - 0x84];
    void *conn;
} UnkStruct_020b3c38;

int func_0209bdc8(void *c, void *a, int b, int d);
void func_020b3ed0(UnkStruct_020b3c38 *o);
int func_020b3cac(UnkStruct_020b3c38 *o, int a, int b, int c, int d);
void func_020b3944(UnkStruct_020b3c38 *o);

int func_020b3c38(UnkStruct_020b3c38 *o, void *a, int b) {
    int res;
    int r;
    int tries = 1;
    do {
        tries--;
        r = func_0209bdc8(o->conn, a, b, 0);
        if (r > 0 || tries < 0 || o->len > 0) {
            break;
        }
        func_020b3ed0(o);
        res = func_020b3cac(o, 0, 0, 2, 0);
        if (res != 0) {
            func_020b3944(o);
            return res;
        }
    } while (tries >= 0);
    if (r <= 0) {
        return 3;
    }
    return 0;
}

#pragma thumb reset
