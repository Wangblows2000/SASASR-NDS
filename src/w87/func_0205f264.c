// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkVoice_0205f264 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void v06(u16 v);
    virtual void v07(s32 *p);
    virtual void v08();
    virtual void v09(s32 *p);
    virtual void v0a(); virtual void v0b(); virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(s32 a);
    virtual void v18(); virtual void v19(); virtual void v1a();
    virtual void v1b(void *p);
    virtual void v1c();
};

struct UnkEnt_0205f264 {
    u32 f0;
    s32 f4;
};

struct UnkReader_0205f264 {
    u32 f0;
};

struct UnkStruct_0205f264 {
    UnkVoice_0205f264 *f0;
    void *f4;
    s32 state;
    void *fc;
    void *f10;
    u32 f14;
    UnkEnt_0205f264 q[6];
    u32 count;
    UnkReader_0205f264 reader;
    u8 pad50[0x18];
    u32 f68;
    const char *f6c;
    const char *f70;
    void *f74;
    void *f78;
    u8 f7c;
};

extern "C" {

BOOL func_02005374(UnkReader_0205f264 *r, UnkEnt_0205f264 *e);
s32 func_02005468(UnkReader_0205f264 *r, void *dst, u32 len);
void func_02005620(UnkReader_0205f264 *r);
void func_0205718c(void *p, s32 a, u32 n);
void func_02059fd8(void *mgr, void *a, void *buf, u32 len);
s32 func_02057ce4(void *mgr, UnkVoice_0205f264 **out);
void *func_02058150(void *mgr, const char *name);
void func_02058e7c(void *o, u16 v, s32 n);
void func_0205966c(UnkVoice_0205f264 *v, s32 mode);
void func_020595ac(UnkVoice_0205f264 *v, void *x);
s32 func_02058a54(UnkVoice_0205f264 *v);
void func_02057d74(void *mgr, UnkVoice_0205f264 *v);

static inline void Pop_0205f264(UnkStruct_0205f264 *p) {
    u32 i;
    for (i = 0; i < p->count - 1; i++) {
        p->q[i] = p->q[i + 1];
    }
    p->count--;
}

void func_0205f264(UnkStruct_0205f264 *p) {
    if (p->f7c == 1) {
        return;
    }
    switch (p->state) {
    case 0:
        if (p->count == 0 || p->q[0].f4 == -1) {
            break;
        }
        if (func_02005374(&p->reader, &p->q[0])) {
            u32 n = p->f68 = p->reader.f0;
            if (n != 0 && n <= p->f14) {
                func_0205718c(p->f10, 0, p->f14);
                if (func_02005468(&p->reader, p->f10, p->f68)) {
                    p->state = 1;
                    return;
                }
            }
            func_02005620(&p->reader);
        }
        Pop_0205f264(p);
        return;
    case 1:
        func_02005620(&p->reader);
        func_02059fd8(p->fc, p->f4, p->f10, p->f68);
        p->state = 2;
        return;
    case 2:
        if (func_02057ce4(p->fc, &p->f0) == 0) {
            p->state = 3;
        }
        return;
    case 3: {
        s32 vol;
        s32 pan;
        p->f74 = func_02058150(p->fc, p->f6c);
        p->f78 = func_02058150(p->fc, p->f70);
        if (p->f78 != NULL) {
            func_02058e7c(p->f78, 0x4b0, 3);
        }
        func_0205966c(p->f0, 0);
        p->f0->v1b(p->f4);
        func_020595ac(p->f0, p->f74);
        p->f0->v06(0);
        vol = 0x1000;
        p->f0->v07(&vol);
        pan = 0;
        p->f0->v09(&pan);
        p->f0->v17(0);
        p->f0->v0d();
        p->state = 4;
        return;
    }
    case 4: {
        s32 st = func_02058a54(p->f0);
        if (st == 4) {
            return;
        }
        if (st == 3) {
            return;
        }
        p->f0->v0e();
        p->f0->v1c();
        func_02057d74(p->fc, p->f0);
        p->f0 = 0;
        p->state = 5;
        return;
    }
    case 5:
        if (p->count != 0) {
            Pop_0205f264(p);
        }
        if (p->count == 0 && p->f78 != NULL) {
            func_02058e7c(p->f78, 0, 5);
        }
        p->state = 0;
        break;
    }
}

}

#pragma thumb reset
