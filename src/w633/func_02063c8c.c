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

extern u8 data_02118be8;
extern "C" UnkRes_02063c8c *func_020631d4(void *b, u32 key);
extern "C" UnkNode_02063c8c *func_02064138(UnkReg_02063c8c *t, u32 *key);
extern "C" void func_02064168(UnkReg_02063c8c *t, UnkNode_02063c8c *n);
extern "C" UnkObj_02063c8c *func_02061b64(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *func_0206623c(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *func_020668f4(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *func_0206508c(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *func_02062ff0(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *func_020642c0(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *func_020616f4(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *func_02062f28(void *, UnkRes_02063c8c *);
extern "C" UnkObj_02063c8c *func_02066f08(void *, UnkRes_02063c8c *);

#pragma always_inline on
static inline UnkRes_02063c8c *Lookup_02063c8c(u8 *data, u32 id) {
    UnkRes_02063c8c *r = func_020631d4(data + 0x2b4, id);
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
    func_02064168(t, cur);
}

static inline UnkObj_02063c8c *Find_02063c8c(UnkReg_02063c8c *t, u32 key) {
    u32 k = key;
    return static_cast<UnkObj_02063c8c *>(func_02064138(t, &k));
}

extern "C" void func_02063c8c(UnkReg_02063c8c *m, u32 id, u8 *data, u8 mode) {
    UnkObj_02063c8c *obj;
    UnkRes_02063c8c *res;
    if (m->heap == NULL) {
        return;
    }
    data_02118be8 = mode;
    res = Lookup_02063c8c(data, id);
    if (res == NULL) {
        return;
    }
    obj = 0;
    if (res->type == 0x504f5247) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? func_02061b64(p, res) : p;
        m->heap += 0x158;
    } else if (res->type == 0x54584554) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? func_0206623c(p, res) : p;
        m->heap += 0x3cc;
    } else if (res->type == 0x52545854) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? func_020668f4(p, res) : p;
        m->heap += 0x194;
    } else if (res->type == 0x53494353) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? func_0206508c(p, res) : p;
        m->heap += 0x120;
    } else if (res->type == 0x4247534d) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? func_02062ff0(p, res) : p;
        m->heap += 0x120;
    } else if (res->type == 0x54524150) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? func_020642c0(p, res) : p;
        m->heap += 0x18c;
    } else if (res->type == 0x44524f47) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? func_020616f4(p, res) : p;
        m->heap += 0x158;
    } else if (res->type == 0x504c4548) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? func_02062f28(p, res) : p;
        m->heap += 0x120;
    } else if (res->type == 0x43524e47) {
    } else if (res->type == 0x52544e50) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->heap;
        obj = p != NULL ? func_02066f08(p, res) : p;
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
