#ifndef LIBS_MSL_COMMON_SCANF_H
#define LIBS_MSL_COMMON_SCANF_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkSpec_020e2b68 UnkSpec_020e2b68;
typedef struct UnkSrc_020e3634 UnkSrc_020e3634;

struct UnkSrc_020e3634 {
    const u8 *p;
    s32 eof;
};

typedef int (*UnkReadFn_020e2e74)(void *ctx, int ch, int op);

struct UnkSpec_020e2b68 {
    u8 skip;     /* 0x0 */
    u8 hasWidth; /* 0x1 */
    u8 len;      /* 0x2 */
    u8 conv;     /* 0x3 */
    int width;   /* 0x4 */
    u8 set[32];  /* 0x8 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern const UnkSpec_020e2b68 data_02102f5c;

const u8 *parse_format_scanf(const u8 *s, UnkSpec_020e2b68 *out);
s32 __sformatter(UnkReadFn_020e2e74 rd, void *ctx, const u8 *fmt, char *ap, u32 secure);
int __StringRead(UnkSrc_020e3634 *src, int c, int action);
s32 vsscanf(const u8 *s, const char *fmt, char *ap);
int sscanf(char *buf, const char *fmt, ...);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_SCANF_H */
