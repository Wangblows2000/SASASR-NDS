// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"

#pragma thumb on
static inline BOOL HasBoth_0206d8c0(UnkNode_0206d8c0 *n) {
    BOOL r = FALSE;
    if (n->left != 0 && n->right != 0) {
        r = TRUE;
    }
    return r;
}

extern "C" BOOL ScriptGlobalTree_Remove(ScriptGlobalTree *t, UnkNode_0206d8c0 *n) {
    UnkNode_0206d8c0 **link;
    UnkNode_0206d8c0 *m;
    UnkNode_0206d8c0 *l;
    BOOL both;
    if (n == 0) {
        return FALSE;
    }
    if (n->parent != 0) {
        if (n->parent->left == n) {
            link = &n->parent->left;
        } else {
            link = &n->parent->right;
        }
    } else {
        if (t->root != (ScriptGlobal *)n) {
            return FALSE;
        }
        link = (UnkNode_0206d8c0 **)&t->root;
    }
    both = FALSE;
    if (n->left != 0 && n->right != 0) {
        both = TRUE;
    }
    if (both) {
        l = n->left;
        m = l;
        if (m != 0) {
            do {
                UnkNode_0206d8c0 *r = m->right;
                if (r == 0) {
                    break;
                }
                m = r;
            } while (m != 0);
        }
        if (m == l) {
            *link = m;
            m->parent = n->parent;
            m->right = n->right;
            if (m->right != 0) {
                m->right->parent = m;
            }
            ScriptGlobalTree_Rebalance((ScriptGlobal **)t, (ScriptGlobal *)m);
        } else {
            UnkNode_0206d8c0 *p = m->parent;
            m->parent->right = m->left;
            if (m->left != 0) {
                m->left->parent = m->parent;
            }
            *link = m;
            m->parent = n->parent;
            m->left = n->left;
            if (m->left != 0) {
                m->left->parent = m;
            }
            m->right = n->right;
            if (m->right != 0) {
                m->right->parent = m;
            }
            ScriptGlobalTree_Rebalance((ScriptGlobal **)t, (ScriptGlobal *)p);
        }
    } else {
        if (n->left != 0) {
            *link = n->left;
            n->left->parent = n->parent;
            ScriptGlobalTree_Rebalance((ScriptGlobal **)t, (ScriptGlobal *)n->parent);
        } else if (n->right != 0) {
            *link = n->right;
            n->right->parent = n->parent;
            ScriptGlobalTree_Rebalance((ScriptGlobal **)t, (ScriptGlobal *)n->parent);
        } else {
            *link = 0;
            ScriptGlobalTree_Rebalance((ScriptGlobal **)t, (ScriptGlobal *)n->parent);
        }
    }
    n->left = 0;
    n->right = 0;
    n->parent = 0;
    n->f0 = 0;
    return TRUE;
}
#pragma thumb reset
