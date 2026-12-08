#ifndef W41_SSL_H
#define W41_SSL_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W41Ssl {
    u8 master[0x30];            /* 0x000 */
    u8 has_sess;                /* 0x030 */
    u8 resumed;                 /* 0x031 */
    u16 cipher;                 /* 0x032 */
    u8 pad34[0x20];
    u8 srand[0x20];             /* 0x054 */
    u8 sessid[0x20];            /* 0x074 */
    u8 pad94[0x348 - 0x94];
    u8 sha[0x3fc - 0x348];      /* 0x348 */
    u8 md5[0x455 - 0x3fc];      /* 0x3fc */
    u8 state;                   /* 0x455 */
    u8 pad456[2];
    s32 certtype;               /* 0x458 */
    s32 certidx;                /* 0x45c */
    u8 *certstart;              /* 0x460 */
    u8 *certend;                /* 0x464 */
    u8 digest[0x14];            /* 0x468 */
    u32 digestlen;              /* 0x47c */
    u8 pad480[0x5af - 0x480];
    u8 noverify;                /* 0x5af */
    char name[0x814 - 0x5b0];   /* 0x5b0 */
    void **arr;                 /* 0x814 */
    s32 n;                      /* 0x818 */
} W41Ssl;

#ifdef __cplusplus
}
#endif
#endif
