#ifndef W41_DNS_H
#define W41_DNS_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W41DnsQuery {
    u8 data[0x30];  /* 0x00 */
    u8 found;       /* 0x30 */
    u8 pad31[0x43];
    char name[0x20]; /* 0x74 */
} W41DnsQuery;

typedef struct W41DnsEntry {
    char name[0x20]; /* 0x00 */
    u8 data[0x30];   /* 0x20 */
    u32 time;        /* 0x50 */
    u32 ip;          /* 0x54 */
    u16 port;        /* 0x58 */
    u8 valid;        /* 0x5a */
    u8 pad5b;
} W41DnsEntry;

extern W41DnsEntry data_02123fbc[4];
void func_020d5208(const void *a, void *b, u32 n);

#ifdef __cplusplus
}
#endif
#endif
