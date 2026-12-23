#include <nitro/types.h>
#include "engine/Audio/AudioFile.h"
#include "engine/Audio/AudioMemory.h"
#include "libs/NitroSDK/fs/fs_file.h"

#pragma thumb on

s32 AudioFile_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)AudioFile_vtable;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u8 *)((u8 *)p0 + 0x11) = 0;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u8 *)((u8 *)p0 + 0x10) = 0;
    s32 t0 = ((s32 (*)())Audio_Alloc)(4, 1, 0);
    *(u32 *)((u8 *)p0 + 0x1c) = t0;
    *(u32 *)((u8 *)p0 + 0x20) = 0;
    *(u32 *)((u8 *)p0 + 0x28) = 0;
    if (t0 != 0) {
        *(u32 *)t0 = 0;
    }
    return (s32)p0;
}

void AudioFile_dtor(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x1c) != 0) {
        *(u32 *)((u8 *)p0 + 0x1c) = 0;
    }
}

s32 _ZdlPv();

s32 AudioFile_deletingDtor(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x1c) != 0) {
        *(u32 *)((u8 *)p0 + 0x1c) = 0;
    }
    _ZdlPv(p0);
    return (s32)p0;
}

s32 AudioFile_OpenPath(AudioFile *o, void *src, s32 mode) {
    void *buf;
    if (src != NULL) {
        switch (mode) {
        case 1:
        case 2:
            break;
        case 4:
            return 1;
        }
        buf = ((void * (*)(s32, s32, s32))Audio_Alloc)(0x48, 1, 0);
        if (buf == NULL) {
            return 1;
        }
        FS_InitFile(buf);
        if (!((BOOL (*)(void *, void *))FS_OpenFile)(buf, src)) {
            return 1;
        }
        o->unk_10 = 0;
        o->position = 0;
        if (o->size == 0) {
            o->size = ((s32 (*)(void *))FS_GetLength)(buf);
        }
        o->file = buf;
        return 0;
    }
    o->file = NULL;
    return 1;
}

s32 AudioFile_Close(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())FS_CloseFile)(t0);
        if (t1 == 0) {
            *(u32 *)((u8 *)p0 + 0x8) = 0;
            *(u8 *)((u8 *)p0 + 0x10) = 0;
            *(u32 *)((u8 *)p0 + 0x20) = 0;
            return 0;
        }
    }
    return 1;
}

s32 AudioFile_Read(u8 *p0, s32 p1, s32 p2, u8 *p3) {
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)p0 + 0x14) = 0;
    if ((s32)p1 == 0) {
        return 1;
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        *(u8 *)((u8 *)p0 + 0x11) = 0;
        s32 t1 = ((s32 (*)())FS_ReadFile)(t0);
        if (t1 == (s32)p2) {
            *(u32 *)((u8 *)p0 + 0x20) = (*(u32 *)((u8 *)p0 + 0x20) + (s32)p2);
            *(u32 *)p3 = p2;
            return 0;
        }
    }
    *(u32 *)p3 = 0;
    return 1;
}

s32 AudioFile_GetSize(u8 *p0, u8 *p1) {
    *(u32 *)p1 = *(u32 *)((u8 *)p0 + 0x28);
    if (*(u32 *)((u8 *)p0 + 0x28) == -1) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

