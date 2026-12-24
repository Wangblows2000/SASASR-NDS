/* What the player sees while the program starts, and when it stops.
 *
 * A console has no other way to say what went wrong: KOS writes its messages to the serial port, and
 * after an exception it leaves the program with a black screen. */
#include "dc_platform.h"
#include <arch/arch.h>
#include <arch/irq.h>
#include <dc/pvr.h>
#include <dc/vblank.h>
#include <dc/video.h>
#include <kos/init.h>
#include <kos/thread.h>
#include <stdarg.h>
#include <stdio.h>
#include "../hardware/pvr/pvr_internal.h"

#define STEPS 9
#define SILENCE (25 * 60)               /* vertical blanks without a new picture */
#define LINE 24
#define BORDER (*(vu32 *)0xa05f8040)

extern u32 dc_frame_number, dc_render_restarts;
void __real_vid_set_start(uint32_t base);

static const char *sStep = "KERNEL";
static int sStepNumber;
static kthread_t *sMain;
static u32 sLastFrame, sSilent;
static bool sStopped;

/* The first code that runs: a blue border until KOS sets its video mode. */
static void early(void) { BORDER = 0x0000ff; }
KOS_INIT_EARLY(early);

/* Letters of 5x7 dots, the highest bit is the top left dot. The font of the console is not used: it lies in the
 * BIOS ROM on the bus of the disc drive and needs a lock, and neither is possible in an interrupt. */
static const u64 kDigit[10] = {
    0x3a33ae62e, 0x11842108e, 0x3a213221f, 0x78217043e, 0x08ca97c42, 0x7e1e0862e, 0x1910f462e,
    0x7c2222108, 0x3a317462e, 0x3a317844c,
};
static const u64 kLetter[26] = {
    0x3a31fc631, 0x7a31f463e, 0x3a308422e, 0x7a318c63e, 0x7e10f421f, 0x7e10f4210, 0x3a30bc62e,
    0x4631fc631, 0x38842108e, 0x1c4210a4c, 0x4654c5251, 0x42108421f, 0x4775ac631, 0x47359c631,
    0x3a318c62e, 0x7a31f4210, 0x3a318d64d, 0x7a31f5251, 0x3e107043e, 0x7c8421084, 0x46318c62e,
    0x46318c544, 0x4631ad771, 0x462a22a31, 0x462a21084, 0x7c222221f,
};

static void put(int x, int y, const char *fmt, ...) __attribute__((format(printf, 3, 4)));
static void put(int x, int y, const char *fmt, ...)
{
    char s[56];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(s, sizeof s, fmt, ap);
    va_end(ap);
    for (const char *p = s; *p && x <= 640 - 12; p++, x += 12) {
        int c = *p >= 'a' && *p <= 'z' ? *p - 32 : *p;
        u64 dots = c >= '0' && c <= '9' ? kDigit[c - '0'] : c >= 'A' && c <= 'Z' ? kLetter[c - 'A'] :
                   c == '/' ? 0x044222110ull : c == '-' ? 0x0000f8000ull : c == '_' ? 0x1f : c == '.' ? 0x04 : 0;
        for (int i = 0; i < 16 * 12; i++) {
            int row = i / 12 / 2, col = i % 12 / 2;
            bool on = row < 7 && col < 5 && (dots >> (34 - row * 5 - col) & 1);
            vram_s[640 * (y + i / 12) + x + i % 12] = on ? 0xffff : 0;
        }
    }
}

static void put_place(int y, const irq_context_t *c)
{
    put(32, y, "PC %08lx  PR %08lx  SP %08lx", (u32)c->pc, (u32)c->pr, (u32)c->r[15]);
}

static void put_pvr(int y)
{
    put(32, y, "PVR %d%d%d %02lx/%02lx  ERR %08lx  RESTARTS %lu", pvr_state.ta_busy, pvr_state.render_busy, pvr_state.render_completed,
        (u32)pvr_state.lists_transferred, (u32)pvr_state.lists_enabled, *(vu32 *)0xa05f6908, dc_render_restarts);
    put(32, y + LINE, "PICTURES %lu  TA %08lx %08lx", (u32)pvr_state.frame_count, PVR_GET(PVR_TA_VERTBUF_POS), PVR_GET(PVR_TA_OPB_POS));
}

/* Nothing new on the screen for a long time: says where the main thread is. The game goes on if it can. */
static void watch(uint32_t code, void *data)
{
    (void)code; (void)data;
    if (sStopped) return;
    if (pvr_state.frame_count != sLastFrame) {     /* pictures that reached the screen */
        sLastFrame = pvr_state.frame_count;
        sSilent = 0;
        return;
    }
    if (++sSilent != SILENCE) return;
    put(32, 48, "NO PICTURE FOR 25 SECONDS");
    put(32, 48 + LINE, "STEP %d %s  FRAME %lu", sStepNumber, sStep, dc_frame_number);
    put_place(48 + 2 * LINE, sMain == thd_current ? irq_get_context() : &sMain->context);
    put(32, 48 + 3 * LINE, "WAITS FOR %s", sMain->wait_msg ? sMain->wait_msg : "-");
    put_pvr(48 + 4 * LINE);
}

void dc_boot_alive(void) { sSilent = 0; }

/* Call after dc_video_init. */
void dc_boot_begin(void)
{
    sMain = thd_current;
    sLastFrame = pvr_state.frame_count;
    vblank_handler_add(watch, NULL);
}

void dc_boot_step(const char *name)
{
    sStep = name;
    sStepNumber++;
    sSilent = 0;
    put((640 - 12 * 12) / 2, 400, "LOADING %d/%d", sStepNumber, STEPS);
}

/* Linked in place of arch_panic, also for the calls in KOS. Comes here with an exception as well. */
void __wrap_arch_panic(const char *msg) __attribute__((noreturn));
void __wrap_arch_panic(const char *msg)
{
    const irq_context_t *c = irq_get_context();
    irq_disable();
    sStopped = true;
    dbglog(DBG_CRITICAL, "\nkernel panic: %s\n", msg);
    PVR_SET(PVR_RESET, PVR_RESET_ALL);
    PVR_SET(PVR_RESET, PVR_RESET_NONE);
    __real_vid_set_start(0);
    for (int i = 0; i < 640 * 480; i++) vram_s[i] = 0;
    put(32, 48, "THE PROGRAM HAS STOPPED");
    put(32, 48 + 2 * LINE, "%s", msg);
    put(32, 48 + 3 * LINE, "STEP %d %s  FRAME %lu", sStepNumber, sStep, dc_frame_number);
    put(32, 48 + 4 * LINE, "EVENT %03lx  ADDRESS %08lx", *(vu32 *)0xff000024, *(vu32 *)0xff00000c);
    put_place(48 + 5 * LINE, c);
    for (int i = 0; i < 12; i += 3)
        put(32, 48 + (7 + i / 3) * LINE, "R%-2d %08lx %08lx %08lx", i, (u32)c->r[i], (u32)c->r[i + 1], (u32)c->r[i + 2]);
    vid_set_enabled(true);
    for (;;) {}
}
