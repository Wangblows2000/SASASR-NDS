#include <nitro/types.h>

#pragma thumb on

extern char sAlternateEncoding_nonport[];
extern char sDefaultEncoding_nonport[];
extern char sUrlSafeEncoding_nonport[];

void TripToQuart(const char *in, char *out, s32 n);

void B64Encode(const char *in, char *out, s32 len, s32 mode) {
    const char *tbl;
    char *start = out;
    char *end;
    s32 n;
    s32 c;

    n = len;
    switch (mode) {
    case 1:
        tbl = sAlternateEncoding_nonport;
        break;
    case 2:
        tbl = sUrlSafeEncoding_nonport;
        break;
    default:
        tbl = sDefaultEncoding_nonport;
        break;
    }
    for (; n > 0; n -= 3) {
        TripToQuart(in, out, n < 3 ? n : 3);
        out += 4;
        in += 3;
    }
    end = out;
    c = len % 3;
    if (c == 1) {
        end = out - 2;
    } else if (c == 2) {
        end = out - 1;
    }
    *out = 0;
    while (out > start) {
        out--;
        if (out >= end) {
            c = tbl[2];
        } else {
            c = out[0];
            if (c <= 25) {
                c += 'A';
            } else if (c <= 51) {
                c += 'a' - 26;
            } else if (c <= 61) {
                c -= 4;
            } else if (c == 62) {
                c = tbl[0];
            } else if (c == 63) {
                c = tbl[1];
            } else {
                continue;
            }
        }
        *out = c;
    }
}

#pragma thumb reset
