#include <nitro/types.h>
#include "libs/Runtime/cplus/exception_support.h"
#include "libs/Runtime/cplus/static_initializers.h"

#pragma thumb on

void __register_global_object(s32 p0, s32 p1, u8 *p2) {
    *(u32 *)p2 = *(u32 *)((u8 *)&__global_destructor_chain);
    *(u32 *)((u8 *)p2 + 0x4) = p1;
    *(u32 *)((u8 *)p2 + 0x8) = p0;
    *(u32 *)((u8 *)&__global_destructor_chain) = (u32)p2;
}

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

