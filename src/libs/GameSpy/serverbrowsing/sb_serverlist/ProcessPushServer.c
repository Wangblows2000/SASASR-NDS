#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020b49e8 UnkStruct_020b49e8;
typedef void (*Cb_020b49e8)(UnkStruct_020b49e8 *o, int ev, void *a, void *ud);
struct UnkStruct_020b49e8 {
    u8 pad0[0x488];
    Cb_020b49e8 cb;
    u8 pad48c[0x494 - 0x48c];
    void *ud;
};

void ParseServerIPPort(UnkStruct_020b49e8 *o, u8 *p, int n, u32 *a, u16 *b);
int SBServerListFindServerByIP(UnkStruct_020b49e8 *o, u32 a, u16 b);
void *SBAllocServer(UnkStruct_020b49e8 *o, u32 a, u16 b);
BOOL SBIsNullServer(void *e);
void *SBServerListNth(UnkStruct_020b49e8 *o, int idx);
int ParseServer(UnkStruct_020b49e8 *o, void *e, u8 *p, int n, int z);
void SBServerListAppendServer(UnkStruct_020b49e8 *o, void *e);

int ProcessPushServer(UnkStruct_020b49e8 *o, u8 *p, int n) {
    u32 a;
    u16 b;
    void *e;
    int idx;
    if (n < 5) {
        return 4;
    }
    ParseServerIPPort(o, p, n, &a, &b);
    idx = SBServerListFindServerByIP(o, a, b);
    if (idx == -1) {
        e = SBAllocServer(o, a, b);
        if (SBIsNullServer(e)) {
            return 5;
        }
    } else {
        e = SBServerListNth(o, idx);
    }
    if (ParseServer(o, e, p, n, 0) < 0) {
        return 4;
    }
    if (idx == -1) {
        SBServerListAppendServer(o, e);
    }
    o->cb(o, 1, e, o->ud);
    return 0;
}

#pragma thumb reset
