#include <nitro/types.h>

typedef struct {
    u8 pad[0x20];
    u16 flags;
} UnkTex_020c61c8;

extern u32 (*NNS_GfdDefaultFuncAllocTexVram)(u32 size, BOOL is4x4, BOOL transient);
extern u32 (*NNS_GfdDefaultFuncAllocPlttVram)(u32 size, BOOL is4pltt, BOOL transient);
extern void (*NNS_GfdDefaultFuncFreeTexVram)(u32 key);
extern void (*NNS_GfdDefaultFuncFreePlttVram)(u32 key);

UnkTex_020c61c8 *NNS_G3dGetTex(u32 *res);
void *NNS_G3dGetMdlSet(u32 *res);
u32 NNS_G3dTexGetRequiredSize(UnkTex_020c61c8 *tex);
u32 NNS_G3dTex4x4GetRequiredSize(UnkTex_020c61c8 *tex);
u32 NNS_G3dPlttGetRequiredSize(UnkTex_020c61c8 *tex);
void NNS_G3dTexSetTexKey(UnkTex_020c61c8 *tex, u32 key, u32 key4x4);
void NNS_G3dPlttSetPlttKey(UnkTex_020c61c8 *tex, u32 key);
void NNS_G3dTexLoad(UnkTex_020c61c8 *tex, BOOL b);
void NNS_G3dPlttLoad(UnkTex_020c61c8 *tex, BOOL b);
void NNS_G3dBindMdlSet(void *mdl, UnkTex_020c61c8 *tex);

#pragma thumb on
BOOL NNS_G3dResDefaultSetup(u32 *res)
{
    u32 sz4x4;
    u32 szPltt;
    BOOL texOk;
    u32 keyTex;
    u32 key4x4;
    BOOL ok4x4;
    UnkTex_020c61c8 *tex;
    BOOL plttOk;
    u32 szTex;
    u32 keyPltt;

    switch (*res) {
    case 0x30444d42:
    case 0x30585442:
        texOk = TRUE;
        ok4x4 = TRUE;
        plttOk = TRUE;
        tex = NNS_G3dGetTex(res);
        if (tex != NULL) {
            szTex = NNS_G3dTexGetRequiredSize(tex);
            sz4x4 = NNS_G3dTex4x4GetRequiredSize(tex);
            szPltt = NNS_G3dPlttGetRequiredSize(tex);
            if (szTex != 0) {
                keyTex = (*NNS_GfdDefaultFuncAllocTexVram)(szTex, FALSE, FALSE);
                if (keyTex == 0) {
                    texOk = FALSE;
                }
            } else {
                keyTex = 0;
            }
            if (sz4x4 != 0) {
                key4x4 = (*NNS_GfdDefaultFuncAllocTexVram)(sz4x4, TRUE, FALSE);
                if (key4x4 == 0) {
                    ok4x4 = FALSE;
                }
            } else {
                key4x4 = 0;
            }
            if (szPltt != 0) {
                keyPltt = (*NNS_GfdDefaultFuncAllocPlttVram)(szPltt, tex->flags & 0x8000, FALSE);
                if (keyPltt == 0) {
                    plttOk = FALSE;
                }
            } else {
                keyPltt = 0;
            }
            if (!texOk || !ok4x4 || !plttOk) {
                if (plttOk) {
                    (*NNS_GfdDefaultFuncFreePlttVram)(keyPltt);
                }
                if (ok4x4) {
                    (*NNS_GfdDefaultFuncFreeTexVram)(key4x4);
                }
                if (texOk) {
                    (*NNS_GfdDefaultFuncFreeTexVram)(keyTex);
                }
                return FALSE;
            }
            NNS_G3dTexSetTexKey(tex, keyTex, key4x4);
            NNS_G3dPlttSetPlttKey(tex, keyPltt);
            NNS_G3dTexLoad(tex, TRUE);
            NNS_G3dPlttLoad(tex, TRUE);
        }
        if (*res == 0x30444d42) {
            void *mdl = NNS_G3dGetMdlSet(res);
            if (tex != NULL) {
                NNS_G3dBindMdlSet(mdl, tex);
            }
        }
        return TRUE;
    case 0x30414342:
    case 0x30414d42:
    case 0x30415442:
    case 0x30415642:
    case 0x30505442:
        return TRUE;
    default:
        return FALSE;
    }
}
#pragma thumb reset
