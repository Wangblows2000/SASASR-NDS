#ifndef W5_MGR1F_H
#define W5_MGR1F_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif
struct UnkClass_Unit1f {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14(int);
    u8 pad4[0x45];
    u8 b49;
    u8 pad4a[6];
    s32 f50;
    u8 pad54[0xa0 - 0x54];
    s32 fa0;
};
struct UnkStruct_Mgr1f {
    UnkClass_Unit1f *units[12];
    void *res[0x15];
};
#ifdef __cplusplus
}
#endif
#endif
