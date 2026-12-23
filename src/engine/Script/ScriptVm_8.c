#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"

#pragma thumb on

s32 _ZdlPv();

s32 ScriptArrayType_deletingDtor(s32 p0) {
    ScriptTypeHandler_dtorBase();
    _ZdlPv(p0);
    return (s32)p0;
}

s32 ScriptMapType_deletingDtor(s32 p0) {
    ScriptTypeHandler_dtorBase();
    _ZdlPv(p0);
    return (s32)p0;
}

void ScriptMapTree_Rebalance(ScriptMapNode **root, ScriptMapNode *n) {
    ScriptMapNode **link;
    s32 bal;
    while (n != NULL) {
        if (n->parent != NULL) {
            if (n->parent->left == n) {
                link = &n->parent->left;
            } else {
                link = &n->parent->right;
            }
        } else {
            link = root;
        }
        bal = ScriptMapTree_UpdateBalance(root, n);
        if (bal < -1 || bal > 1) {
            while (bal < -1 || bal > 1) {
                if (bal > 1) {
                    if (ScriptMapTree_UpdateBalance(root, n->left) >= 0) {
                        n = (ScriptMapNode *)ScriptMapTree_RotateRight((s32)root, (u8 *)link);
                    } else {
                        n = (ScriptMapNode *)ScriptMapTree_RotateLeftRight((s32)root, (u8 *)link);
                    }
                } else {
                    if (ScriptMapTree_UpdateBalance(root, n->right) <= 0) {
                        n = (ScriptMapNode *)ScriptMapTree_RotateLeft((s32)root, (u8 *)link);
                    } else {
                        n = (ScriptMapNode *)ScriptMapTree_RotateRightLeft((s32)root, (u8 *)link);
                    }
                }
                bal = ScriptMapTree_UpdateBalance(root, n);
            }
        }
        n = n->parent;
    }
}

s32 ScriptMapTree_RotateRight(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)p1;
    s32 t1 = *(u32 *)((u8 *)*(u32 *)p1 + 0x4);
    s32 t2 = *(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)p1 + 0x4) + 0x8);
    *(u32 *)p1 = t1;
    *(u32 *)((u8 *)t1 + 0xc) = *(u32 *)((u8 *)t0 + 0xc);
    *(u32 *)((u8 *)t1 + 0x8) = t0;
    *(u32 *)((u8 *)t0 + 0xc) = t1;
    *(u32 *)((u8 *)t0 + 0x4) = t2;
    if (t2 != 0) {
        *(u32 *)((u8 *)t2 + 0xc) = t0;
    }
    ((s32 (*)())ScriptMapTree_UpdateHeight)(p0, t0, t2, t0);
    ((s32 (*)())ScriptMapTree_UpdateHeight)(p0, t1);
    return t1;
}

s32 ScriptMapTree_RotateLeft(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)p1;
    s32 t1 = *(u32 *)((u8 *)*(u32 *)p1 + 0x8);
    s32 t2 = *(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)p1 + 0x8) + 0x4);
    *(u32 *)p1 = t1;
    *(u32 *)((u8 *)t1 + 0xc) = *(u32 *)((u8 *)t0 + 0xc);
    *(u32 *)((u8 *)t1 + 0x4) = t0;
    *(u32 *)((u8 *)t0 + 0xc) = t1;
    *(u32 *)((u8 *)t0 + 0x8) = t2;
    if (t2 != 0) {
        *(u32 *)((u8 *)t2 + 0xc) = t0;
    }
    ((s32 (*)())ScriptMapTree_UpdateHeight)(p0, t0, t2, t0);
    ((s32 (*)())ScriptMapTree_UpdateHeight)(p0, t1);
    return t1;
}

s32 ScriptMapTree_RotateLeftRight(s32 p0, u8 *p1) {
    u32 t0 = *(u32 *)p1;
    u32 t1 = *(u32 *)((u8 *)t0 + 0x4);
    u32 t2 = *(u32 *)((u8 *)t1 + 0x8);
    u32 t3 = *(u32 *)((u8 *)t2 + 0x4);
    u32 t4 = *(u32 *)((u8 *)t2 + 0x8);
    *(u32 *)p1 = t2;
    u32 t5 = *(u32 *)((u8 *)t0 + 0xc);
    *(u32 *)((u8 *)t2 + 0xc) = t5;
    *(u32 *)((u8 *)t2 + 0x4) = t1;
    *(u32 *)((u8 *)t1 + 0xc) = t2;
    *(u32 *)((u8 *)t2 + 0x8) = t0;
    *(u32 *)((u8 *)t0 + 0xc) = t2;
    *(u32 *)((u8 *)t1 + 0x8) = t3;
    if (t3 != 0) {
        *(u32 *)((u8 *)t3 + 0xc) = t1;
    }
    *(u32 *)((u8 *)t0 + 0x4) = t4;
    if (t4 != 0) {
        *(u32 *)((u8 *)t4 + 0xc) = t0;
    }
    ((s32 (*)())ScriptMapTree_UpdateHeight)(p0, t1, t1, t4);
    ((s32 (*)())ScriptMapTree_UpdateHeight)(p0, t0);
    ((s32 (*)())ScriptMapTree_UpdateHeight)(p0, t2);
    return t2;
}

s32 ScriptMapTree_RotateRightLeft(s32 p0, u8 *p1) {
    u32 t0 = *(u32 *)p1;
    u32 t1 = *(u32 *)((u8 *)t0 + 0x8);
    u32 t2 = *(u32 *)((u8 *)t1 + 0x4);
    u32 t3 = *(u32 *)((u8 *)t2 + 0x4);
    u32 t4 = *(u32 *)((u8 *)t2 + 0x8);
    *(u32 *)p1 = t2;
    u32 t5 = *(u32 *)((u8 *)t0 + 0xc);
    *(u32 *)((u8 *)t2 + 0xc) = t5;
    *(u32 *)((u8 *)t2 + 0x4) = t0;
    *(u32 *)((u8 *)t0 + 0xc) = t2;
    *(u32 *)((u8 *)t2 + 0x8) = t1;
    *(u32 *)((u8 *)t1 + 0xc) = t2;
    *(u32 *)((u8 *)t0 + 0x8) = t3;
    if (t3 != 0) {
        *(u32 *)((u8 *)t3 + 0xc) = t0;
    }
    *(u32 *)((u8 *)t1 + 0x4) = t4;
    if (t4 != 0) {
        *(u32 *)((u8 *)t4 + 0xc) = t1;
    }
    ((s32 (*)())ScriptMapTree_UpdateHeight)(p0, t0, t0, t4);
    ((s32 (*)())ScriptMapTree_UpdateHeight)(p0, t1);
    ((s32 (*)())ScriptMapTree_UpdateHeight)(p0, t2);
    return t2;
}

void ScriptGlobalTree_Rebalance(ScriptGlobal **root, ScriptGlobal *n) {
    ScriptGlobal **link;
    s32 bal;
    while (n != NULL) {
        if (n->parent != NULL) {
            if (n->parent->left == n) {
                link = &n->parent->left;
            } else {
                link = &n->parent->right;
            }
        } else {
            link = root;
        }
        bal = ScriptGlobalTree_UpdateBalance(root, n);
        if (bal < -1 || bal > 1) {
            while (bal < -1 || bal > 1) {
                if (bal > 1) {
                    if (ScriptGlobalTree_UpdateBalance(root, n->left) >= 0) {
                        n = (ScriptGlobal *)ScriptGlobalTree_RotateRight((s32)root, (u8 *)link);
                    } else {
                        n = (ScriptGlobal *)ScriptGlobalTree_RotateLeftRight((s32)root, (u8 *)link);
                    }
                } else {
                    if (ScriptGlobalTree_UpdateBalance(root, n->right) <= 0) {
                        n = (ScriptGlobal *)ScriptGlobalTree_RotateLeft((s32)root, (u8 *)link);
                    } else {
                        n = (ScriptGlobal *)ScriptGlobalTree_RotateRightLeft((s32)root, (u8 *)link);
                    }
                }
                bal = ScriptGlobalTree_UpdateBalance(root, n);
            }
        }
        n = n->parent;
    }
}

s32 ScriptGlobalTree_RotateRight(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)p1;
    s32 t1 = *(u32 *)((u8 *)*(u32 *)p1 + 0x4);
    s32 t2 = *(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)p1 + 0x4) + 0x8);
    *(u32 *)p1 = t1;
    *(u32 *)((u8 *)t1 + 0xc) = *(u32 *)((u8 *)t0 + 0xc);
    *(u32 *)((u8 *)t1 + 0x8) = t0;
    *(u32 *)((u8 *)t0 + 0xc) = t1;
    *(u32 *)((u8 *)t0 + 0x4) = t2;
    if (t2 != 0) {
        *(u32 *)((u8 *)t2 + 0xc) = t0;
    }
    ((s32 (*)())ScriptGlobalTree_UpdateHeight)(p0, t0, t2, t0);
    ((s32 (*)())ScriptGlobalTree_UpdateHeight)(p0, t1);
    return t1;
}

s32 ScriptGlobalTree_RotateLeft(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)p1;
    s32 t1 = *(u32 *)((u8 *)*(u32 *)p1 + 0x8);
    s32 t2 = *(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)p1 + 0x8) + 0x4);
    *(u32 *)p1 = t1;
    *(u32 *)((u8 *)t1 + 0xc) = *(u32 *)((u8 *)t0 + 0xc);
    *(u32 *)((u8 *)t1 + 0x4) = t0;
    *(u32 *)((u8 *)t0 + 0xc) = t1;
    *(u32 *)((u8 *)t0 + 0x8) = t2;
    if (t2 != 0) {
        *(u32 *)((u8 *)t2 + 0xc) = t0;
    }
    ((s32 (*)())ScriptGlobalTree_UpdateHeight)(p0, t0, t2, t0);
    ((s32 (*)())ScriptGlobalTree_UpdateHeight)(p0, t1);
    return t1;
}

s32 ScriptGlobalTree_RotateLeftRight(s32 p0, u8 *p1) {
    u32 t0 = *(u32 *)p1;
    u32 t1 = *(u32 *)((u8 *)t0 + 0x4);
    u32 t2 = *(u32 *)((u8 *)t1 + 0x8);
    u32 t3 = *(u32 *)((u8 *)t2 + 0x4);
    u32 t4 = *(u32 *)((u8 *)t2 + 0x8);
    *(u32 *)p1 = t2;
    u32 t5 = *(u32 *)((u8 *)t0 + 0xc);
    *(u32 *)((u8 *)t2 + 0xc) = t5;
    *(u32 *)((u8 *)t2 + 0x4) = t1;
    *(u32 *)((u8 *)t1 + 0xc) = t2;
    *(u32 *)((u8 *)t2 + 0x8) = t0;
    *(u32 *)((u8 *)t0 + 0xc) = t2;
    *(u32 *)((u8 *)t1 + 0x8) = t3;
    if (t3 != 0) {
        *(u32 *)((u8 *)t3 + 0xc) = t1;
    }
    *(u32 *)((u8 *)t0 + 0x4) = t4;
    if (t4 != 0) {
        *(u32 *)((u8 *)t4 + 0xc) = t0;
    }
    ((s32 (*)())ScriptGlobalTree_UpdateHeight)(p0, t1, t1, t4);
    ((s32 (*)())ScriptGlobalTree_UpdateHeight)(p0, t0);
    ((s32 (*)())ScriptGlobalTree_UpdateHeight)(p0, t2);
    return t2;
}

s32 ScriptGlobalTree_RotateRightLeft(s32 p0, u8 *p1) {
    u32 t0 = *(u32 *)p1;
    u32 t1 = *(u32 *)((u8 *)t0 + 0x8);
    u32 t2 = *(u32 *)((u8 *)t1 + 0x4);
    u32 t3 = *(u32 *)((u8 *)t2 + 0x4);
    u32 t4 = *(u32 *)((u8 *)t2 + 0x8);
    *(u32 *)p1 = t2;
    u32 t5 = *(u32 *)((u8 *)t0 + 0xc);
    *(u32 *)((u8 *)t2 + 0xc) = t5;
    *(u32 *)((u8 *)t2 + 0x4) = t0;
    *(u32 *)((u8 *)t0 + 0xc) = t2;
    *(u32 *)((u8 *)t2 + 0x8) = t1;
    *(u32 *)((u8 *)t1 + 0xc) = t2;
    *(u32 *)((u8 *)t0 + 0x8) = t3;
    if (t3 != 0) {
        *(u32 *)((u8 *)t3 + 0xc) = t0;
    }
    *(u32 *)((u8 *)t1 + 0x4) = t4;
    if (t4 != 0) {
        *(u32 *)((u8 *)t4 + 0xc) = t1;
    }
    ((s32 (*)())ScriptGlobalTree_UpdateHeight)(p0, t0, t0, t4);
    ((s32 (*)())ScriptGlobalTree_UpdateHeight)(p0, t1);
    ((s32 (*)())ScriptGlobalTree_UpdateHeight)(p0, t2);
    return t2;
}

s32 ScriptMapTree_UpdateBalance(void *root, ScriptMapNode *n) {
    ScriptMapNode *L = n->left;
    s32 l = 0;
    s32 r = 0;
    ScriptMapNode *R = n->right;
    if (L != NULL) {
        l = L->height + 1;
    }
    if (R != NULL) {
        r = R->height + 1;
    }
    if (l > r) {
        n->height = l;
    } else {
        n->height = r;
    }
    return l - r;
}

void ScriptMapTree_UpdateHeight(void *root, ScriptGlobal *n) {
    ScriptGlobal *L = n->left;
    s32 l = 0;
    s32 r = 0;
    ScriptGlobal *R = n->right;
    if (L != NULL) {
        l = L->height + 1;
    }
    if (R != NULL) {
        r = R->height + 1;
    }
    if (l > r) {
        n->height = l;
    } else {
        n->height = r;
    }
}

s32 ScriptGlobalTree_UpdateBalance(void *root, ScriptGlobal *n) {
    ScriptGlobal *L = n->left;
    s32 l = 0;
    s32 r = 0;
    ScriptGlobal *R = n->right;
    if (L != NULL) {
        l = L->height + 1;
    }
    if (R != NULL) {
        r = R->height + 1;
    }
    if (l > r) {
        n->height = l;
    } else {
        n->height = r;
    }
    return l - r;
}

void ScriptGlobalTree_UpdateHeight(void *root, ScriptGlobal *n) {
    ScriptGlobal *L = n->left;
    s32 l = 0;
    s32 r = 0;
    ScriptGlobal *R = n->right;
    if (L != NULL) {
        l = L->height + 1;
    }
    if (R != NULL) {
        r = R->height + 1;
    }
    if (l > r) {
        n->height = l;
    } else {
        n->height = r;
    }
}
#pragma thumb reset

