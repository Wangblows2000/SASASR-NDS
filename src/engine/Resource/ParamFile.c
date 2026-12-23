#include <nitro/types.h>
#include "engine/Resource/ParamFile.h"
#include "engine/Core/Lookup2Hash.h"
#include "libs/MSL/common/string.h"

static inline ParamValue *W9KTab_Find(ParamRow *t, u32 key) {
    u32 i;
    for (i = 0; i < t->numValues; i++) {
        if (key == t->values[i].key) return &t->values[i];
    }
    return 0;
}

#pragma thumb on

s32 ParamRow_GetUintByKey(ParamRow *t, u32 key, s32 def) {
    ParamValue *e = W9KTab_Find(t, key);
    if (e != 0) return e->value;
    return def;
}

s32 ParamRow_GetIntByKey(ParamRow *t, u32 key, s32 def) {
    ParamValue *e = W9KTab_Find(t, key);
    if (e != 0) return e->value;
    return def;
}

s32 ParamRow_GetInt(ParamRow *t, const char *name, s32 def) {
    u32 key = Hash_Lookup2(name, strlen(name), 0x04c11db7);
    ParamValue *e = W9KTab_Find(t, key);
    if (e != 0) def = e->value;
    return def;
}

s32 ParamRow_GetFixed(ParamRow *t, const char *name, s32 def) {
    u32 key = Hash_Lookup2(name, strlen(name), 0x04c11db7);
    ParamValue *e = W9KTab_Find(t, key);
    if (e != 0) def = e->value;
    return def;
}

ParamRow *ParamTable_FindRowByKey(ParamTable *s, u32 key) {
    u32 i;
    for (i = 0; i < s->numRows; i++) {
        ParamRow *o = (ParamRow *)s->rows[i];
        if (key == o->key) return o;
    }
    return 0;
}

static inline ParamRow *W9KSet_Find(ParamTable *s, u32 key) {
    u32 i;
    for (i = 0; i < s->numRows; i++) {
        ParamRow *o = (ParamRow *)s->rows[i];
        if (key == o->key) return o;
    }
    return 0;
}

ParamRow *ParamTable_FindRow(ParamTable *s, const char *name) {
    return W9KSet_Find(s, Hash_Lookup2(name, strlen(name), 0x04c11db7));
}

void ParamTable_Relocate(ParamFile *ids, u32 base, W9KSet *s) {
    u32 n = s->count;
    u32 i;
    for (i = 0; i < n; i++) {
        W9KTab *t;
        u32 m;
        u32 j;
        s->objs[i] = (W9KTab *)(base + (u32)s->objs[i]);
        t = s->objs[i];
        m = t->count;
        for (j = 0; j < m; j++) {
            u32 k = t->ents[j].unk4;
            if (k != ids->fxType && k != ids->intType && k != ids->uintType && k == ids->stringType) {
                t->ents[j].value += base;
            }
        }
    }
}

#pragma thumb reset

static inline u32 W9_HashName(const char *s) {
    return Hash_Lookup2(s, strlen(s), 0x04c11db7);
}

#pragma thumb on

void ParamFile_ctor(ParamFile *self) {
    self->fxType = W9_HashName(data_02107c3c);
    self->stringType = W9_HashName(data_02107c40);
    self->intType = W9_HashName(data_02107c48);
    self->uintType = W9_HashName(data_02107c4c);
}

void ParamFile_Parse(W9KRoot_ParamFile_Parse *self) {
    u32 i;
    if (self->base != 0) {
        self->count = self->base->numTables;
        self->tab = self->base->tableOffsets;
        for (i = 0; i < self->count; i++) {
            self->tab[i] = (u32)((u8 *)self->base + self->tab[i]);
            ParamTable_Relocate((ParamFile *)self, (u32)self->base, (W9KSet *)self->tab[i]);
        }
    }
}

W9KNamed *ParamFile_FindTableByKey(ParamFile *self, u32 key) {
    u32 i;
    for (i = 0; i < self->numTables; i++) {
        W9KNamed *o = (W9KNamed *)self->tables[i];
        if (key == o->key) return o;
    }
    return 0;
}

static inline W9KNamed *W9KRoot_Find(ParamFile *self, u32 key) {
    u32 i;
    for (i = 0; i < self->numTables; i++) {
        W9KNamed *o = (W9KNamed *)self->tables[i];
        if (key == o->key) return o;
    }
    return 0;
}

W9KNamed *ParamFile_FindTable(ParamFile *self, const char *name) {
    return W9KRoot_Find(self, W9_HashName(name));
}

#pragma thumb reset

