/* Program entry, the order of the static initialisers, and the compiler helper functions that the
 * decompiled code calls by name. */
#include <string.h>
#include "dc_notice.h"

KOS_INIT_FLAGS(INIT_DEFAULT | INIT_CDROM | INIT_CONTROLLER | INIT_PURUPURU | INIT_VMU);

void NitroStartUp(void);    /* heaps, src/engine/Memory/Heap.c */
void NitroMain(void);
void FS_Init(s32 dma);      /* fs.c */

/* --- static initialisers --------------------------------------------------------------------------
 * Same functions in the same order as the initialiser table of the original program. They allocate
 * from the game heaps, so they run after NitroStartUp. The unnamed entries of that table are the
 * constructors of real C++ files, which the start-up code runs before main; they only fill in
 * constants. */
#define SINIT_LIST(X) \
    X(BoostPad_cpp) X(Camera_cpp) X(Gate_cpp) X(Lights_cpp) X(AiController_cpp) \
    X(Projectile_cpp) X(GameMode_cpp) X(Racer_cpp) X(RacerAnimator_cpp) X(Track_cpp) \
    X(Trap_cpp) X(Quaternion_cpp) X(Vector_cpp) X(ASFXProp_cpp) X(CellInfo_cpp) \
    X(CharInfo_cpp) X(PaletteInfo_cpp) X(ScriptManager_cpp) X(020ebd50) \
    X(iSAL1_AudioManager_cpp) X(iSAL1_ChannelData_cpp) X(iSAL2_Sounder_cpp) \
    X(iSAL2_SounderGroup_cpp) X(STAudio_cpp) X(AudioManager_cpp) X(UiFont_cpp) \
    X(UiObjectRegistry_cpp) X(UiSceneManager_cpp) X(UiResourceHandlers_cpp) X(UiTextures_cpp) \
    X(UiPackageManager_cpp) X(ScriptVm_cpp)

#define SINIT_DECLARE(n) void __sinit_##n(void);
#define SINIT_ENTRY(n) __sinit_##n,
SINIT_LIST(SINIT_DECLARE)
static void (*const kStaticInit[])(void) = { SINIT_LIST(SINIT_ENTRY) };

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    dc_video_init();
    dc_boot_begin();
    dc_boot_step("GRAPHICS");
    gfx3d_init();
    gfx2d_init();
    input_init();
    dc_boot_step("MEMORY");
    NitroStartUp();
    dc_boot_step("SOUND");
    snd_init_dc();
    dc_boot_step("DISC");
    FS_Init(0);
    dc_boot_step("VMU");
    vmu_screen_init();
    dc_boot_step("SAVE");
    save_init();
    dc_boot_step("FONT");
    notice_init();
    dc_boot_step("CARD");
    notice_at_start();
    if (dc_was_restarted()) dc_skip_intro();
    dc_boot_step("GAME");
    for (size_t i = 0; i < sizeof kStaticInit / sizeof kStaticInit[0]; i++) {
        kStaticInit[i]();
    }
    NitroMain();
    return 0;
}

/* --- operator new and delete ------------------------------------------------------------------------
 * The game defines the "unsigned long" forms; size_t is unsigned int here. */
void *_Znwm(u32 size);
void *_Znam(u32 size);
void _ZdlPv(void *p);
void _ZdaPv(void *p);

void *_Znwj(unsigned size) { return _Znwm(size); }
void *_Znaj(unsigned size) { return _Znam(size); }
void _ZdlPvj(void *p, unsigned size) { (void)size; _ZdlPv(p); }
void _ZdaPvj(void *p, unsigned size) { (void)size; _ZdaPv(p); }

void __cxa_pure_virtual(void)
{
    arch_panic("pure virtual function called");
}

/* --- arrays of objects ------------------------------------------------------------------------------- */

typedef void (*ObjectFn)(void *object);

void __cxa_vec_ctor(char *block, u32 n, u32 size, ObjectFn ctor, ObjectFn dtor)
{
    (void)dtor; /* only needed when a constructor throws */
    if (ctor != NULL) {
        for (; n != 0; n--, block += size) {
            ctor(block);
        }
    }
}

void __cxa_vec_cleanup(char *block, u32 n, u32 size, ObjectFn dtor)
{
    if (dtor != NULL) {
        for (block += n * size; n != 0; n--) {
            block -= size;
            dtor(block);
        }
    }
}

void *__cxa_vec_new(u32 n, u32 size, u32 header, ObjectFn ctor, ObjectFn dtor)
{
    char *block = _Znam(n * size + header);
    if (block == NULL) {
        return NULL;
    }
    if (header != 0) {
        block += header;
        ((u32 *)block)[-1] = n;
        if (header >= 8) {
            ((u32 *)block)[-2] = size;
        }
    }
    __cxa_vec_ctor(block, n, size, ctor, dtor);
    return block;
}

/* Function-local statics are only reached from the main thread. */
int __cxa_guard_acquire(u8 *guard) { return *guard == 0; }
void __cxa_guard_release(u8 *guard) { *guard = 1; }
void __cxa_guard_abort(u8 *guard) { (void)guard; }

/* Destructors of global objects never run: the game does not return from main. */
void __register_global_object(s32 object, s32 dtor, u8 *node)
{
    (void)object;
    (void)dtor;
    (void)node;
}

void *__memcpy(void *dst, const void *src, u32 size)
{
    return memcpy(dst, src, size);
}

void __clear(void *p, u32 size)
{
    memset(p, 0, size);
}

/* --- arithmetic helpers --------------------------------------------------------------------------------
 * Floats travel as bit patterns in integer registers. Division by zero returns the numerator, as the
 * original helpers do. */

static inline float to_f(u32 bits)
{
    union { u32 i; float f; } v = { .i = bits };
    return v.f;
}

static inline u32 from_f(float f)
{
    union { float f; u32 i; } v = { .f = f };
    return v.i;
}

u32 _fadd(u32 a, u32 b) { return from_f(to_f(a) + to_f(b)); }
u32 _fsub(u32 a, u32 b) { return from_f(to_f(a) - to_f(b)); }
u32 _fmul(u32 a, u32 b) { return from_f(to_f(a) * to_f(b)); }
u32 _fdiv(u32 a, u32 b) { return from_f(to_f(a) / to_f(b)); }
u32 _fflt(s32 v) { return from_f((float)v); }
u32 _ffltu(u32 v) { return from_f((float)v); }
double _f2d(u32 a) { return to_f(a); }

s32 _ffix(u32 a)
{
    float f = to_f(a);
    if (f != f) {
        return 0;
    }
    return f >= 2147483648.0f ? 0x7fffffff : f < -2147483648.0f ? (s32)0x80000000 : (s32)f;
}

u64 dc_udiv64(u64 n, u64 d); /* fxmath.c */

u64 _ll_udiv(u64 n, u64 d) { return d == 0 ? n : dc_udiv64(n, d); }
u64 _ull_mul(u64 a, u64 b) { return a * b; }
u32 _u32_div_f(u32 n, u32 d) { return d == 0 ? n : n / d; }

s32 _s32_div_f(s32 n, s32 d)
{
    if (d == 0) {
        return n;
    }
    return d == -1 ? (s32)(0u - (u32)n) : n / d;
}

/* The "/" operator: the linker options --wrap=__sdivsi3_i4i and --wrap=__udivsi3_i4i route the
 * division helpers of the compiler through these, so that x / 0 is x there too. These helpers have a
 * private calling convention (r4 / r5, only r0, r1, T, MACH, MACL and PR may change). */
#define WRAP_DIV(name)                      \
    __asm__(".section .text.wrap" name ",\"ax\",@progbits\n" \
            "\t.balign 32\n"                \
            "\t.global ___wrap_" name "\n"  \
            "___wrap_" name ":\n"           \
            "\ttst r5, r5\n"                \
            "\tbt 1f\n"                     \
            "\tmov.l 2f, r0\n"              \
            "\tjmp @r0\n"                   \
            "\tnop\n"                       \
            "1:\trts\n"                     \
            "\tmov r4, r0\n"                \
            "\t.balign 4\n"                 \
            "2:\t.long ___real_" name "\n"    \
            "\t.previous\n")
WRAP_DIV("__sdivsi3_i4i");
WRAP_DIV("__udivsi3_i4i");

/* The original spins forever when a game heap is full. Say what happened, then stop. */
void dc_heap_full(u32 tag, u32 size, const void *heap)
{
    const struct { u8 *base, *cur, *top; u32 size; } *h = heap;
    dbglog(DBG_CRITICAL, "heap %p full: tag %lu asks for %lu, used %lu of %lu\n", heap, tag, size,
           (u32)(h->cur - h->base), h->size);
    for (const u32 *b = (const u32 *)h->base; b && b[2]; b = (const u32 *)b[2]) {
        dbglog(DBG_CRITICAL, "  %p tag %lu size %lu\n", (const void *)b, b[3], b[2] - (u32)b);
    }
    arch_panic("game heap full");
}
