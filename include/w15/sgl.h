#ifndef W15_SGL_H
#define W15_SGL_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* singleton object created by ScriptHeap_Create (0x3c bytes) */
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

extern UnkSglHolder_w15 sScriptHeap;
extern u8 sScriptHeapStorage[];
extern u8 LockedHeap_vtable[];
extern u8 Allocator_vtable[];
extern u8 data_02108960[];
extern u8 data_0210888c[];
extern u8 BlockHeap_vtable[];
extern u8 ScriptHeap_vtable[];
void *_ZnwmPv(u32 size, void *heap);
void OS_InitMutex(void *p);

static inline void SglSubInit_w15(UnkSglSub_w15 *s) {
    s->f8 = data_02108960;
    s->fc = data_0210888c;
}

static inline UnkSgl_w15 *SglCreate_w15(void) {
    UnkSgl_w15 *p = (UnkSgl_w15 *)_ZnwmPv(0x3c, sScriptHeapStorage);
    if (p) {
        p->vt = (UnkSglVt_w15 *)LockedHeap_vtable;
        p->b4 = 0;
        *(void *volatile *)&p->sub.vt = Allocator_vtable;
        SglSubInit_w15(&p->sub);
        p->sub.vt = BlockHeap_vtable;
        OS_InitMutex(p->f24);
        p->vt = (UnkSglVt_w15 *)ScriptHeap_vtable;
    }
    sScriptHeap.inst = p;
    p->vt->f4c(p);
    return p;
}

#ifdef __cplusplus
}
#endif
#endif
