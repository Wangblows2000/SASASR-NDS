#ifndef W33_SOCK_H
#define W33_SOCK_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* generic 8-byte socket address (byte aligned) */
typedef struct W33SockAddr {
    u8 len;
    u8 family;
    u8 data[6];
} W33SockAddr;

typedef struct W33SockAddrIn {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} W33SockAddrIn;

s32 func_0209bcf0(s32 ret, s32 err);

#ifdef __cplusplus
}
#endif
#endif
