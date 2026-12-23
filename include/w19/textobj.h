#ifndef W19_TEXTOBJ_H
#define W19_TEXTOBJ_H
/* Text/sprite object family around 0x02061600..0x02061a00 (vtable UiGouraudRect_vtable).
 * Lookup table at +0xd4 searched with UiKeyframeTrack_FindGouraudKeyframe / UiKeyframeTrack_FindGouraudKeyframeByFrame. */
#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 f0;
    u32 f4;
} W19TblEnt;

W19TblEnt *UiKeyframeTrack_FindGouraudKeyframe(void *tbl, u32 key);
W19TblEnt *UiKeyframeTrack_FindGouraudKeyframeByFrame(void *tbl, u32 key);
W19TblEnt *UiKeyframeTrack_FindKeyframe(void *tbl, u32 key);
void UiKeyframeTrack_EvaluateGouraud(void *tbl, void *a, void *b, u32 c, u32 d, u8 e);

#ifdef __cplusplus
}

#define W19_V4(a) virtual void g##a##_0(); virtual void g##a##_1(); virtual void g##a##_2(); virtual void g##a##_3();

struct W19TextObj {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void Set(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f); /* slot 4 (0x10) */
    virtual void v05();
    virtual void v06();
    virtual void v07();
    W19_V4(1) W19_V4(2) W19_V4(3) W19_V4(4) W19_V4(5)
    virtual void Fail(); /* slot 28 (0x70) */
    virtual void s29();
    virtual void s30();
    virtual void s31();
    W19_V4(8)
    virtual void s36();
    virtual void Update(); /* slot 37 (0x94) */

    u8 pad4[0x2c];
    u8 f30[0x1e];
    u16 f4e;
    u8 pad50[8];
    u32 f58;
    u8 pad5c[0xc];
    u32 f68;
    u8 pad6c[0x56];
    u16 fc2;
    u8 padc4[8];
    u16 fcc;
    u8 fce;
    u8 fcf;
    void *fd0;
    void *fd4;
    u8 padd8[0x44];
    u8 f11c[0x38];
    void *f154;
};
#endif

#endif
