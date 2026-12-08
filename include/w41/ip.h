#ifndef W41_IP_H
#define W41_IP_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

#define W41_SWAP16(x) ((u16)(((x) >> 8) | ((x) << 8)))
#define W41_IPADDR(p, off) (((u32)W41_SWAP16(*(u16 *)((u8 *)(p) + (off))) << 16) | W41_SWAP16(*(u16 *)((u8 *)(p) + (off) + 2)))

typedef struct {
    u8 closed;         /* 0x00 */
    u8 abort;          /* 0x01 */
    u8 pad2[2];
    u16 mtu;           /* 0x04 */
    u16 port;          /* 0x06 */
    u16 seq;           /* 0x08 */
    u8 pada[0xe];
    s32 (*poll)(void); /* 0x18 */
    u32 server;        /* 0x1c */
    u8 pad20[0x10];
    u32 xid;           /* 0x30 */
    u32 f34;           /* 0x34 */
    u32 reqip;         /* 0x38 */
    u32 lease;         /* 0x3c */
    u32 renew;         /* 0x40 */
    u8 pad44[0xc];
    u32 ip;            /* 0x50 */
    u8 pad54[0x24];
    u64 seed;          /* 0x78 */
} UnkStruct_02121dd8;
extern UnkStruct_02121dd8 data_02121dd8;
extern u8 data_02121e40[];
typedef struct { u64 mul; u64 add; } UnkStruct_02121e58;
extern UnkStruct_02121e58 data_02121e58;
void func_020d5368(const void *src, void *dst, u32 n); /* MI_CpuCopy8 */

#ifdef __cplusplus
}
#endif
#endif
