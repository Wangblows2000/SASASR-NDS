#include <w5/param.h>
void Entity_Init(UnkStruct_Param *p);

#pragma thumb on
void LevelProperties_Init(UnkStruct_Param *p) {
    Entity_Init(p);
    p->h50 = 0x7c1f;
    p->h5e = 0x7c1f;
    p->f54 = 0x7d00;
    p->f58 = 4;
    p->b5c = 1;
}
#pragma thumb reset
