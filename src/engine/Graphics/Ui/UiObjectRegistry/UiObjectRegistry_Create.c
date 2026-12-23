// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on

struct UnkNode_02063c8c {
    s32 height;
    UnkNode_02063c8c *left;
    UnkNode_02063c8c *right;
    UnkNode_02063c8c *parent;
    u32 key;
};

struct UnkVBase_02063c8c {
    W20_VTABLE
};
struct UnkObj_02063c8c : UnkVBase_02063c8c, UnkNode_02063c8c {
    u8 pad18[0xce - 0x18];
    u8 bits : 6;
    u8 mode : 2;
};

struct UnkReg_02063c8c {
    UnkNode_02063c8c *root;
    u8 *heap;
};

struct UnkRes_02063c8c {
    u32 key;
    u32 type;
};

extern u8 gUiCreateScreen;
extern "C" UnkRes_02063c8c *UiObjectDefList_FindDef(void *b, u32 key);
extern "C" UnkNode_02063c8c *UiObjectRegistry_FindNode(UnkReg_02063c8c *t, u32 *key);
extern "C" void UiObjectRegistry_Rebalance(UnkReg_02063c8c *t, UnkNode_02063c8c *n);
extern "C" UnkObj_02063c8c *UiGroup_ctor(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *UiText_ctor(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *UiTexture_ctor(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *UiScissor_ctor(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *UiMessageBox_ctor(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *UiParticles_ctor(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *UiGouraudRect_ctor(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *UiHelp_ctor(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *UiPointer_ctor(void *, UnkRes_02063c8c *);

#pragma always_inline on
static inline UnkRes_02063c8c *Lookup_02063c8c(u8 *data, u32 id) {
    UnkRes_02063c8c *r = UiObjectDefList_FindDef(data + 0x2b4, id);
    return r;
}

static inline void Insert_02063c8c(UnkReg_02063c8c *t, UnkNode_02063c8c *n) {
    UnkNode_02063c8c *cur;
    n->left = 0;
    n->right = 0;
    n->parent = 0;
    n->height = 0;
    cur = t->root;
    if (cur == NULL) {
        t->root = n;
        return;
    }
    while (cur != NULL) {
        if (((!(cur->key < n->key) && !(n->key < cur->key)) ? TRUE : FALSE)) {
            return;
        }
        if (cur->key < n->key) {
            if (cur->right != NULL) {
                cur = cur->right;
            } else {
                cur->right = n;
                n->parent = cur;
                break;
            }
        } else {
            if (cur->left != NULL) {
                cur = cur->left;
            } else {
                cur->left = n;
                n->parent = cur;
                break;
            }
        }
    }
    UiObjectRegistry_Rebalance(t, cur);
}

static inline UnkObj_02063c8c *Find_02063c8c(UnkReg_02063c8c *t, u32 key) {
    u32 k = key;
    return static_cast<UnkObj_02063c8c *>(UiObjectRegistry_FindNode(t, &k));
}

extern "C" void UiObjectRegistry_Create(UnkReg_02063c8c *m, u32 id, u8 *data, u8 mode) {
    UnkObj_02063c8c *obj;
    UnkRes_02063c8c *res;
    if (m->heap == NULL) {
        return;
    }
    gUiCreateScreen = mode;
    res = Lookup_02063c8c(data, id);
    if (res == NULL) {
        return;
    }
    obj = 0;
    if (res->type == 0x504f5247) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? UiGroup_ctor(p, res) : p;
        m->heap += 0x158;
    } else if (res->type == 0x54584554) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? UiText_ctor(p, res) : p;
        m->heap += 0x3cc;
    } else if (res->type == 0x52545854) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? UiTexture_ctor(p, res) : p;
        m->heap += 0x194;
    } else if (res->type == 0x53494353) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? UiScissor_ctor(p, res) : p;
        m->heap += 0x120;
    } else if (res->type == 0x4247534d) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? UiMessageBox_ctor(p, res) : p;
        m->heap += 0x120;
    } else if (res->type == 0x54524150) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? UiParticles_ctor(p, res) : p;
        m->heap += 0x18c;
    } else if (res->type == 0x44524f47) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? UiGouraudRect_ctor(p, res) : p;
        m->heap += 0x158;
    } else if (res->type == 0x504c4548) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? UiHelp_ctor(p, res) : p;
        m->heap += 0x120;
    } else if (res->type == 0x43524e47) {
    } else if (res->type == 0x52544e50) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? UiPointer_ctor(p, res) : p;
        m->heap += 0x160;
    }
    if (obj == NULL) {
        return;
    }
    obj->key = id;
    Insert_02063c8c(m, obj);
    UnkObj_02063c8c *o = Find_02063c8c(m, id);
    if (o != NULL) {
        o->mode = mode;
        o->v02();
    }
}

#pragma thumb reset
