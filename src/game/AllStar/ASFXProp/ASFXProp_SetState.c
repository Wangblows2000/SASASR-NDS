// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    void *f10;
    u8 pad14[0x64];
    void *f78;
} UnkSub_0203b75c;

typedef struct {
    s32 v;
    s32 pad;
} UnkTab_0203b75c;

struct UnkStruct_0203b75c {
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
    u8 pad4[0x3c];
    UnkSub_0203b75c *f40;
    u8 pad44[0x10];
    void *snd[7];
    void *next[7];
    s32 f8c;
    void *f90;
    s32 f94;
    s32 f98;
};

extern "C" {
extern UnkTab_0203b75c kAsfxOnTiming[];
extern UnkTab_0203b75c kAsfxOffTiming[];
void AnimPlayer_Play(void *, void *, int, int, int, int);

static inline void Start(UnkStruct_0203b75c *p, void *snd, int mode, int which) {
    void *n;
    if (snd != NULL) {
        AnimPlayer_Play(p->f40->f10, snd, mode, 0x1000, 0, 0);
        p->v14(1);
        n = p->next[which];
        if (n != NULL) {
            p->f8c = 0;
            p->f90 = n;
            p->f40->f78 = &p->f8c;
        }
    }
}

void ASFXProp_SetState(UnkStruct_0203b75c *p, int state) {
    void *s;
    switch (state) {
    case 0:
        s = p->snd[0];
        if (s == NULL) break;
        if (kAsfxOnTiming[p->f98].v == 1) Start(p, s, 2, 0);
        break;
    case 1:
        s = p->snd[0];
        if (s == NULL) break;
        if (kAsfxOnTiming[p->f98].v == 2) Start(p, s, 2, 0);
        break;
    case 5:
        s = p->snd[1];
        if (s != NULL) {
            if (kAsfxOffTiming[p->f98].v == 1) Start(p, s, 2, 1);
        } else {
            p->v14(0);
        }
        break;
    case 6:
        s = p->snd[1];
        if (s == NULL) break;
        if (kAsfxOffTiming[p->f98].v == 2) Start(p, s, 2, 1);
        break;
    case 2:
        s = p->snd[2];
        if (s != NULL) {
            Start(p, s, 1, 2);
        } else {
            p->v14(0);
        }
        break;
    case 3:
        Start(p, p->snd[3], 2, 3);
        break;
    case 4:
        Start(p, p->snd[4], 2, 4);
        break;
    case 7:
        s = p->snd[5];
        if (s != NULL) {
            if (p->f94 != 7) Start(p, s, 1, 5);
        } else {
            state = 2;
        }
        break;
    case 8:
        s = p->snd[6];
        if (s != NULL) {
            if (p->f94 != 8) Start(p, s, 1, 6);
        } else {
            state = 2;
        }
        break;
    }
    p->f94 = state;
}
}

#pragma thumb reset
