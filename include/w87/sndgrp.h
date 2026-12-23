#ifndef W87_SNDGRP_H
#define W87_SNDGRP_H
/* Sound-group object of the 0x0205b7a0 family (C++ only): list iterator at
 * +0xac..+0xb8 (see w18/iterlist.h), per-voice parameter push inline. */
#include <nitro/types.h>

struct W87Vec { s32 x, y, z; };

struct W87Voice {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void v06(u16 v);
    virtual void v07(s32 *p);
    virtual void v08(W87Vec *a, W87Vec *b);
    virtual void v09(s32 *p);
    virtual void v0a();
    virtual void v0b(s32 *a, s32 *b);
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual s32 v17();
};

struct W87Data {
    u8 pad0[0x28];
    W87Voice *f28;
};

struct W87Node {
    W87Data *data;
    W87Node *next;
};

extern "C" {
s32 iSAL1_PlaybackItem_GetPlaybackType(W87Voice *v);
void iSAL1_PlaybackItem_SetPlaybackType(W87Voice *v, s32 mode);
void iSAL1_PlaybackItem_SetGroup(W87Voice *v, s32 x);
}

/* Push owner params (f30,f38,f40,f4c,f58,f5c,f60,f6e) to a voice. */
template <class T> static inline void W87Apply(T *o, W87Voice *s) {
    if (s != NULL) {
        if (o->f38 != iSAL1_PlaybackItem_GetPlaybackType(s)) {
            if (s->v17() == 1) {
                s->v0e();
            }
            iSAL1_PlaybackItem_SetPlaybackType(s, o->f38);
        }
        switch (o->f38) {
        case 0: {
            s32 t = o->f60;
            s->v09(&t);
            break;
        }
        case 1:
        case 2: {
            W87Vec b;
            W87Vec a;
            s32 c;
            s32 d;
            a = o->f4c;
            b = o->f40;
            s->v08(&b, &a);
            d = o->f5c;
            c = o->f58;
            s->v0b(&c, &d);
            break;
        }
        }
        s->v06(o->f6e);
        iSAL1_PlaybackItem_SetGroup(s, o->f30);
    }
}

#endif
