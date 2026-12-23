#ifndef W17_SND59_H
#define W17_SND59_H
/* C++ only: object (vtable iSAL1_AudioManager_DS_vtable family) with a sound handle at 0x210. */
struct SndHandle_w17 {
    void *h;      /* 0x210 */
    void *f4;     /* 0x214 */
    u16 vol;      /* 0x218 */
    u8 f21a;      /* 0x21a */
};

static inline BOOL SndHandle_w17_IsActive(SndHandle_w17 *s) {
    return s->h != 0 ? TRUE : FALSE;
}

struct UnkObj59_w17 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c();
    virtual BOOL v1d(); /* 0x74 */
    u8 pad4[0x8f];
    u8 f93;
    u8 pad94[0x17c];
    SndHandle_w17 snd; /* 0x210 */
};
#endif
