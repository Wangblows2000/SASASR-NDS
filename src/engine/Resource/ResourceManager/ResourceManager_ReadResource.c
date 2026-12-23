#include <nitro/types.h>
#include <w1/resmgr.h>

#pragma thumb on

typedef struct UnkStruct_02005cfc_Reader {
    u8 unk0[0x1c];
} UnkStruct_02005cfc_Reader;

UnkStruct_02005cfc_Reader *FileReader_ctor(UnkStruct_02005cfc_Reader *r);
void FileReader_dtor(UnkStruct_02005cfc_Reader *r);
BOOL FileReader_Open(UnkStruct_02005cfc_Reader *r, UnkStruct_ResPair *pair);
s32 FileReader_ReadCompressed(UnkStruct_02005cfc_Reader *r, void *dst, s32 len);
s32 FileReader_Read(UnkStruct_02005cfc_Reader *r, void *dst, s32 len);
void FileReader_Close(UnkStruct_02005cfc_Reader *r);

s32 ResourceManager_ReadResource(UnkStruct_ResMgr *m, UnkStruct_Handle4 a, UnkStruct_Handle4 b, void *dst, s32 len, u8 flag) {
    UnkStruct_02005cfc_Reader r;
    s32 ret;
    UnkStruct_ResEntry *e = ResMgr_FindEntry(m, a);
    s32 idx = ResMgr_FindRec(e, b);
    FileReader_ctor(&r);
    FileReader_Open(&r, &e->recs[idx].unk10);
    if (flag) {
        ret = FileReader_ReadCompressed(&r, dst, len);
    } else {
        ret = FileReader_Read(&r, dst, len);
    }
    FileReader_Close(&r);
    FileReader_dtor(&r);
    return ret;
}

#pragma thumb reset
