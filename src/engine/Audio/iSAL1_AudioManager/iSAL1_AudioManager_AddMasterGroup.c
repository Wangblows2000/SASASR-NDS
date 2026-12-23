// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/obj57.h"

#pragma thumb on

struct Set_02057e00 {
    void **arr; s32 count; s32 cap; s32 cur;
    void Add(void *item);
};

struct UnkObj_02057e00 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void v29(s32 k); /* 0xa4 */
    virtual void v2a(s32 k); /* 0xa8 */
    u8 pad4[0x2c];
    Set_02057e00 set[5];  /* 0x30 */
};

extern "C" {
extern u8 data_021093d4[];
void Debug_Printf(const void *fmt, ...);
}

inline void Set_02057e00::Add(void *item) {
    s32 i;
    if (count >= cap / 4 * 3) {
        Debug_Printf(data_021093d4, count + 1, cap);
    }
    for (i = 0; i < cap; i++) {
        if (arr[i] == NULL) { arr[i] = item; count++; return; }
    }
}

extern "C" s32 iSAL1_AudioManager_AddMasterGroup(UnkObj_02057e00 *o, void *item) {
    o->v29(2);
    o->set[2].Add(item);
    o->v2a(2);
    return 0;
}

#pragma thumb reset
