// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkPair_020655c8 {
    void *ptr;
    u32 size;
};

struct UnkTri_020655c8 {
    void *ptr;
    u32 size;
    void *h;
};

struct UnkRes_020655c8 {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    UnkTri_020655c8 a;
    UnkTri_020655c8 b;
    u8 pad1c[0x28 - 0x1c];
    UnkTri_020655c8 c;
    UnkTri_020655c8 d;
};

extern "C" {
extern UnkRes_020655c8 *gUiCurrentPackage;
extern u8 gUiResourceHandlers[];
BOOL UiVramQueue_IsEmpty(void);
BOOL UiFile_IsLoadFinished(void *h);
void UiFile_ReleaseHandle(void *h);
void UiResourceHandlers_RegisterBlocks(void *mgr, UnkPair_020655c8 a, UnkPair_020655c8 b);

BOOL UiPackageManager_FinishLoad(void *unused, UnkRes_020655c8 *r) {
    BOOL ok = FALSE;
    if (r == NULL) {
        return ok;
    }
    if (r->f0 == 1) {
        return UiVramQueue_IsEmpty();
    }
    if (UiFile_IsLoadFinished(r->a.h) && UiFile_IsLoadFinished(r->b.h) && UiFile_IsLoadFinished(r->c.h) && UiFile_IsLoadFinished(r->d.h)) {
        UiFile_ReleaseHandle(r->a.h);
        UiFile_ReleaseHandle(r->b.h);
        UiFile_ReleaseHandle(r->c.h);
        UiFile_ReleaseHandle(r->d.h);
        ok = TRUE;
    }
    if (ok) {
        r->f0 = 1;
        gUiCurrentPackage = r;
        if (r->a.ptr != NULL && r->b.ptr != NULL) {
            UnkPair_020655c8 pa;
            UnkPair_020655c8 pb;
            pa.ptr = r->a.ptr;
            pa.size = r->a.size;
            pb.ptr = r->b.ptr;
            pb.size = r->b.size;
            UiResourceHandlers_RegisterBlocks(gUiResourceHandlers, pa, pb);
        }
        if (r->c.ptr != NULL && r->d.ptr != NULL) {
            UnkPair_020655c8 pa;
            UnkPair_020655c8 pb;
            pa.ptr = r->c.ptr;
            pa.size = r->c.size;
            pb.ptr = r->d.ptr;
            pb.size = r->d.size;
            UiResourceHandlers_RegisterBlocks(gUiResourceHandlers, pa, pb);
        }
        r->f1 = 1;
        gUiCurrentPackage = 0;
    }
    if (r->f0 != 0 && UiVramQueue_IsEmpty()) {
        return TRUE;
    }
    return FALSE;
}

}
