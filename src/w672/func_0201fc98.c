#include <nitro/types.h>

typedef struct {
    s32 f0;
    u8 pad4[0x11 - 4];
    char name[0x1c - 0x11];
    u32 id;
} Entry_0201fc98;

typedef struct {
    u32 count;
    Entry_0201fc98 e[6];
} List_0201fc98;

extern u8 *data_02114d7c;
extern u8 *data_027e0064;
extern void *data_027e018c;
extern u8 *volatile data_027e0074[];
extern char data_02104fa0[];

void *func_02043154(void *);
u32 func_02041f94(void *);
BOOL func_02041f6c(void *, u32);
s32 func_020417f0(void *, u32);
void func_0201f9d4(Entry_0201fc98 *e, s32 t, BOOL flag);
s32 func_020e378c(const char *s);
void func_020e1294(void *dst, const void *src, u32 n);

#pragma thumb on
#pragma opt_strength_reduction off

static inline BOOL IsOnline_0201fc98(u8 *g)
{
    switch (*(s32 *)(g + 0xb08)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 16:
        return FALSE;
    case 12:
    case 13:
    case 14:
    case 15:
        return TRUE;
    }
    return FALSE;
}

static inline BOOL IsState15_0201fc98(u8 *g)
{
    switch (*(s32 *)(g + 0xb08)) {
    case 15:
        return TRUE;
    default:
        return FALSE;
    }
}

static inline void SetId_0201fc98(List_0201fc98 *s, u32 k, u32 id)
{
    if (k < s->count) {
        s->e[k].id = id;
    }
}

static inline void SetF0_0201fc98(List_0201fc98 *s, u32 k, s32 v)
{
    if (k < s->count) {
        s->e[k].f0 = v;
    }
}

static inline void SetInfo_0201fc98(List_0201fc98 *s, u32 k, s32 t, BOOL flag)
{
    if (k < s->count) {
        func_0201f9d4(&s->e[k], t, flag);
    }
}

static inline void SetName_0201fc98(List_0201fc98 *s, u32 k, const char *str)
{
    s32 len;
    if (k < s->count) {
        len = func_020e378c(str);
        str = data_02104fa0;
        if (len > 10) {
            len = 10;
        } else if (len == 0) {
            s->e[k].name[0] = 0;
            return;
        }
        {
            Entry_0201fc98 *e = &s->e[k];
            func_020e1294(e->name, str, len);
        }
        s->e[k].name[len] = 0;
    }
}

void func_0201fc98(void *unused, u32 n)
{
    List_0201fc98 *s;
    u32 sel;
    BOOL flag;
    u32 id;
    u32 i;
    u32 k;
    u8 *g;

    s = (List_0201fc98 *)(data_02114d7c + 0x24);
    if (n <= 6) {
        s->count = n;
    } else {
        s->count = 6;
    }
    sel = 0;
    g = data_027e0064;
    if (IsOnline_0201fc98(g)) {
        flag = IsState15_0201fc98(g);
        id = func_02041f94(func_02043154(data_027e018c));
        for (i = 0; i < n; i++) {
            if (id == *(u32 *)(data_027e0074[i] + 0xba0)) {
                sel = i;
                SetId_0201fc98(s, 0, id);
                SetF0_0201fc98(s, 0, *(s32 *)(data_027e0074[i] + 0x83c));
                if (func_02041f6c(func_02043154(data_027e018c), id)) {
                    SetInfo_0201fc98(s, 0, func_020417f0(func_02043154(data_027e018c), id), FALSE);
                } else {
                    SetName_0201fc98(s, 0, data_02104fa0);
                }
                break;
            }
        }
        k = 1;
        for (i = 0; i < n; i++) {
            if (i == sel) {
                continue;
            }
            id = *(u32 *)(data_027e0074[i] + 0xba0);
            SetId_0201fc98(s, k, id);
            SetF0_0201fc98(s, k, *(s32 *)(data_027e0074[i] + 0x83c));
            if (func_02041f6c(func_02043154(data_027e018c), id)) {
                SetInfo_0201fc98(s, k, func_020417f0(func_02043154(data_027e018c), id), flag);
            } else {
                SetName_0201fc98(s, k, data_02104fa0);
            }
            k++;
        }
    } else {
        SetId_0201fc98(s, 0, 0);
        for (i = 0; i < n; i++) {
            SetF0_0201fc98(s, i, *(s32 *)(data_027e0074[i] + 0x83c));
        }
    }
}
#pragma thumb reset
