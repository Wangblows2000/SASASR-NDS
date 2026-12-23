// bss: 0x02121dd8-0x02121e68
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 mul;
    u64 add;
} UnkLcg_020bc76c;

/*
 * The original file defines these network statics; CodeWarrior addresses them all from one
 * .bss base register, so they are defined here. It sorts them by size; the definition order
 * below gives the original addresses.
 */
u8 data_02121dd9 = 0;  /* abort */
u8 data_02121dd8 = 0;  /* link closed */
u16 data_02121ddc = 0;  /* MTU */
u16 data_02121dde = 0;  /* next port */
u16 data_02121dda = 0;  /* IP id */
u16 data_02121de0 = 0;
s32 data_02121e30 = 0;  /* quit */
u32 data_02121e2c = 0;
u32 data_02121e28 = 0;  /* own ip */
u32 data_02121df4 = 0;  /* server */
s32 (*data_02121e20)(void) = 0;  /* check */
void (*data_02121e1c)(void *p) = 0;  /* free */
u32 data_02121e18 = 0;  /* renew */
u32 data_02121e14 = 0;  /* lease */
void (*data_02121e0c)(void) = 0;  /* tick */
u32 data_02121e10 = 0;  /* offered ip */
u32 data_02121e34 = 0;  /* capture size */
u32 data_02121e38 = 0;  /* write pos */
u32 data_02121e00 = 0;
u32 data_02121dfc = 0;
u8 *data_02121df8 = 0;  /* capture buffer */
u32 data_02121de8 = 0;  /* netmask */
s32 (*data_02121df0)(void) = 0;  /* poll */
u32 data_02121e04 = 0;  /* gateway */
s32 data_02121e24 = 0;  /* state */
u32 data_02121e3c = 0;  /* read pos */
u32 data_02121de4 = 0;  /* flags */
void *(*data_02121dec)(u32 size) = 0;  /* alloc */
u32 data_02121e08 = 0;  /* xid */
u8 data_02121e40[6] = {0};  /* MAC */
u32 data_02121e48[2] = {0};  /* DNS servers */
u64 data_02121e50 = 0;  /* LCG state */
UnkLcg_020bc76c data_02121e58 = {0};  /* LCG constants */

BOOL func_020bc6d4(u8 *s, u32 *out);
u8 *func_020b93e0(u32 ip);
u8 *func_020b96c8(u8 *e);
u8 *func_020b97f0(u8 *e);
u32 func_020bc72c(u8 *name, u32 server, u16 id);

/*
 * The original has one generator struct {x, mul, add} at data_02121e50. Other files name its second
 * part data_02121e58, so it is two objects here and each part is reached from the other one.
 */
#define LCG_X (((u64 *)&data_02121e58)[-1])
#define LCG_K (*(UnkLcg_020bc76c *)(&data_02121e50 + 1))

static inline u32 Rand_020bc76c(u32 max) {
    LCG_X = LCG_K.mul * LCG_X + LCG_K.add;
    return (u32)(((LCG_X >> 32) * max) >> 32);
}

/* DNS lookup: numeric address first, then up to 3 rounds over both servers. */
u32 func_020bc76c(u8 *name) {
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
    if (func_020bc6d4(name, &ip)) return ip;
    on[0] = 1;
    on[1] = 1;
    do {
        for (i = 0; i < 2; i++) {
            if (on[i]) {
                if (data_02121e48[i] == 0 || (e = func_020b93e0(data_02121e48[i])) == 0) {
                    on[i] = 0;
                    continue;
                }
                if (func_020b96c8(e) == 0 && func_020b97f0(e) == 0) {
                    on[i] = 0;
                    continue;
                }
                ip = func_020bc72c(name, data_02121e48[i], id[i]);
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
