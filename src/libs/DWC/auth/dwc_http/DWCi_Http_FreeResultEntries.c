#include <nitro/types.h>

#pragma thumb on

typedef void (*FreeFn)(u32 a, void *p, u32 c);
typedef struct {
    void *a;
    void *b;
} UnkStruct_02072d8c;

void DWCi_Http_FreeResultEntries(u8 *o, UnkStruct_02072d8c *tab, s32 n) {
    FreeFn fr = *(FreeFn *)(o + 0x1014);
    s32 i;
    for (i = 0; i < n; i++) {
        UnkStruct_02072d8c *e = &tab[i];
        if (tab[i].a != NULL) {
            fr(0, tab[i].a, 0);
            e->a = NULL;
        }
        if (e->b != NULL) {
            fr(0, e->b, 0);
            e->b = NULL;
        }
    }
}

#pragma thumb reset
