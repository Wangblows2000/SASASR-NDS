#include <nitro/types.h>
#pragma thumb on
typedef struct {
    u16 f0;
    u8 pad2[0x56];
    u16 f58;
    u8 pad5a[0x16];
} UnkSub_0204a7d4;
typedef struct {
    u32 f0;
    u8 f4;
    u8 f5;
    u8 pad6[2];
    UnkSub_0204a7d4 sub;
} UnkEnt_0204a7d4;
typedef struct {
    u32 n;
    UnkEnt_0204a7d4 ents[16];
} UnkStruct_0204a7d4;
extern void *data_027e018c;
s32 NetManager_GetLinkType(void *);
void *NetManager_GetClientLink(void *);
s32 NetLink_GetState(void *);
BOOL WirelessClientLink_GetFirstHost(void *, u32 *, UnkSub_0204a7d4 *, u32 *, u8 *, u8 *);
BOOL WirelessClientLink_GetNextHost(void *, u32 *, UnkSub_0204a7d4 *, u32 *, u8 *, u8 *);
void FrontEnd_UpdateHostList(UnkStruct_0204a7d4 *o) {
    u32 a;
    u8 b;
    UnkEnt_0204a7d4 *e;
    UnkSub_0204a7d4 *s;
    void *n;
    if (NetManager_GetLinkType(data_027e018c) == 2) {
        n = NetManager_GetClientLink(data_027e018c);
        if (n != NULL && NetLink_GetState(n) == 2) {
            o->n = 0;
            e = o->ents;
            s = &e->sub;
            e->f0 = 0;
            if (WirelessClientLink_GetFirstHost(NetManager_GetClientLink(data_027e018c), &a, s, &e->f0, &e->f5, &b)) {
                do {
                    if (s->f0 != 0 && e->f0 != 0 && b == 0 && e->f5 == 0 && !(s->f58 & 1)) {
                        o->n++;
                        e++;
                        s = &e->sub;
                        e->f0 = 0;
                        e->sub.f0 = 0;
                    }
                } while (WirelessClientLink_GetNextHost(NetManager_GetClientLink(data_027e018c), &a, s, &e->f0, &e->f5, &b) && o->n < 16);
            }
        }
    }
}
#pragma thumb reset
