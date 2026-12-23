// cc: 2.0/sp2p3
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "libs/Mobiclip/Mods/ModsDecoder.h"
#include "engine/Movie/Movie.h"

struct UnkObj_0205fcb4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void v6();
};

struct UnkStruct_0205fcb4_ModsDecoder_Shutdown {
    UnkObj_0205fcb4 *f0;
    u8 pad4[0x34 - 4];
    void *f34;
    u8 pad38[0x58 - 0x38];
    void *f58;
    void **f5c;
    void **f60;
    void *f64;
    void *f68;
    void *f6c;
    void *f70[2];
    u8 pad78[0x94 - 0x78];
    void *f94;
    u8 pad98[0xa4 - 0x98];
    u32 fa4;
};

extern "C" {

static inline void Free_0205fcb4(void **pp) {
    if (*pp != NULL) {
        ((void (*)(void *))Movie_Free)(*pp);
    }
    *pp = 0;
}

void ModsDecoder_Shutdown(UnkStruct_0205fcb4_ModsDecoder_Shutdown *p) {
    s32 i;
    if (p->f0 != NULL) {
        p->f0->v6();
        if (p->f0 != NULL) {
            p->f0->v1();
        }
    }
    ((void (*)(void *))Movie_Free)(p->f34);
    if (p->f5c != NULL) {
        for (i = 0; i < p->fa4; i++) {
            ((void (*)(void *))Movie_Free)(p->f5c[i]);
        }
        ((void (*)(void *))Movie_Free)(p->f5c);
    }
    if (p->f60 != NULL) {
        for (i = 0; i < p->fa4; i++) {
            ((void (*)(void *))Movie_Free)(p->f60[i]);
        }
        ((void (*)(void *))Movie_Free)(p->f60);
    }
    if (p->f64 != NULL) {
        ((void (*)(void *))Movie_Free)(p->f64);
    }
    if (p->f68 != NULL) {
        ((void (*)(void *))Movie_Free)(p->f68);
    }
    if (p->f6c != NULL) {
        ((void (*)(void *))Movie_Free)(p->f6c);
    }
    for (i = 0; i < 2; i++) {
        Free_0205fcb4(&p->f70[i]);
    }
    if (p->f94 != NULL) {
        ((void (*)(void *))Movie_Free)(p->f94);
    }
    if (p->f58 != NULL) {
        ((void (*)(void *))Movie_Free)(p->f58);
    }
    p->f0 = 0;
    p->f5c = 0;
    p->f60 = 0;
    p->f68 = 0;
    p->f6c = 0;
    p->f64 = 0;
    p->f58 = 0;
    p->f94 = 0;
}

}
