#include <nitro/types.h>
#include "libs/NitroSystem/g3d/util.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Graphics/Ui/UiTextureList.h"
#include "libs/NitroSDK/gx/gx_g3x.h"
#include "libs/NitroSystem/g3d/glbstate.h"
#include "libs/NitroSystem/g3d/kernel.h"
#include "libs/NitroSystem/g3d/res_struct_accessor.h"

typedef u32 (*UnkFree_020c6348)(u32 key);

#pragma thumb on

void NNS_G3dInit(void) {
    G3X_Init();
    NNS_G3dGlbInit();
    *(volatile u32 *)DSREG(0x4000600) = (0x80000000 | (*(volatile u32 *)DSREG(0x4000600) & 0x3fffffff));
}

BOOL NNS_G3dResDefaultSetup(u32 *res)
{
    u32 sz4x4;
    u32 szPltt;
    BOOL texOk;
    u32 keyTex;
    u32 key4x4;
    BOOL ok4x4;
    NNSG3dResTex *tex;
    BOOL plttOk;
    u32 szTex;
    u32 keyPltt;

    switch (*res) {
    case 0x30444d42:
    case 0x30585442:
        texOk = TRUE;
        ok4x4 = TRUE;
        plttOk = TRUE;
        tex = (NNSG3dResTex *)NNS_G3dGetTex((u8 *)res);
        if (tex != NULL) {
            szTex = NNS_G3dTexGetRequiredSize((u8 *)tex);
            sz4x4 = NNS_G3dTex4x4GetRequiredSize((u8 *)tex);
            szPltt = NNS_G3dPlttGetRequiredSize((u8 *)tex);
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
                keyPltt = (*NNS_GfdDefaultFuncAllocPlttVram)(szPltt, tex->tex4x4Info.flag & 0x8000, FALSE);
                if (keyPltt == 0) {
                    plttOk = FALSE;
                }
            } else {
                keyPltt = 0;
            }
            if (!texOk || !ok4x4 || !plttOk) {
                if (plttOk) {
                    (*(*(void (**)(u32))NNS_GfdDefaultFuncFreePlttVram))(keyPltt);
                }
                if (ok4x4) {
                    (*NNS_GfdDefaultFuncFreeTexVram)(key4x4);
                }
                if (texOk) {
                    (*NNS_GfdDefaultFuncFreeTexVram)(keyTex);
                }
                return FALSE;
            }
            NNS_G3dTexSetTexKey((u8 *)tex, keyTex, key4x4);
            NNS_G3dPlttSetPlttKey((u8 *)tex, keyPltt);
            NNS_G3dTexLoad(tex, TRUE);
            NNS_G3dPlttLoad((u8 *)tex, TRUE);
        }
        if (*res == 0x30444d42) {
            void *mdl = (void *)NNS_G3dGetMdlSet((u8 *)res);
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

void NNS_G3dResDefaultRelease(u32 *res) {
    switch (*res) {
    case 0x30415642:
        break;
    case 0x30414d42:
        break;
    case 0x30414342:
        break;
    case 0x30415442:
        break;
    case 0x30505442:
        break;
    case 0x30444d42: {
        void *mdlSet = (void *)NNS_G3dGetMdlSet((u8 *)res);
        if (((void * (*)(void *))NNS_G3dGetTex)(res) != NULL) {
            NNS_G3dReleaseMdlSet(mdlSet);
        }
    }
    case 0x30585442: {
        void *tex = ((void * (*)(void *))NNS_G3dGetTex)(res);
        if (tex != NULL) {
            u32 key0;
            u32 key1;
            u32 plttKey = NNS_G3dPlttReleasePlttKey(tex);
            NNS_G3dTexReleaseTexKey(tex, &key0, &key1);
            if (plttKey != 0) {
                (*(UnkFree_020c6348 *)NNS_GfdDefaultFuncFreePlttVram)(plttKey);
            }
            if (key1 != 0) {
                NNS_GfdDefaultFuncFreeTexVram(key1);
            }
            if (key0 != 0) {
                NNS_GfdDefaultFuncFreeTexVram(key0);
            }
        }
        break;
    }
    }
}

#pragma thumb reset

