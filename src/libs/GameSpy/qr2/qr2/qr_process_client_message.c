#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[6];
} UnkMagic_020b15c8;

typedef struct {
    u8 b[4];
} UnkB4_020b15c8;

typedef struct {
    u8 pad0[0xa0];
    void (*fa0)(u32, void *);
    void (*fa4)(u8 *, s32, void *);
    u8 pada8[0x64];
    void *f10c;
} UnkStruct_020b15c8;

extern UnkMagic_020b15c8 kNatNegMagic_qr2;
extern char data_02112d50[];

void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);

static inline BOOL match6(u8 *a, u8 *b) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (a[i] != b[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

#define HTONL(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

void qr_process_client_message(UnkStruct_020b15c8 *c, u8 *buf, s32 len) {
    UnkMagic_020b15c8 magic = kNatNegMagic_qr2;
    u32 v;
    BOOL ok = TRUE;
    u8 *m = magic.b;
    s32 i;

    gsDebugFormat(3, 4, 8, data_02112d50);
    if (len >= 10) {
        for (i = 0; i < 6; i++) {
            if (m[i] != buf[i]) {
                ok = FALSE;
                break;
            }
        }
    } else {
        ok = FALSE;
    }
    if (ok) {
        {
            u8 *d = (u8 *)&v;
            d[0] = buf[6];
            d[1] = buf[7];
            d[2] = buf[8];
            d[3] = buf[9];
        }
        if (c->fa0 != NULL) {
            c->fa0(HTONL(v), c->f10c);
        }
    } else {
        if (c->fa4 != NULL) {
            c->fa4(buf, len, c->f10c);
        }
    }
}

#pragma thumb reset
