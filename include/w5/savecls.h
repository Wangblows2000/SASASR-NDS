#ifndef W5_SAVECLS_H
#define W5_SAVECLS_H
#include <w5/save.h>
#ifdef __cplusplus
extern "C" {
#endif
struct UnkClass_SaveObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual BOOL v4();
    virtual void v5();
    virtual void v6();
};
extern UnkStruct_Save *gGameData;
static inline void SaveObj_Flush(void) {
    UnkStruct_Save *s = gGameData;
    if (s->flag == 0) {
        ((UnkClass_SaveObj *)s->obj)->v6();
    }
}
static inline void SetBit(u8 *bits, int i, int n) {
    if (i < n) {
        bits[(u32)i >> 3] |= (u8)(1 << (i & 7));
    }
    SaveObj_Flush();
}
extern "C" void SaveData_CheckShopChallenges(void *p);
#ifdef __cplusplus
}
#endif
#endif
