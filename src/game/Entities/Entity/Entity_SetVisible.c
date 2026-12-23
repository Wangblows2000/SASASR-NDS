#include <nitro/types.h>

typedef struct { u8 pad[4]; u8 b4; } Sub_0200ef70;
typedef struct {
    u8 pad[0x40];
    Sub_0200ef70 *a;
    u8 pad44[5];
    u8 b49;
    u8 pad4a[2];
    Sub_0200ef70 *c;
} UnkStruct_0200ef70;

#pragma thumb on
void Entity_SetVisible(UnkStruct_0200ef70 *p, u8 v)
{
    p->b49 = v;
    if (p->a != NULL)
        p->a->b4 = v;
    if (p->c != NULL)
        p->c->b4 = v;
}
#pragma thumb reset
