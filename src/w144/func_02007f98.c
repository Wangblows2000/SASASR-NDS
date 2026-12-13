// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkItem_02007f98 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void SetVisible(BOOL on);
};

typedef struct {
    u8 pad0[0x40];
    s32 count;
    u8 pad44[4];
    UnkItem_02007f98 **items;
} UnkOwner_02007f98;

typedef struct { u32 v; } UnkHash_02007f98;

typedef struct {
    u32 text;
    s32 kind;
    s32 time;
} UnkMsg_02007f98;

typedef struct {
    UnkOwner_02007f98 *owner;
    UnkMsg_02007f98 queue[4];
    s32 numQueued;
    s32 head;
    s32 timer;
    u8 f40;
    u8 f41;
    u8 pad42[2];
    s32 state;
    u8 f48[8];
    char buf[0x80];
} UnkObj_02007f98;

typedef struct {
    u8 pad0[0x77c];
    s32 f77c;
} UnkG_02007f98;

extern "C" {
extern u8 data_02118c0c[];
extern u32 data_02103224[];
extern void *data_027e018c;
extern UnkG_02007f98 *data_027e006c;

void func_02064b84(void *, u32, s32);
void func_02064ac0(void *, u32, u32, u32, s32, s32);
void func_02064c18(void *, u32, u32);
void func_02064bf8(void *, u32, void *);
const char *func_02064ca4(void *, u32, u32);
BOOL func_02064b60(void *, u32);
void *func_02043154(void *);
const u16 *func_020417f0(void *, s32);
void func_02007f98(UnkObj_02007f98 *o);
}

#pragma thumb on

static inline void SetVisible_02007f98(UnkOwner_02007f98 *p, BOOL on)
{
    s32 i;
    for (i = 0; i < p->count; i++) {
        if (p->items[i] != 0)
            p->items[i]->SetVisible(on);
    }
}

static inline void FormatA_02007f98(char *dst, char *end, const char *fmt, const char *arg)
{
    if (fmt == NULL || dst == NULL)
        return;
    while (*fmt != 0) {
        if (fmt[0] == '{' && fmt[1] == '0' && fmt[2] == '}') {
            while (*arg != 0) {
                *dst = *arg++;
                if (dst < end)
                    dst++;
            }
            fmt += 3;
        } else {
            *dst = *fmt++;
            if (dst < end)
                dst++;
        }
    }
    *dst = 0;
}

static inline void FormatW_02007f98(char *dst, char *end, const char *fmt, const u16 *arg)
{
    if (fmt == NULL || dst == NULL)
        return;
    while (*fmt != 0) {
        if (fmt[0] == '{' && fmt[1] == '0' && fmt[2] == '}') {
            while (*arg != 0) {
                *dst = *arg++;
                if (dst < end)
                    dst++;
            }
            fmt += 3;
        } else {
            *dst = *fmt++;
            if (dst < end)
                dst++;
        }
    }
    *dst = 0;
}

void func_02007f98(UnkObj_02007f98 *o)
{
    UnkHash_02007f98 text;
    s32 kind;
    s32 time;
    BOOL found;
    switch (o->state) {
    case 0: {
        found = FALSE;
        if (o->numQueued > 0) {
            s32 idx = o->head;
            found = TRUE;
            text.v = o->queue[idx].text;
            kind = o->queue[idx].kind;
            time = o->queue[idx].time;
            idx++;
            o->head = idx;
            if (idx == 4)
                o->head = 0;
            o->numQueued--;
        } else if (o->f40) {
            text.v = 0x939e2c68;
            found = TRUE;
            kind = -1;
            time = -1;
            o->f41 = 1;
        }
        if (!found)
            break;
        o->timer = time;
        if (kind == -1) {
            func_02064bf8(data_02118c0c, 0xaba5b170, 0);
            func_02064c18(data_02118c0c, 0xaba5b170, text.v);
        } else {
            if (kind >= 0) {
                const char *arg = func_02064ca4(data_02118c0c, 0x81b5abbd, data_02103224[kind]);
                char *dst = o->buf;
                char *end = &o->buf[sizeof(o->buf) - 1];
                o->buf[0] = 0;
                FormatA_02007f98(dst, end, func_02064ca4(data_02118c0c, 0x81b5abbd, text.v), arg);
                func_02064bf8(data_02118c0c, 0xaba5b170, o->f48);
            } else if (kind < -90) {
                const u16 *arg = func_020417f0(func_02043154(data_027e018c), kind + 100);
                char *dst = o->buf;
                char *end = &o->buf[sizeof(o->buf) - 1];
                o->buf[0] = 0;
                FormatW_02007f98(dst, end, func_02064ca4(data_02118c0c, 0x81b5abbd, text.v), arg);
                func_02064bf8(data_02118c0c, 0xaba5b170, o->f48);
            }
        }
        func_02064b84(data_02118c0c, 0x0b8b652e, 1);
        func_02064ac0(data_02118c0c, 0x0b8b652e, 0x87ea5032, 0xd5af5591, 0, 1);
        o->state = 1;
        SetVisible_02007f98(o->owner, TRUE);
        return;
    }
    case 1:
        if (func_02064b60(data_02118c0c, 0x0b8b652e)) {
            o->state = 2;
            return;
        }
        break;
    case 2: {
        BOOL done = FALSE;
        if (--o->timer == 0)
            done = TRUE;
        if (data_027e006c->f77c == 3)
            done = TRUE;
        if (o->f41 && (!o->f40 || o->numQueued > 0))
            done = TRUE;
        if (done) {
            o->f41 = 0;
            func_02064ac0(data_02118c0c, 0x0b8b652e, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
            o->state = 3;
            SetVisible_02007f98(o->owner, FALSE);
            return;
        }
        break;
    }
    case 3:
        if (func_02064b60(data_02118c0c, 0x0b8b652e))
            o->state = 0;
        break;
    }
}

#pragma thumb reset
