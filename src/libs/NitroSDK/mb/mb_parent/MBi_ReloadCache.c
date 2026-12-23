#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0x48];
} UnkFile_020d1bf0;

typedef struct {
    u32 top;
    u32 size;
    void *dst;
    u32 state;
} UnkReq_020d1bf0;

typedef struct {
    u8 pad0[0x10];
    char name[4];
    u32 nameLen;
    void *defArc;
} UnkOwner_020d1bf0;

typedef struct {
    u8 pad0[0x10];
    UnkReq_020d1bf0 *req;
    UnkOwner_020d1bf0 *owner;
} UnkCmd_020d1bf0;

void *FS_FindArchive(const char *name, u32 len);
void FS_InitFile(UnkFile_020d1bf0 *f);
BOOL FS_OpenFileDirect(UnkFile_020d1bf0 *f, void *arc, u32 top, u32 bottom, s32 id);
s32 FS_ReadFile(UnkFile_020d1bf0 *f, void *dst, s32 len);
BOOL FS_CloseFile(UnkFile_020d1bf0 *f);

void MBi_ReloadCache(UnkCmd_020d1bf0 *cmd) {
    UnkReq_020d1bf0 *req;
    u32 size;
    UnkOwner_020d1bf0 *owner;
    void *arc;
    UnkFile_020d1bf0 file;
    UnkFile_020d1bf0 *f;
    req = cmd->req;
    owner = cmd->owner;
    size = req->size;
    arc = FS_FindArchive(owner->name, owner->nameLen);
    if (arc == NULL) {
        arc = owner->defArc;
    }
    f = &file;
    FS_InitFile(f);
    if (FS_OpenFileDirect(f, arc, req->top, req->top + size, -1)) {
        if (size == FS_ReadFile(f, req->dst, size)) {
            req->state = 2;
        }
        FS_CloseFile(&file);
    }
    if (req->state != 2) {
        req->top = 0;
        req->state = 2;
    }
}

#pragma thumb reset
