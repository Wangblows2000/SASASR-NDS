#include <nitro/types.h>
#include "libs/MSL/common/string.h"

#pragma thumb on

u32 strlen(const char *s) {
    const u8 *p = (const u8 *)s;
    u32 n = (u32)-1;

    do {
        n++;
    } while (*p++);
    return n;
}

char *strcpy(char *dst, const char *src) {
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;
    u32 k = (u32)s & 3;
    u32 n;

    if (((u32)d & 3) == k) {
        if (k) {
            if (!(*d = *s)) {
                return dst;
            }
            for (n = 3 - k; n; n--) {
                if (!(*++d = *++s)) {
                    return dst;
                }
            }
            d++;
            s++;
        }
        {
            u32 *dw = (u32 *)d;
            const u32 *sw = (const u32 *)s;
            u32 w = *sw;

            if (!((w - 0x01010101) & ~w & (0x01010101 << 7))) {
                dw--;
                do {
                    *++dw = w;
                    w = *++sw;
                } while (!((w - 0x01010101) & ~w & (0x01010101 << 7)));
                dw++;
            }
            d = (u8 *)dw;
            s = (const u8 *)sw;
        }
    }
    if (!(*d = *s)) {
        return dst;
    }
    while ((*++d = *++s) != 0) {
    }
    return dst;
}

char *strncpy(char *dst, const char *src, u32 n) {
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;

    if (n) {
        do {
            if (!(*d++ = *s++)) {
                while (--n) {
                    *d++ = 0;
                }
                return dst;
            }
        } while (--n);
    }
    return dst;
}

char *strcat(char *dst, const char *src) {
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;

    while (*d++) {
    }
    d--;
    while ((*d++ = *s++) != 0) {
    }
    return dst;
}

int strcmp(const char *a, const char *b) {
    const u8 *p = (const u8 *)a;
    const u8 *q = (const u8 *)b;
    u32 c;
    u32 v;
    int d;
    u32 k;
    u32 n;

    c = *p;
    if ((d = c - *q) != 0) {
        return d;
    }
    k = (u32)p & 3;
    if (((u32)q & 3) == k) {
        if (k) {
            if (!c) {
                return 0;
            }
            for (n = 3 - k; n; n--) {
                c = *++p;
                if ((d = c - *++q) != 0) {
                    return d;
                }
                if (!c) {
                    return 0;
                }
            }
            p++;
            q++;
        }
        c = *(const u32 *)p;
        v = *(const u32 *)q;
        if (!((c - 0x01010101) & ~c & (0x01010101 << 7))) {
            while (c == v) {
                p += 4;
                c = *(const u32 *)p;
                q += 4;
                v = *(const u32 *)q;
                if ((c - 0x01010101) & (0x01010101 << 7)) {
                    goto tail;
                }
            }
            p--;
            q--;
            goto bytes;
        }
tail:
        c = *p;
        if ((d = c - *q) != 0) {
            return d;
        }
    }
bytes:
    if (!c) {
        return 0;
    }
    do {
        c = *++p;
        if ((d = c - *++q) != 0) {
            return d;
        }
    } while (c);
    return 0;
}

int strncmp(const char *a, const char *b, u32 n) {
    const u8 *p = (const u8 *)a;
    const u8 *q = (const u8 *)b;
    u8 c1;
    u8 c2;

    if (n) {
        do {
            c2 = *q++;
            c1 = *p++;
            if (c1 != c2) {
                return c1 - c2;
            }
            if (!c1) {
                break;
            }
        } while (--n);
    }
    return 0;
}

char *strchr(const char *s, int c) {
    const u8 *p = (const u8 *)s;
    u8 ch = (u8)c;
    u8 x;

    while ((x = *p++) != 0) {
        if (x == ch) {
            return (char *)(p - 1);
        }
    }
    if (ch) {
        return 0;
    }
    return (char *)(p - 1);
}

char *strrchr(const char *s, int c) {
    const u8 *p = (const u8 *)s;
    const u8 *last = 0;
    u8 ch = (u8)c;
    u8 x;

    while ((x = *p++) != 0) {
        if (x == ch) {
            last = p - 1;
        }
    }
    if (last) {
        return (char *)last;
    }
    if (ch) {
        return 0;
    }
    return (char *)(p - 1);
}

u32 strcspn(const char *s, const char *set) {
    u8 map[32];
    const u8 *p;
    int c;
    u8 *m;
    u32 i;

    m = map;
    i = 32;
    do {
        *m++ = 0;
    } while (--i);
    p = (const u8 *)set;
    while ((c = *p++) != 0) {
        map[(u8)c >> 3] |= (u8)(1 << (c & 7));
    }
    p = (const u8 *)s;
    while ((c = *p++) != 0) {
        if (map[(u8)c >> 3] & (u8)(1 << (c & 7))) {
            break;
        }
    }
    return p - (const u8 *)s - 1;
}

char *strstr(const char *s, const char *pat) {
    const u8 *p = (const u8 *)s;
    const u8 *a;
    const u8 *b;
    u8 first;
    u8 c;
    u8 x;
    u8 y;

    if (!pat || !(first = *(const u8 *)pat)) {
        return (char *)s;
    }
    while ((c = *p++) != 0) {
        if (c == first) {
            a = p;
            b = (const u8 *)pat + 1;
            do {
                y = *b++;
                x = *a++;
            } while (x == y && x);
            if (!y) {
                return (char *)(p - 1);
            }
        }
    }
    return 0;
}

#pragma thumb reset

