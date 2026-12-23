#include <nitro/types.h>

#pragma thumb on

void OS_Terminate(void);
s32 NetHeap_Alloc(void *, void *, int);
void NetHeap_Free(void *, void *);

s32 WfsShare_Allocate(void **p, void *b, void *c) {
    if (p == NULL) {
        OS_Terminate();
    }
    if (c == NULL) {
        return NetHeap_Alloc(*p, b, 0x46);
    }
    NetHeap_Free(*p, c);
    return 0;
}

#pragma thumb reset
