/* Reports of -fsanitize (DC_SAN=1 in gen_build.py): each place once, on the serial console. */
#include <kos.h>

typedef struct { const char *file; unsigned long line, col; } Loc;

static int first(Loc *l) {
    if (l->col == 0xffffffff) return 0;
    l->col = 0xffffffff;
    return 1;
}
#define SAY(what, fmt, ...) do { Loc *l = (Loc *)data; if (first(l)) dbglog(DBG_INFO, "UBSAN " what " %s:%lu " fmt "\n", l->file, l->line, __VA_ARGS__); } while (0)

void __ubsan_handle_shift_out_of_bounds(void *data, long a, long b) { SAY("shift", "%ld by %ld", a, b); }
void __ubsan_handle_divrem_overflow(void *data, long a, long b) { SAY("division", "%ld by %ld", a, b); }
void __ubsan_handle_out_of_bounds(void *data, long i) { SAY("index", "%ld", i); }
void __ubsan_handle_missing_return(void *data) { SAY("no return value", "%d", 0); }
void __ubsan_handle_builtin_unreachable(void *data) { SAY("unreachable", "%d", 0); }
void __ubsan_handle_shift_out_of_bounds_abort(void *data, long a, long b) { __ubsan_handle_shift_out_of_bounds(data, a, b); }
void __ubsan_handle_divrem_overflow_abort(void *data, long a, long b) { __ubsan_handle_divrem_overflow(data, a, b); }
void __ubsan_handle_out_of_bounds_abort(void *data, long i) { __ubsan_handle_out_of_bounds(data, i); }
