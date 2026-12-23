#ifndef W24_BUF_H
#define W24_BUF_H
/* Growable text buffer embedded at +0x1a34/+0x1a44 of the module context
 * (grown by DWCi_Http_GrowBuffer). */
#include <nitro/types.h>

typedef struct {
    char *base;
    char *cur;
    char *end;
    u32 fc;
} W24Buf;

#endif
