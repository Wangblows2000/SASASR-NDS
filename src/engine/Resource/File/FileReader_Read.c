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

extern u8 sFileSystem[];

void FS_InitFile(UnkStruct_02005468_File *f);
BOOL FS_OpenFileFast(UnkStruct_02005468_File *f, UnkStruct_02005468_FileID id);
BOOL FS_SeekFile(UnkStruct_02005468_File *f, s32 off, s32 whence);
s32 FS_ReadFile(UnkStruct_02005468_File *f, void *dst, s32 len);
BOOL FS_CloseFile(UnkStruct_02005468_File *f);
void MIi_CpuCopy32(const void *src, void *dst, s32 len);
void MI_CpuCopy8(const void *src, void *dst, s32 len);

s32 FileReader_Read(UnkStruct_02005468 *self, void *dst, s32 len) {
    UnkStruct_02005468_File f;
    s32 rem;

    if (len <= 0 || dst == NULL) {
        return -(len != 0);
    }
    if (sFileSystem[1] != 0) {
        if (self->unkC.buf == NULL) {
            return -1;
        }
        rem = self->size - self->pos;
        if (len > rem) {
            len = rem;
        }
        if ((self->pos & 3) == 0 && (len & 3) == 0) {
            MIi_CpuCopy32(self->unkC.buf + self->pos, dst, len);
        } else {
            MI_CpuCopy8(self->unkC.buf + self->pos, dst, len);
        }
        return len;
    }
    if (self->unkC.flag == 0) {
        return -1;
    }
    FS_InitFile(&f);
    FS_OpenFileFast(&f, self->fileId);
    FS_SeekFile(&f, self->pos, 0);
    len = FS_ReadFile(&f, dst, len);
    FS_CloseFile(&f);
    return len;
}

#pragma thumb reset
