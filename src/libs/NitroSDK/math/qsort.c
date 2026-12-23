#include <nitro/types.h>
#include "libs/NitroSDK/math/qsort.h"
#include "libs/NitroSDK/math/clz.h"

static inline void Swap(u8 *a, u8 *b, u32 size)
{
    if ((size & 3) == 0) {
        do {
            u32 t = *(u32 *)a;
            *(u32 *)a = *(u32 *)b;
            *(u32 *)b = t;
            a += 4;
            b += 4;
            size -= 4;
        } while (size != 0);
    } else {
        do {
            u8 t = *a;
            *a++ = *b;
            *b++ = t;
        } while (--size != 0);
    }
}

/* The sort is not stable: the partition order is the one of the original assembly. */
void MATH_QSort(void *base, u32 n, u32 size, int (*cmp)(const void *, const void *), void *stack) {
    u8 *local[64];
    u8 **bottom = stack != NULL ? (u8 **)stack : local;
    u8 **sp = bottom;
    u32 shift;

    if ((s32)n <= 1) {
        return;
    }
    *sp++ = (u8 *)base;
    *sp++ = (u8 *)base + (n - 1) * size;
    shift = 32 - MATH_CountLeadingZerosFunc(size);
    while (sp != bottom) {
        u8 *hi = sp[-1];
        u8 *lo = sp[-2];
        u8 *i;
        u8 *j;
        sp -= 2;
        if ((u32)(hi - lo) == size) {
            if (cmp(lo, hi) > 0) {
                Swap(lo, hi, size);
            }
            continue;
        }
        Swap(lo + ((u32)(hi - lo) >> shift) * size, lo, size);
        i = lo + size;
        j = hi;
        do {
            while (i < hi && cmp(i, lo) < 0) {
                i += size;
            }
            while (cmp(j, lo) > 0) {
                j -= size;
            }
            if (i >= j) {
                break;
            }
            Swap(i, j, size);
            i += size;
            j -= size;
        } while (i <= j);
        Swap(lo, j, size);
        if (j - lo > hi - j) {
            if (lo < j - size) {
                *sp++ = lo;
                *sp++ = j - size;
            }
            if (j + size < hi) {
                *sp++ = j + size;
                *sp++ = hi;
            }
        } else {
            if (j + size < hi) {
                *sp++ = j + size;
                *sp++ = hi;
            }
            if (lo < j - size) {
                *sp++ = lo;
                *sp++ = j - size;
            }
        }
    }
}
