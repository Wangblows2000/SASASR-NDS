// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

extern "C" {
u32 func_020e378c(const char *s);
void func_020e1294(void *dst, const void *src, u32 n);
void func_02015130(void *a, void *b, u8 c);
void func_0201fbb8(void *list);
BOOL func_0201f8dc(void *p, u32 id);
u32 func_02024a84(u32 id);
void func_0201399c(void *o, s32 idx, u32 val);
void func_020150a4(void *p, u8 *q);
void func_020132d4(void *p, s32 v);
u32 func_0201f728(u32 a, u32 b);
extern u8 *data_027e0074[];
}

struct UnkStr_020200d4 {
    char s[11];
    const char *Get() const { return s; }
    void Set(const char *src) {
        s32 len = func_020e378c(src);
        if (len > 10) {
            len = 10;
        } else if (len == 0) {
            s[0] = 0;
            return;
        }
        func_020e1294(s, src, len);
        s[len] = 0;
    }
};

struct UnkSave_020200d4 {
    u8 pad[0xc0];
    u8 arr[0x32];
    u8 f0f2;
    void Add(u32 i, u8 v) { func_02015130(this, &arr[i], v); }
};

struct UnkG_020200d4 {
    u8 pad[0x174];
    UnkSave_020200d4 save;
    u8 pad2[0xb08 - 0x174 - sizeof(UnkSave_020200d4)];
    u32 fb08;
};

extern "C" UnkG_020200d4 *data_027e0064;

struct UnkItem_020200d4 {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u8 flag;
    UnkStr_020200d4 name;
    u32 e;
    const char *GetName() const { return name.Get(); }
    void SetName(const char *src) { name.Set(src); }
};

struct UnkList_020200d4 {
    u32 count;
    UnkItem_020200d4 item[6];

    u32 GetA(u32 i) const { return i < count ? item[i].a : 0; }
    u32 GetB(u32 i) const { return i < count ? item[i].b : 0; }
    u32 GetC(u32 i) const { return i < count ? item[i].c : 0; }
    u32 GetD(u32 i) const { return i < count ? item[i].d : 0; }
    BOOL GetFlag(u32 i) const { return i < count ? item[i].flag : 0; }
    const char *GetName(u32 i) const { if (i < count) return item[i].GetName(); return 0; }
    u32 GetE(u32 i) const { return i < count ? item[i].e : 0; }
    void SetD(u32 i, u32 v) { if (i < count) item[i].d = v; }

    UnkList_020200d4 &operator=(const UnkList_020200d4 &o) {
        if (this != &o) {
            u32 i;
            count = o.count;
            for (i = 0; i < count; i++) {
                item[i].a = o.GetA(i);
                item[i].c = o.GetC(i);
                item[i].b = o.GetB(i);
                item[i].d = o.GetD(i);
                item[i].SetName(o.GetName(i));
                item[i].e = o.GetE(i);
            }
        }
        return *this;
    }

    void Copy(const UnkList_020200d4 &o, int cnt) {
        if (this != &o) {
            u32 i;
            count = cnt;
            for (i = 0; i < count; i++) {
                item[i].a = o.GetA(i);
                item[i].c = o.GetC(i);
                item[i].b = o.GetB(i);
                item[i].d = o.GetD(i);
                item[i].SetName(o.GetName(i));
                item[i].e = o.GetE(i);
            }
        }
    }
};

struct UnkObj_020200d4 {
    u8 pad0[0x24];
    UnkList_020200d4 a;      /* 0x24 */
    UnkList_020200d4 b;      /* 0xe8 */
    UnkList_020200d4 c;      /* 0x1ac */
    UnkList_020200d4 d;      /* 0x270 */
    u8 pad334[0x338 - 0x334];
    u32 f338;
    u32 f33c;
    u32 f340;
    u32 f344;
    u32 f348;
};

#pragma thumb on


static inline void Check_020200d4(UnkSave_020200d4 *s) {
    func_020150a4(s, &s->f0f2);
    if (s->f0f2 >= 10) {
        func_020132d4(s, 9);
    }
}

static inline BOOL func_020200d4_inl(void) {
    BOOL r;
    switch (data_027e0064->fb08) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 16:
        r = FALSE;
        break;
    case 12: case 13: case 14: case 15:
        r = TRUE;
        break;
    default:
        r = FALSE;
        break;
    }
    return r;
}

extern "C" u32 func_020200d4(UnkObj_020200d4 *o, BOOL arg) {
    BOOL flag;
    int n;
    u32 i;

    o->b = o->a;
    flag = func_020200d4_inl();
    n = o->a.count;
    if (o->f33c == 0) {
        o->c.Copy(o->a, n);
    } else {
        o->d = o->c;
        for (i = 0; i < n; i++) {
            u32 cd = o->c.GetD(i);
            u32 v = cd + o->a.GetD(i);
            o->c.SetD(i, v);
            if (data_027e0064->fb08 == 0 && o->f338 == 4 &&
                *(u32 *)(data_027e0074[i] + 0x834) == 0) {
                data_027e0064->save.Add(o->f340, v);
            }
        }
        func_0201fbb8(&o->c);
    }
    if (flag && arg == 0) {
        for (i = 0; i < n; i++) {
            if (o->a.GetC(i) == 0) {
                func_0201f8dc(o, o->a.GetE(i));
            }
        }
    }
    if (o->a.GetFlag(0)) {
        u32 j;
        u32 c0 = o->a.GetC(0);
        u32 id = func_02024a84(o->a.GetA(0));
        for (j = 0; j < n; j++) {
            if (id == o->a.GetA(j)) {
                if (o->a.GetC(j) > c0) {
                    o->f348++;
                }
                break;
            }
        }
    }
    if (o->f33c == 3 && o->f338 == 4 && o->a.GetFlag(0)) {
        func_0201399c(&data_027e0064->save, o->f340, (u8)o->c.GetC(0));
        Check_020200d4(&data_027e0064->save);
        {
            u32 m = func_0201f728(o->c.count, 0);
            m *= o->f338;
            u32 d = o->c.GetD(0);
            if (d == m) {
                func_020132d4(&data_027e0064->save, 7);
            }
        }
    }
    return o->f33c;
}

#pragma thumb reset
