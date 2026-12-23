// GCC plugin used for the original game code on the Dreamcast.
//
// The DS compiler placed every structure and array on a four-byte boundary and rounded its room up
// to four bytes. The decompiled sources rely on that: many declare a buffer as bytes and use it
// through a pointer to words. On SH-4 such an object could land on an odd address, where a word
// access is an address error. This plugin gives variables of aggregate type the DS placement.
//
// It also warns when the address of a variable is converted to a pointer to a larger structure,
// because the callee may then write past the end of the variable.
#include "gcc-plugin.h"
#include "plugin-version.h"
#include "tree.h"
#include "tree-pass.h"
#include "context.h"
#include "basic-block.h"
#include "tree-ssa-alias.h"
#include "gimple-expr.h"
#include "gimple.h"
#include "gimple-iterator.h"
#include "gimple-walk.h"
#include "diagnostic-core.h"
#include "stringpool.h"

int plugin_is_GPL_compatible;

static void align(tree d)
{
    if (!VAR_P(d) || DECL_EXTERNAL(d) || !AGGREGATE_TYPE_P(TREE_TYPE(d)))
        return;
    if (DECL_ALIGN(d) < 32) {
        SET_DECL_ALIGN(d, 32);
        DECL_USER_ALIGN(d) = 1;
    }
}

static void on_decl(void *decl, void *)
{
    align((tree)decl);
}

static HOST_WIDE_INT size_of(tree t)
{
    tree s = TYPE_SIZE_UNIT(t);
    return s && tree_fits_shwi_p(s) ? tree_to_shwi(s) : -1;
}

static void check(tree from, tree to, location_t loc)
{
    if (TREE_CODE(from) != ADDR_EXPR || !POINTER_TYPE_P(to))
        return;
    tree v = TREE_OPERAND(from, 0), t = TREE_TYPE(to);
    if (!VAR_P(v) || is_global_var(v) || !AGGREGATE_TYPE_P(t))
        return;
    HOST_WIDE_INT have = size_of(TREE_TYPE(v)), want = size_of(t);
    if (have >= 0 && want > ((have + 3) & ~3))
        inform(loc, "variable %qD of %d bytes used as %T of %d bytes", v, (int)have, t, (int)want);
}

static tree on_op(tree *tp, int *, void *data)
{
    struct walk_stmt_info *wi = (struct walk_stmt_info *)data;
    gimple *g = gsi_stmt(wi->gsi);
    if (TREE_CODE(*tp) == MEM_REF && TREE_CODE(TREE_OPERAND(*tp, 0)) == ADDR_EXPR)
        check(TREE_OPERAND(*tp, 0), TREE_TYPE(TREE_OPERAND(*tp, 1)), gimple_location(g));
    return NULL_TREE;
}

namespace {
const pass_data data = {GIMPLE_PASS, "ds_layout", OPTGROUP_NONE, TV_NONE, PROP_gimple_any, 0, 0, 0, 0};

struct layout_pass : gimple_opt_pass {
    layout_pass() : gimple_opt_pass(data, g) {}
    unsigned int execute(function *f) override
    {
        unsigned i;
        tree v;
        FOR_EACH_LOCAL_DECL(f, i, v)
            align(v);
        basic_block bb;
        FOR_EACH_BB_FN(bb, f)
            for (gimple_stmt_iterator it = gsi_start_bb(bb); !gsi_end_p(it); gsi_next(&it)) {
                gimple *s = gsi_stmt(it);
                if (is_gimple_call(s)) {
                    tree ft = gimple_call_fntype(s);
                    tree a = ft ? TYPE_ARG_TYPES(ft) : NULL_TREE;
                    for (unsigned n = 0; n < gimple_call_num_args(s) && a; n++, a = TREE_CHAIN(a))
                        check(gimple_call_arg(s, n), TREE_VALUE(a), gimple_location(s));
                }
                else if (is_gimple_assign(s))
                    check(gimple_assign_rhs1(s), TREE_TYPE(gimple_assign_lhs(s)), gimple_location(s));
                struct walk_stmt_info wi;
                memset(&wi, 0, sizeof wi);
                wi.gsi = it;
                walk_gimple_op(s, on_op, &wi);
            }
        return 0;
    }
};
}

int plugin_init(struct plugin_name_args *info, struct plugin_gcc_version *version)
{
    if (!plugin_default_version_check(version, &gcc_version))
        return 1;
    register_callback(info->base_name, PLUGIN_FINISH_DECL, on_decl, NULL);
    static struct register_pass_info p;
    p.pass = new layout_pass();
    p.reference_pass_name = "cfg";
    p.ref_pass_instance_number = 1;
    p.pos_op = PASS_POS_INSERT_AFTER;
    register_callback(info->base_name, PLUGIN_PASS_MANAGER_SETUP, NULL, &p);
    return 0;
}
