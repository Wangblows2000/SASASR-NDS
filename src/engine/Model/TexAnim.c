#include <nitro/types.h>
#include "engine/Model/TexAnim.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Racer/Racer.h"

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

TexAnim *TexAnim_dtor(TexAnim *self) {
    self->unk_0 = TexAnim_vtable;
    ResourceManager_ReleaseResource(gResourceManager, self->package, self->name);

    return self;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void _ZdlPv(void *p);

TexAnim *TexAnim_deletingDtor(TexAnim *self) {
    self->unk_0 = TexAnim_vtable;
    ResourceManager_ReleaseResource(gResourceManager, self->package, self->name);
    _ZdlPv(self);
    return self;
}

#pragma thumb reset

