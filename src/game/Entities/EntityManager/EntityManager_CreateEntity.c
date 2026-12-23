// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_0200f174 {
    u32 v;
    bool operator==(const Hash_0200f174 &o) const { return v == o.v; } /* bool, not BOOL */
};
struct Id_0200f174 { s32 v; };

struct Item_0200f174 {
    virtual void v0();
    virtual void Delete();
    virtual void v2();
    virtual BOOL Init(void *arg);
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual BOOL Check();
    u8 pad4[0x44 - 4];
    s32 id;
};

struct Ent_0200f174 {
    Hash_0200f174 key;
    Item_0200f174 *(*create)(void);
    u32 f8;
    Hash_0200f174 GetKey() const { return key; }
};

struct Factory_0200f174 {
    s32 nextId;
    Ent_0200f174 ents[48];
    s32 nEnts;
    Item_0200f174 *items[256];
    s32 nItems;
};

extern "C" Item_0200f174 *EntityManager_CreateEntity(Factory_0200f174 *o, Hash_0200f174 key, Id_0200f174 id, void *arg);

static inline s32 Find_0200f174(Factory_0200f174 *o, const Hash_0200f174 &key)
{
    s32 i;
    for (i = 0; i < o->nEnts; i++) {
        if (o->ents[i].GetKey() == key) {
            return i;
        }
    }
    return -1;
}

#pragma thumb on

Item_0200f174 *EntityManager_CreateEntity(Factory_0200f174 *o, Hash_0200f174 key, Id_0200f174 id, void *arg)
{
    s32 i = Find_0200f174(o, key);
    Id_0200f174 d = id;
    Item_0200f174 *it;

    if (d.v == -1) {
        d.v = o->nextId++;
    }
    it = o->ents[i].create();
    it->id = d.v;
    if (it->Init(arg)) {
        o->items[o->nItems] = it;
        o->nItems++;
    } else {
        if (it != 0) {
            it->Delete();
        }
        it = 0;
    }
    if (it != 0 && !it->Check()) {
        o->nItems--;
        if (o->items[o->nItems] != 0) {
            o->items[o->nItems]->Delete();
        }
        return 0;
    }
    return it;
}

#pragma thumb reset
