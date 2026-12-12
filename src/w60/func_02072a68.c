#include <nitro/types.h>

#pragma thumb on

typedef void *(*W60Alloc_02072a68)(s32 heap, u32 size);
typedef void (*W60Free_02072a68)(s32 heap, void *p, u32 size);

typedef struct {
    char *key;
    char *val;
} W60Pair_02072a68;

typedef struct {
    W60Pair_02072a68 *p;
    s32 cap;
    s32 n;
} W60List_02072a68;

u32 func_020e378c(const char *s);
char *func_020e37a0(char *d, const char *s);

BOOL func_02072a68(u8 *o, W60List_02072a68 *l, const char *key, const char *val) {
    W60Alloc_02072a68 alloc = *(W60Alloc_02072a68 *)(o + 0x1010);
    W60Free_02072a68 free = *(W60Free_02072a68 *)(o + 0x1014);

    if (l->n > l->cap) {
        return FALSE;
    }
    l->p[l->n].key = alloc(0, func_020e378c(key) + 1);
    if (l->p[l->n].key != NULL) {
        l->p[l->n].val = alloc(0, func_020e378c(val) + 1);
        if (l->p[l->n].val != NULL) {
            func_020e37a0(l->p[l->n].key, key);
            func_020e37a0(l->p[l->n].val, val);
            l->n++;
            return TRUE;
        }
    }
    if (l->p[l->n].key != NULL) {
        free(0, l->p[l->n].key, 0);
        l->p[l->n].key = NULL;
    }
    if (l->p[l->n].val != NULL) {
        free(0, l->p[l->n].val, 0);
        l->p[l->n].val = NULL;
    }
    return FALSE;
}

#pragma thumb reset
