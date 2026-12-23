// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#pragma thumb on

struct Hash_020344d8 {
    u32 v;
};
extern "C" void NameHash_FromStringNoCase(Hash_020344d8 *out, const s8 *s);

struct Rec_020344d8 {
    s8 name[0x14];
    u32 f14;
    u32 f18;
    u32 f1c;
    u8 b20;
};

struct Ref_020344d8 {
    u32 a;
    u32 b;
};

template <class V> struct Ent_020344d8 {
    Hash_020344d8 key;
    V val;
    Ent_020344d8() {}
    Ent_020344d8 &operator=(const Ent_020344d8 &o) { key = o.key; val = o.val; return *this; }
};

struct Ref2_020344d8 : Ref_020344d8 {
    Ref2_020344d8() {}
    Ref2_020344d8(u32 x, u32 y) { a = x; b = y; }
    Ref2_020344d8 &operator=(const Ref2_020344d8 &o) { a = o.a; b = o.b; return *this; }
};

template <class V> struct Map_020344d8 {
    s32 n;
    u32 cap;
    Ent_020344d8<V> *tab;
    BOOL Search(Hash_020344d8 key, s32 *outIdx) {
        s32 hi;
        s32 lo;
        s32 mid;
        if (n == 0) {
            *outIdx = 0;
        } else {
            hi = n - 1;
            lo = 0;
            while (lo <= hi) {
                mid = (lo + hi) / 2;
                if (key.v > tab[mid].key.v) {
                    lo = mid + 1;
                } else if (key.v < tab[mid].key.v) {
                    hi = mid - 1;
                } else {
                    *outIdx = mid;
                    return TRUE;
                }
            }
            *outIdx = lo;
        }
        return FALSE;
    }

    void Insert(Hash_020344d8 key, const V &val) {
        s32 ix;
        Search(key, &ix);
        int idx = ix;
        s32 i;
        Ent_020344d8<V> e;
        e.key.v = key.v;
        e.val = val;
        n++;
        for (i = n - 1; i > idx; i--) {
            tab[i] = tab[(u32)(i - 1)];
        }
        tab[idx] = e;
    }
};

// Same map; the locals of this instance are declared in another order (register allocation).
template <class V> struct MapA_020344d8 {
    s32 n;
    u32 cap;
    Ent_020344d8<V> *tab;
    BOOL Search(Hash_020344d8 key, s32 *outIdx) {
        s32 lo;
        s32 mid;
        s32 hi;
        if (n == 0) {
            *outIdx = 0;
        } else {
            hi = n - 1;
            lo = 0;
            while (lo <= hi) {
                mid = (lo + hi) / 2;
                if (key.v > tab[mid].key.v) {
                    lo = mid + 1;
                } else if (key.v < tab[mid].key.v) {
                    hi = mid - 1;
                } else {
                    *outIdx = mid;
                    return TRUE;
                }
            }
            *outIdx = lo;
        }
        return FALSE;
    }

    void Insert(Hash_020344d8 key, const V &val) {
        int i;
        s32 ix;
        Search(key, &ix);
        int idx = ix;
        Ent_020344d8<V> e;
        e.key.v = key.v;
        e.val = val;
        n++;
        for (i = n - 1; i > idx; i--) {
            tab[i] = tab[(u32)(i - 1)];
        }
        tab[idx] = e;
    }
};

struct Tbl_020344d8 {
    u32 f0;
    Map_020344d8<Rec_020344d8> m2;
    MapA_020344d8<Ref2_020344d8> m1;
};

static inline Hash_020344d8 MkHash(const s8 *s) {
    Hash_020344d8 h;
    NameHash_FromStringNoCase(&h, s);
    return h;
}

extern "C" void TrackTable_AddTrack(Tbl_020344d8 *t, const Rec_020344d8 *r) {
    t->m1.Insert(MkHash(r->name), Ref2_020344d8(r->f14, r->f18));
    // The key halves are read back through u32 pointers, which keeps their stack slots.
    s32 hi = r->f14 << 16;
    s32 lo = r->f18;
    u32 k2 = *(u32 *)&hi | *(u32 *)&lo;
    t->m2.Insert(*(Hash_020344d8 *)&k2, *r);
}

#pragma thumb reset
