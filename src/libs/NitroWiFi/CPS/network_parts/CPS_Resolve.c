// bss: 0x02121dd8-0x02121e68
#include <nitro/types.h>
#include "base.h"

typedef struct UnkLcg_020bc76c UnkLcg_020bc76c;

struct UnkLcg_020bc76c {
    u64 mul;
    u64 add;
};

#pragma thumb on

/*
 * The original file defines these network statics; CodeWarrior addresses them all from one
 * .bss base register, so they are defined here. It sorts them by size; the definition order
 * below gives the original addresses.
 */
u8 ip_conflict = 0;  /* abort */
u8 wfailed = 0;  /* link closed */
u16 mymss = 0;  /* MTU */
u16 eport = 0;  /* next port */
u16 ipid = 0;  /* IP id */
u16 sPingSeq_network = 0;
s32 scavenger_force_exit = 0;  /* quit */
u32 receiver_thread = 0;
u32 CPSMyIp = 0;  /* own ip */
u32 CPSDhcpServerIp = 0;  /* server */
s32 (*sAddressCheckCallback_network)(void) = 0;  /* check */
void (*CPSiFree)(void *p) = 0;  /* free */
u32 sDhcpRenewTime_network = 0;  /* renew */
u32 lease_time = 0;  /* lease */
void (*scavenger_callback)(void) = 0;  /* tick */
u32 offered_myip = 0;  /* offered ip */
u32 wlan_buflen = 0;  /* capture size */
u32 wlan_putpnt = 0;  /* write pos */
u32 dhcp_callback = 0;
u32 yield_wait = 0;
u8 *wlan_buf = 0;  /* capture buffer */
u32 CPSNetMask = 0;  /* netmask */
s32 (*link_is_on)(void) = 0;  /* poll */
u32 CPSGatewayIp = 0;  /* gateway */
s32 CPSNoIpReason = 0;  /* state */
u32 wlan_getpnt = 0;  /* read pos */
u32 CPSMode = 0;  /* flags */
void *(*CPSiAlloc)(u32 size) = 0;  /* alloc */
u32 sDhcpXid_network = 0;  /* xid */
u8 CPSMyMac[6] = {0};  /* MAC */
u32 CPSDnsIp[2] = {0};  /* DNS servers */
u64 CPSiRand32ctx = 0;  /* LCG state */
UnkLcg_020bc76c data_02121e58 = {0};  /* LCG constants */

BOOL rawip(u8 *s, u32 *out);
u8 *get_targetip(u32 ip);
u8 *inq_arpcache(u8 *e);
u8 *arprequest(u8 *e);
u32 resolve_sub(u8 *name, u32 server, u16 id);

/*
 * The original has one generator struct {x, mul, add} at CPSiRand32ctx. Other files name its second
 * part data_02121e58, so it is two objects here and each part is reached from the other one.
 */
#define LCG_X (((u64 *)&data_02121e58)[-1])
#define LCG_K (*(UnkLcg_020bc76c *)(&CPSiRand32ctx + 1))

static inline u32 Rand_020bc76c(u32 max) {
    LCG_X = LCG_K.mul * LCG_X + LCG_K.add;
    return (u32)(((LCG_X >> 32) * max) >> 32);
}

/* DNS lookup: numeric address first, then up to 3 rounds over both servers. */
u32 CPS_Resolve(u8 *name) {
    u32 ip;
    u16 id[2];
    u8 on[2];
    s32 retry;
    s32 i;
    u8 *e;

    ip = 0;
    retry = 0;
    id[0] = Rand_020bc76c(0x10000);
    id[1] = Rand_020bc76c(0x10000);
    if (rawip(name, &ip)) return ip;
    on[0] = 1;
    on[1] = 1;
    do {
        for (i = 0; i < 2; i++) {
            if (on[i]) {
                if (CPSDnsIp[i] == 0 || (e = get_targetip(CPSDnsIp[i])) == 0) {
                    on[i] = 0;
                    continue;
                }
                if (inq_arpcache(e) == 0 && arprequest(e) == 0) {
                    on[i] = 0;
                    continue;
                }
                ip = resolve_sub(name, CPSDnsIp[i], id[i]);
                if (ip != 0 && ip != (u32)-1) goto done;
                if (ip == (u32)-1) on[i] = 0;
            }
        }
    } while (++retry < 3);
done:
    if (ip == (u32)-1) ip = 0;
    return ip;
}

#pragma thumb reset
