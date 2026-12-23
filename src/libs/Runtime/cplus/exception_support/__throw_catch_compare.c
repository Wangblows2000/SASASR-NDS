#include <nitro/types.h>

#pragma thumb on

/* Exception type-descriptor match: compares a thrown type string against a catch type string. */
int __throw_catch_compare(const u8 *thrown, const u8 *caught, s32 *offset) {
    const u8 *c;
    const u8 *t;
    *offset = 0;
    c = caught;
    if (caught == NULL) {
        return 1;
    }
    t = thrown;
    if (*c == 'P') {
        c++;
        if (*c == 'V') {
            c++;
        }
        if (*c == 'K') {
            c++;
        }
        if (*c == 'v') {
            if (*thrown == 'P' || *thrown == '*') {
                return 1;
            }
        }
        c = caught;
    }
    if (*thrown == '!' || *thrown == '*') {
        if (*t++ != *c++) {
            return 0;
        }
        for (;;) {
            if (*t == *c++) {
                if (*t++ == '!') {
                    s32 n = 0;
                    while (*t != '!') {
                        n = n * 10 + *t++ - '0';
                    }
                    *offset = n;
                    return 1;
                }
            } else {
                while (*t++ != '!') {
                }
                while (*t++ != '!') {
                }
                if (*t == 0) {
                    return 0;
                }
                c = caught + 1;
            }
        }
    }
    while ((*t == 'P' || *t == 'R') && *t == *c) {
        c++;
        t++;
        if (*c == 'K') {
            if (*t == 'K') {
                t++;
            }
            c++;
        }
        if (*t == 'K') {
            return 0;
        }
        if (*c == 'V') {
            if (*t == 'V') {
                t++;
            }
            c++;
        }
        if (*t == 'V') {
            return 0;
        }
    }
    for (; *t == *c; t++, c++) {
        if (*t == 0) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
