#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02005468_File {
    u8 unk0[0x48];
} UnkStruct_02005468_File;

typedef struct UnkStruct_02005468_FileID {
    u32 unk0;
    u32 unk4;
} UnkStruct_02005468_FileID;

typedef struct UnkStruct_02005468 {
    s32 size;
    u8 unk4[8];
    union {
        u8 *buf;
        u8 flag;
    } unkC;
    UnkStruct_02005468_FileID fileId;
    s32 pos;
} UnkStruct_02005468;

extern u8 data_021145c8[];

void func_020cb280(UnkStruct_02005468_File *f);
BOOL func_020cb33c(UnkStruct_02005468_File *f, UnkStruct_02005468_FileID id);
BOOL func_020cb444(UnkStruct_02005468_File *f, s32 off, s32 whence);
s32 func_020cb45c(UnkStruct_02005468_File *f, void *dst, s32 len);
BOOL func_020cb3b8(UnkStruct_02005468_File *f);
void func_020d5088(const void *src, void *dst, s32 len);
void func_020d5208(const void *src, void *dst, s32 len);

s32 func_02005468(UnkStruct_02005468 *self, void *dst, s32 len) {
    UnkStruct_02005468_File f;
    s32 rem;

    if (len <= 0 || dst == NULL) {
        return -(len != 0);
    }
    if (data_021145c8[1] != 0) {
        if (self->unkC.buf == NULL) {
            return -1;
        }
        rem = self->size - self->pos;
        if (len > rem) {
            len = rem;
        }
        if ((self->pos & 3) == 0 && (len & 3) == 0) {
            func_020d5088(self->unkC.buf + self->pos, dst, len);
        } else {
            func_020d5208(self->unkC.buf + self->pos, dst, len);
        }
        return len;
    }
    if (self->unkC.flag == 0) {
        return -1;
    }
    func_020cb280(&f);
    func_020cb33c(&f, self->fileId);
    func_020cb444(&f, self->pos, 0);
    len = func_020cb45c(&f, dst, len);
    func_020cb3b8(&f);
    return len;
}

#pragma thumb reset
