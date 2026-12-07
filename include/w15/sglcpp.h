#ifndef W15_SGLCPP_H
#define W15_SGLCPP_H
#include <nitro/types.h>
#include "w15/sgl.h"

/* C++ view of the sub-object at +8 */
struct UnkSglSubCpp_w15 {
    virtual void v0(s32 a);
    virtual s32 v1(s32 a);
};

/* C++ view of UnkSgl_w15 for virtual calls (vptr at 0) */
struct UnkSglCpp_w15 {
    virtual s32 v00(s32 a);
    virtual void v01(); virtual void v02(); virtual void v03();
    virtual s32 v04(s32 a);
    virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13();  /* 0x4c: init */
    u8 b4;
    UnkSglSub_w15 sub;   /* 0x08 */
    u8 pad18[0xc];
    u8 f24[0x18];        /* 0x24 */
};

#endif
