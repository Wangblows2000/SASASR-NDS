// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkPair_02065740 {
    void *ptr;
    u32 size;
};

struct UnkTri_02065740 {
    void *ptr;
    u32 size;
    void *h;
};

struct UnkRes_02065740 {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    UnkTri_02065740 t[6];
    u8 pad4c[0x2a4 - 0x4c];
    u8 f2a4[8];
    u8 f2ac[8];
    u8 f2b4[4];
};

extern "C" {
extern UnkRes_02065740 *gUiCurrentPackage;
extern u8 gUiResourceHandlers[];
void UiFile_ReleaseHandle(void *h);
void UiResourceHandlers_UnregisterBlocks(void *mgr, UnkPair_02065740 a);
void _ZdaPv(void *p);
void UiObjectDefList_dtor(void *p);
void UiKeyframeBank_dtor(void *p);
void UiStringTable_dtor(void *p);
void _ZdlPv(void *p);
}

extern "C" void UiPackageManager_Unload(void *unused, UnkRes_02065740 **pp) {
    UnkRes_02065740 *r = *pp;
    if (r == NULL) {
        return;
    }
    gUiCurrentPackage = r;
    if (r->f1 == 0) {
        UiFile_ReleaseHandle(r->t[0].h);
        UiFile_ReleaseHandle((*pp)->t[1].h);
        UiFile_ReleaseHandle((*pp)->t[2].h);
        UiFile_ReleaseHandle((*pp)->t[3].h);
        UiFile_ReleaseHandle((*pp)->t[4].h);
        UiFile_ReleaseHandle((*pp)->t[5].h);
    }
    if ((*pp)->t[0].ptr != NULL) {
        if ((*pp)->f1 != 0) {
            UnkPair_02065740 pa;
            pa.ptr = (*pp)->t[0].ptr;
            pa.size = (*pp)->t[0].size;
            UiResourceHandlers_UnregisterBlocks(gUiResourceHandlers, pa);
        }
        _ZdaPv((*pp)->t[0].ptr);
        (*pp)->t[0].ptr = 0;
    }
    if ((*pp)->t[1].ptr != NULL) {
        _ZdaPv((*pp)->t[1].ptr);
        (*pp)->t[1].ptr = 0;
    }
    if ((*pp)->t[2].ptr != NULL) {
        _ZdaPv((*pp)->t[2].ptr);
        (*pp)->t[2].ptr = 0;
    }
    if ((*pp)->t[3].ptr != NULL) {
        if ((*pp)->f1 != 0) {
            UnkPair_02065740 pa;
            pa.ptr = (*pp)->t[3].ptr;
            pa.size = (*pp)->t[3].size;
            UiResourceHandlers_UnregisterBlocks(gUiResourceHandlers, pa);
        }
        _ZdaPv((*pp)->t[3].ptr);
        (*pp)->t[3].ptr = 0;
    }
    if ((*pp)->t[4].ptr != NULL) {
        _ZdaPv((*pp)->t[4].ptr);
        (*pp)->t[4].ptr = 0;
    }
    if ((*pp)->t[5].ptr != NULL) {
        _ZdaPv((*pp)->t[5].ptr);
        (*pp)->t[5].ptr = 0;
    }
    if (*pp != NULL) {
        UnkRes_02065740 *o = *pp;
        if (o != NULL) {
            UiObjectDefList_dtor(o->f2b4);
            UiKeyframeBank_dtor(o->f2ac);
            UiStringTable_dtor(o->f2a4);
            _ZdlPv(o);
        }
        *pp = 0;
    }
    gUiCurrentPackage = 0;
}

#pragma thumb reset
