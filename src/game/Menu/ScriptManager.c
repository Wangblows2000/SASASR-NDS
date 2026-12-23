#include <nitro/types.h>
#include "game/Menu/ScriptManager.h"
#include "engine/Core/Lookup2Hash.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Ui/UiPackageManager.h"
#include "engine/Memory/Heap.h"
#include "engine/Resource/ResourceManager.h"
#include "engine/Script/ScriptHeap.h"
#include "engine/Script/ScriptLibrary.h"
#include "engine/Script/ScriptThread.h"
#include "engine/Script/ScriptVm.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/ScreenManager.h"
#include "game/Racer/Racer.h"
#include "libs/MSL/common/string.h"

typedef struct UnkEnt_0204b6a0 UnkEnt_0204b6a0;
typedef struct UnkEnt_0204b730 UnkEnt_0204b730;
typedef struct UnkEnt_0204b7f8 UnkEnt_0204b7f8;
typedef struct UnkEnt_0204b834 UnkEnt_0204b834;
typedef struct UnkG_0204b834 UnkG_0204b834;
typedef struct UnkHdr_0204b4c8 UnkHdr_0204b4c8;
typedef struct UnkObj_0204b5c4 UnkObj_0204b5c4;
typedef struct UnkObj_0206ceb4 UnkObj_0206ceb4;
typedef struct UnkPool_0204b4c8 UnkPool_0204b4c8;

struct UnkPool_0204b4c8 { u32 f0; u32 f4; u8 pad8[0x40]; };

struct UnkHdr_0204b4c8 { u32 f0; u32 f4; u32 f8; u32 fc; };

struct UnkEnt_0204b7f8 { u32 f0; u32 f4; u32 f8; u32 fc; };

struct UnkEnt_0204b6a0 { u32 f0; u32 f4; u8 f8[0x40]; };

struct UnkEnt_0204b730 { u32 f0; u32 f4; u8 f8[0x40]; };

struct UnkObj_0204b5c4 {
    s32 f0;
    s32 f4;
    u8 f8[1];
};

struct UnkEnt_0204b834 { u32 f0; u32 f4; u8 f8[0x40]; };

struct UnkG_0204b834 { u32 f0; u32 f4; u32 f8; };

#pragma thumb on
BOOL ScriptManager_GetMessages(s32 key, void *out) {
    ScriptVariant arr;
    ScriptVariant t0;
    ScriptVariant t1;
    ScriptVariant t2;
    ScriptVariant t3;
    ScriptVariant t4;
    BOOL ret = FALSE;
    s32 n = 0;
    s32 i;
    s32 idx;
    for (i = 0; i < 16; i++) {
        ScriptMessage *e = &sMessages[i];
        if (e->message != 0 && (e->target == 0 || e->target == key)) {
            n++;
        }
    }
    if (n != 0) {
        idx = 0;
        arr.value = 0;
        arr.type = 0;
        ScriptArrayType_CreateArray((UnkObj_0206ceb4 *)((u8 *)&gScriptArrayType), &arr, n * 5);
        for (i = 0; i < 16; i++) {
            ScriptMessage *e = &sMessages[i];
            if (e->message != 0 && (e->target == 0 || e->target == key)) {
                t0.value = e->wantsReply;
                t0.type = 3;
                ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&arr, idx, (s32)&t0);
                ScriptVariant_dtor((s32)&t0);
                t1.value = e->target;
                t1.type = 3;
                ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&arr, idx + 1, (s32)&t1);
                ScriptVariant_dtor((s32)&t1);
                t2.value = e->message;
                t2.type = 3;
                ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&arr, idx + 2, (s32)&t2);
                ScriptVariant_dtor((s32)&t2);
                ScriptVariant_ctorCopy(&t3, &e->value);
                ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&arr, idx + 3, (s32)&t3);
                ScriptVariant_dtor((s32)&t3);
                t4.value = e->sender;
                t4.type = 3;
                ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&arr, idx + 4, (s32)&t4);
                ScriptVariant_dtor((s32)&t4);
                idx += 5;
                if (e->target != 0) {
                    e->message = 0;
                    ScriptVariant_Assign((u8 *)&e->value, (u8 *)&kScriptNil);
                }
            }
        }
        ScriptVariant_Assign(out, (u8 *)&arr);
        ret = TRUE;
        ScriptVariant_dtor((s32)&arr);
    }
    return ret;
}

BOOL ScriptManager_Reply(u32 key, void *v) {
    s32 i;
    for (i = 0; i < 6; i++) {
        UnkEnt_0204b48c *e = sScriptSlotPtrs[i];
        if (e->f0 == key && e->f3c == 0) {
            e->f3c = 1;
            ScriptVariant_Assign(e->f40, v);
            return TRUE;
        }
    }
    return FALSE;
}

void ScriptManager_Init(void) {
    s32 i;
    s32 j;
    (*(u32 *)&sScriptManager) = 0;
    for (i = 0; i < 6; i++) {
        ((UnkPool_0204b4c8 *)sScriptSlots)[i].f0 = 0;
        ((UnkPool_0204b4c8 *)sScriptSlots)[i].f4 = 1;
        sScriptSlotPtrs[i] = (UnkEnt_0204b48c *)&((UnkPool_0204b4c8 *)sScriptSlots)[i];
    }
    (*(UnkHdr_0204b4c8 *)&sScriptAsset).f0 = 0;
    (*(UnkHdr_0204b4c8 *)&sScriptAsset).f4 = 0;
    (*(UnkHdr_0204b4c8 *)&sScriptAsset).fc = 0;
    for (j = 0; j < 16; j++) {
        sPostedMessages[j].message = 0;
        ScriptVariant_Assign(((u8 *)&sPostedMessages[j].value), ((u8 *)&kScriptNil));
        sMessages[j].message = 0;
        ScriptVariant_Assign(((u8 *)&sMessages[j].value), ((u8 *)&kScriptNil));
    }
    ScriptHeap_Create();
}

void ScriptManager_Shutdown(void) {
    ScriptHeap_FreeBuffer();
}

BOOL ScriptManager_LoadPackage(const char *a, const char *b) {
    void *r;
    NameHash h1;
    NameHash h2;
    h1.hash = NameHash_FromString(&h1, a);
    sScriptManager.f4 = h1;
    h2.hash = NameHash_FromString(&h2, b);
    sScriptManager.f10 = h2;
    if (!ResourceManager_IsPackageLoaded(gResourceManager, data_02118484)) {
        ResourceManager_LoadPackage(gResourceManager, data_02118484, a);
    }
    r = ResourceManager_GetResource(gResourceManager, data_02118484, data_02118490);
    if (r == NULL) {
        return FALSE;
    }
    sScriptManager.f0 = r;
    return ScriptLibrary_AddPackage(&data_02118498, r);
}

BOOL ScriptManager_Unload(void) {
    s32 i;
    s32 j;
    s32 k;
    for (i = 0; i < 6; i++) {
        s32 a;
        j = 0;
        a = ((UnkObj_0204b5c4 * *)sScriptSlotPtrs)[i]->f0;
        for (; j < 6; j++) {
            s32 b = ((UnkObj_0204b5c4 * *)sScriptSlotPtrs)[j]->f0;
            if (a == b) {
                for (k = 0; k < 16; k++) {
                    ScriptMessage *e = &sMessages[k];
                    if (e->message != 0 && e->target == b) {
                        e->message = 0;
                        ScriptVariant_Assign((u8 *)&e->value, (u8 *)&kScriptNil);
                    }
                }
                ScriptThread_Stop(((UnkObj_0204b5c4 * *)sScriptSlotPtrs)[j]->f8, 0);
                ((UnkObj_0204b5c4 * *)sScriptSlotPtrs)[j]->f0 = 0;
            }
        }
    }
    if ((*(void * *)&sScriptManager) != NULL) {
        ScriptLibrary_RemovePackage((UnkTree_w15 *)((u8 *)&data_02118498), (*(void * *)&sScriptManager));
        ((void (*)(void *, u32, s32))ResourceManager_ReleaseResource)(gResourceManager, (*(u32 *)&data_02118484), (*(s32 *)&data_02118490));
        if (((BOOL (*)(void *, u32))ResourceManager_IsPackageLoaded)(gResourceManager, (*(u32 *)&data_02118484))) {
            ((void (*)(void *, u32))ResourceManager_UnloadPackage)(gResourceManager, (*(u32 *)&data_02118484));
        }
        (*(void * *)&sScriptManager) = NULL;
    }
    return TRUE;
}

void *ScriptManager_StartByKey(u32 key, u32 x) {
    void *r;
    s32 i;
    r = ScriptLibrary_Find((ScriptLibrary *)((u8 *)&data_02118498), key);
    for (i = 0; i < 6; i++) {
        UnkEnt_0204b6a0 *e = ((UnkEnt_0204b6a0 *volatile *)sScriptSlotPtrs)[i];
        if (e->f0 == 0) {
            e->f0 = key;
            ((UnkEnt_0204b6a0 *volatile *)sScriptSlotPtrs)[i]->f4 = x;
            ScriptThread_SetProgram((s32)((UnkEnt_0204b6a0 *volatile *)sScriptSlotPtrs)[i]->f8, r, 1);
            e = ((UnkEnt_0204b6a0 *volatile *)sScriptSlotPtrs)[i];
            if (ScriptThread_Start((ScriptThread *)e->f8, (s32)e)) {
                ScriptThread_Stop(((UnkEnt_0204b6a0 *volatile *)sScriptSlotPtrs)[i]->f8, 0);
                ((UnkEnt_0204b6a0 *volatile *)sScriptSlotPtrs)[i]->f0 = 0;
            } else {
                sScriptManager.f14 = i;
            }
            return ((UnkEnt_0204b6a0 *volatile *)sScriptSlotPtrs)[i]->f8;
        }
    }
    return NULL;
}

void ScriptManager_Start(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)())strlen)();
    s32 t1 = Hash_Lookup2((const u8 *)p0, t0, 0x4c11db7);
    ScriptManager_StartByKey(t1, p1);
}

void ScriptManager_Stop(u32 key) {
    s32 j;
    s32 i;
    u32 k;
    for (j = 0; j < 6; j++) {
        k = ((UnkEnt_0204b730 * *)sScriptSlotPtrs)[j]->f0;
        if (key == k) {
            for (i = 0; i < 16; i++) {
                ScriptMessage *d = &sMessages[i];
                if (d->message != 0 && d->target == k) {
                    d->message = 0;
                    ScriptVariant_Assign(((u8 *)&d->value), ((u8 *)&kScriptNil));
                }
            }
            ScriptThread_Stop(((UnkEnt_0204b730 * *)sScriptSlotPtrs)[j]->f8, 0);
            ((UnkEnt_0204b730 * *)sScriptSlotPtrs)[j]->f0 = 0;
        }
    }
}

BOOL ScriptManager_IsRunning(u32 key) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (key == sScriptSlotPtrs[i]->f0) {
            return TRUE;
        }
    }
    return FALSE;
}

void ScriptManager_SetPaused(s32 p0) {
    *(u32 *)((u8 *)((u8 *)&sScriptManager) + 0x8) = p0;
}

void ScriptManager_UpdateAssetLoad(void) {
    if (*(u32 *)((u8 *)((u8 *)&sScriptAsset) + 0x4) == 1) {
        s32 t0 = UiPackageManager_FinishLoad(gUiPackageManager, (UnkRes_020655c8 *)*(u32 *)((u8 *)((u8 *)&sScriptAsset) + 0xc));
        if (t0 != 0) {
            *(u32 *)((u8 *)((u8 *)&sScriptAsset) + 0x4) = 2;
        }
    }
}

BOOL ScriptManager_IsAssetLoading(const char *s) {
    u32 crc;
    s32 i;
    crc = Hash_Lookup2(s, strlen(s), 0x04c11db7);
    for (i = 0; i < 1; i++) {
        if (crc == ((UnkEnt_0204b7f8 *)&sScriptAsset)[i].f0 && ((UnkEnt_0204b7f8 *)&sScriptAsset)[i].f4 == 1) {
            return TRUE;
        }
    }
    return FALSE;
}

void ScriptManager_Update(void) {
    s32 j;
    u32 k;
    s32 i;
    ScriptManager_DeliverMessages();
    for (j = 0; j < 6; j++) {
        if (((UnkEnt_0204b834 * *)sScriptSlotPtrs)[j]->f0 != 0 && ((*(UnkG_0204b834 *)&sScriptManager).f8 == 0 || ((UnkEnt_0204b834 * *)sScriptSlotPtrs)[j]->f4 != 1) &&
            ScriptThread_Update((ScriptThread *)((UnkEnt_0204b834 * *)sScriptSlotPtrs)[j]->f8, (s32)((UnkEnt_0204b834 * *)sScriptSlotPtrs)[j])) {
            k = ((UnkEnt_0204b834 * *)sScriptSlotPtrs)[j]->f0;
            for (i = 0; i < 16; i++) {
                ScriptMessage *d = &sMessages[i];
                if (d->message != 0 && d->target == k) {
                    d->message = 0;
                    ScriptVariant_Assign(((u8 *)&d->value), ((u8 *)&kScriptNil));
                }
            }
            ScriptThread_Stop(((UnkEnt_0204b834 * *)sScriptSlotPtrs)[j]->f8, 0);
            ((UnkEnt_0204b834 * *)sScriptSlotPtrs)[j]->f0 = 0;
        }
    }
    for (i = 0; i < 16; i++) {
        ScriptMessage *d = &sMessages[i];
        if (d->message != 0 && d->target == 0) {
            d->message = 0;
            ScriptVariant_Assign(((u8 *)&d->value), ((u8 *)&kScriptNil));
        }
    }
}

BOOL ScriptManager_LoadAsset(const char *name, s32 mode) {
    u32 h = Hash_Lookup2(name, strlen(name), 0x04c11db7);
    s32 i;
    if (mode == 1) {
        UnkEnt_0204b8f4 *e = ((UnkEnt_0204b8f4 *)&sScriptAsset);
        if (e->f8 == 1 && e->fc != 0 && UiPackageManager_FinishLoad(gUiPackageManager, (UnkRes_020655c8 *)e->fc)) {
            UiPackageManager_Unload(gUiPackageManager, (UnkRes_02065740 **)&e->fc);
            e->fc = 0;
            e->f0 = 0;
            e->f4 = 0;
            e->f8 = 0;
        }
        Heap_Reset(1);
    }
    for (i = 0; i < 1; i++) {
        if (h == ((UnkEnt_0204b8f4 *)&sScriptAsset)[i].f0) {
            return FALSE;
        }
    }
    for (i = 0; i < 1; i++) {
        if (((UnkEnt_0204b8f4 *)&sScriptAsset)[i].f0 == 0) {
            Heap_Push(mode);
            ((UnkEnt_0204b8f4 *)&sScriptAsset)[i].f0 = h;
            data_021184cc[i].f0 = 0;
            data_021184d0[i].f0 = mode;
            data_021184d4[i].f0 = (s32)UiPackageManager_Load(gUiPackageManager, name, (const char *)ScreenManager_GetLanguageSuffix(gScreenManager));
            UiPackageManager_FinishLoad(gUiPackageManager, (UnkRes_020655c8 *)data_021184d4[i].f0);
            data_021184cc[i].f0 = 1;
            Heap_Pop();
            return TRUE;
        }
    }
    return FALSE;
}
#pragma thumb reset

