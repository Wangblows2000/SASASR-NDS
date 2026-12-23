#ifndef W19_GROUP_H
#define W19_GROUP_H
/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */
#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif
void *UiObjectRegistry_Find(void *reg, u32 key);
void UiObjectRegistry_Create(void *reg, u32 key, u32 b, s32 mode);
void UiObjectRegistry_Destroy(void *reg, u32 key);
void *UiKeyframeTrack_GetKeyframe(void *tbl, u32 idx);
extern u8 gUiObjects[];
#ifdef __cplusplus
}

struct W19Child {
    virtual void c00();
    virtual void c01();
    virtual void c02();
    virtual void c03();
    virtual void Set(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f); /* slot 4 (0x10) */
    virtual void c05();
    virtual void c06();
    virtual void c07();
    virtual void Stop(); /* slot 8 (0x20) */
    virtual void Start(); /* slot 9 (0x24) */
    virtual void c10();
    virtual void c11();
    virtual void Pause(); /* slot 12 (0x30) */
    virtual void Resume(); /* slot 13 (0x34) */
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void SetA(u32 a); /* slot 18 (0x48) */
    virtual void SetB(u32 a); /* slot 19 (0x4c) */
    virtual void c20();
    virtual void c21();
    virtual void c22();
    virtual void c23();
    virtual void c24();
    virtual void c25();
    virtual void c26();
    virtual s32 GetSize(); /* slot 27 (0x6c) */
    virtual void Fail(); /* slot 28 (0x70) */
    virtual void c29();
    virtual void c30();
    virtual void c31();
    virtual void Reset(); /* slot 32 (0x80) */
    virtual void Notify(u32 a, u32 b); /* slot 33 (0x84) */
    virtual void SetParam(u32 a); /* slot 34 (0x88) */
    virtual void Hide(); /* slot 35 (0x8c) */
    virtual void c36();
    virtual void Update(); /* slot 37 (0x94) */
    u8 pad4[0xd4];
    void *fd8;
    u8 paddc[0x18];
    W19Child *ff4;
};

struct W19GroupRes {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u8 pad10[0xc];
    u32 count;
    u32 *keys;
};

struct W19Copy {
    u32 f0;
    u32 f4;
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u16 f1c;
    u16 f1e;
    u32 f20;
    u32 f24;
};

struct W19GroupFd0 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
};

struct W19Group {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};
#endif

#endif
