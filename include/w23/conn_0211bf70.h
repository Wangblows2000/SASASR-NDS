#ifndef W23_CONN_0211BF70_H
#define W23_CONN_0211BF70_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    s32 result;     /* 0x00 */
    u16 phase;      /* 0x04 */
    u16 pending;    /* 0x06 */
    u16 param8;     /* 0x08 */
    u16 parama;     /* 0x0a */
    u32 paramc;     /* 0x0c */
    u8 param10;     /* 0x10 */
    u8 busy;        /* 0x11 */
    u8 pad12[2];
    s32 step;       /* 0x14 */
    u8 name[0x20];  /* 0x18 */
    u8 key[0x20];   /* 0x38 */
    u32 arg58;      /* 0x58 */
    u16 arg5c;      /* 0x5c */
    u8 arg5e[2];    /* 0x5e */
} W23Conn;

typedef struct {
    u32 unk0;
    W23Conn *conn;  /* 0x04 */
} W23ConnHolder;

extern W23ConnHolder sInet_dwc_connectinet;

#ifdef __cplusplus
}
#endif

#endif
