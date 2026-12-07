#ifndef W15_SGL_H
#define W15_SGL_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* singleton object created by func_02053b10 (0x3c bytes) */
typedef struct UnkSglVt_w15 {
    void (*f0)(void *self, s32 a);
    u8 pad[0x4c - 4];
    void (*f4c)(void *self);
} UnkSglVt_w15;

typedef struct UnkSglSub_w15 {
    void *vt;
    u32 f4;
    void *f8;
    void *fc;
} UnkSglSub_w15;

typedef struct UnkSgl_w15 {
    UnkSglVt_w15 *vt;
    u8 b4;
    UnkSglSub_w15 sub;   /* 0x08 */
    u8 pad18[0xc];
    u8 f24[0x18];        /* 0x24 */
} UnkSgl_w15;

typedef struct UnkSglHolder_w15 {
    u32 f0;
    UnkSgl_w15 *inst;
} UnkSglHolder_w15;

extern UnkSglHolder_w15 data_02118a40;
extern u8 data_02118a80[];
extern u8 data_021088b8[];
extern u8 data_0210889c[];
extern u8 data_02108960[];
extern u8 data_0210888c[];
extern u8 data_0210a4e0[];
extern u8 data_02108910[];
void *func_02038334(u32 size, void *heap);
void func_020d72a0(void *p);

static inline void SglSubInit_w15(UnkSglSub_w15 *s) {
    s->f8 = data_02108960;
    s->fc = data_0210888c;
}

static inline UnkSgl_w15 *SglCreate_w15(void) {
    UnkSgl_w15 *p = (UnkSgl_w15 *)func_02038334(0x3c, data_02118a80);
    if (p) {
        p->vt = (UnkSglVt_w15 *)data_021088b8;
        p->b4 = 0;
        *(void *volatile *)&p->sub.vt = data_0210889c;
        SglSubInit_w15(&p->sub);
        p->sub.vt = data_0210a4e0;
        func_020d72a0(p->f24);
        p->vt = (UnkSglVt_w15 *)data_02108910;
    }
    data_02118a40.inst = p;
    p->vt->f4c(p);
    return p;
}

#ifdef __cplusplus
}
#endif
#endif
