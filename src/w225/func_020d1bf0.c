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

void *func_020cabbc(const char *name, u32 len);
void func_020cb280(UnkFile_020d1bf0 *f);
BOOL func_020cb318(UnkFile_020d1bf0 *f, void *arc, u32 top, u32 bottom, s32 id);
s32 func_020cb45c(UnkFile_020d1bf0 *f, void *dst, s32 len);
BOOL func_020cb3b8(UnkFile_020d1bf0 *f);

void func_020d1bf0(UnkCmd_020d1bf0 *cmd) {
    UnkReq_020d1bf0 *req;
    u32 size;
    UnkOwner_020d1bf0 *owner;
    void *arc;
    UnkFile_020d1bf0 file;
    UnkFile_020d1bf0 *f;
    req = cmd->req;
    owner = cmd->owner;
    size = req->size;
    arc = func_020cabbc(owner->name, owner->nameLen);
    if (arc == NULL) {
        arc = owner->defArc;
    }
    f = &file;
    func_020cb280(f);
    if (func_020cb318(f, arc, req->top, req->top + size, -1)) {
        if (size == func_020cb45c(f, req->dst, size)) {
            req->state = 2;
        }
        func_020cb3b8(&file);
    }
    if (req->state != 2) {
        req->top = 0;
        req->state = 2;
    }
}

#pragma thumb reset
