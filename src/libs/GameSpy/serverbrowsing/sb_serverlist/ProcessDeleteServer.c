#include <nitro/types.h>

#pragma thumb on

int SBServerListFindServerByIP(void *o, u32 a, u16 b);
void SBServerListRemoveAt(void *o, int idx);

int ProcessDeleteServer(void *o, u8 *p, int n) {
    u32 a;
    u16 b;
    u8 *d;
    if (n < 6) {
        return 4;
    }
    d = (u8 *)&a;
    d[0] = p[0];
    d[1] = p[1];
    d[2] = p[2];
    d[3] = p[3];
    d = (u8 *)&b;
    d[0] = p[4];
    d[1] = p[5];
    {
        int idx = SBServerListFindServerByIP(o, a, b);
        if (idx == -1) {
            return 0;
        }
        SBServerListRemoveAt(o, idx);
    }
    return 0;
}

#pragma thumb reset
