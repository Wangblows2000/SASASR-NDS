#include <nitro/types.h>

#pragma thumb on

typedef u32 (*UnkFree_020c6348)(u32 key);

extern UnkFree_020c6348 NNS_GfdDefaultFuncFreeTexVram;
extern UnkFree_020c6348 NNS_GfdDefaultFuncFreePlttVram;

void *NNS_G3dGetMdlSet(void *res);
void *NNS_G3dGetTex(void *res);
void NNS_G3dReleaseMdlSet(void *mdlSet);
u32 NNS_G3dPlttReleasePlttKey(void *tex);
void NNS_G3dTexReleaseTexKey(void *tex, u32 *key0, u32 *key1);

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
        void *mdlSet = NNS_G3dGetMdlSet(res);
        if (NNS_G3dGetTex(res) != NULL) {
            NNS_G3dReleaseMdlSet(mdlSet);
        }
    }
    case 0x30585442: {
        void *tex = NNS_G3dGetTex(res);
        if (tex != NULL) {
            u32 key0;
            u32 key1;
            u32 plttKey = NNS_G3dPlttReleasePlttKey(tex);
            NNS_G3dTexReleaseTexKey(tex, &key0, &key1);
            if (plttKey != 0) {
                NNS_GfdDefaultFuncFreePlttVram(plttKey);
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
