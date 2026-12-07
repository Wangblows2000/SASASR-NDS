#ifndef W16_SKIPWS_H
#define W16_SKIPWS_H
#include <nitro/types.h>

/* skip CR/LF/space/tab in p[0..n-1]; NULL if none left (inlined in the text parsers at 0x020568xx) */
static inline char *SkipWs_w16(char *p, s32 n) {
    char *last;
    char c;
    if (p == NULL) {
        return NULL;
    }
    last = p + (n - 1);
    for (; p <= last; p++) {
        c = *p;
        if (c != '\r' && c != '\n' && c != ' ' && c != '\t') {
            return p;
        }
    }
    return NULL;
}

#endif
