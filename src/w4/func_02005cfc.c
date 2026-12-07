#include <nitro/types.h>
#include <w1/resmgr.h>

#pragma thumb on

typedef struct UnkStruct_02005cfc_Reader {
    u8 unk0[0x1c];
} UnkStruct_02005cfc_Reader;

UnkStruct_02005cfc_Reader *func_0200531c(UnkStruct_02005cfc_Reader *r);
void func_02005334(UnkStruct_02005cfc_Reader *r);
BOOL func_02005374(UnkStruct_02005cfc_Reader *r, UnkStruct_ResPair *pair);
s32 func_0200551c(UnkStruct_02005cfc_Reader *r, void *dst, s32 len);
s32 func_02005468(UnkStruct_02005cfc_Reader *r, void *dst, s32 len);
void func_02005620(UnkStruct_02005cfc_Reader *r);

s32 func_02005cfc(UnkStruct_ResMgr *m, UnkStruct_Handle4 a, UnkStruct_Handle4 b, void *dst, s32 len, u8 flag) {
    UnkStruct_02005cfc_Reader r;
    s32 ret;
    UnkStruct_ResEntry *e = ResMgr_FindEntry(m, a);
    s32 idx = ResMgr_FindRec(e, b);
    func_0200531c(&r);
    func_02005374(&r, &e->recs[idx].unk10);
    if (flag) {
        ret = func_0200551c(&r, dst, len);
    } else {
        ret = func_02005468(&r, dst, len);
    }
    func_02005620(&r);
    func_02005334(&r);
    return ret;
}

#pragma thumb reset
