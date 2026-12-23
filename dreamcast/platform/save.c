/* Save data: the former backup chip of the game card (CARD_*) is a 64 KB image in memory, and a
 * thread of low priority keeps a compressed copy of it on a memory card (VMU).
 *
 * The game reads and writes the image and never waits for the card. The card file has two possible
 * names, used in turn: the new file is complete before the old one is deleted, so switching off
 * while saving loses at most the newest changes. If there is no room for both, the old file is
 * overwritten.
 *
 * Every save has a random number. A card with a save of another number is left alone, so a save
 * that was not loaded is never destroyed. */
#include <stdlib.h>
#include <string.h>
#include <dc/vmu_pkg.h>
#include <dc/vmufs.h>
#include <kos/rtc.h>
#include "dc_platform.h"

#define IMAGE_SIZE 0x10000
#define SETTLE_MS 1000                          /* wait for more changes before writing */
#define SETTLE_MAX_MS 5000
#define RETRY_MS 2000                           /* look for a usable card again */

/* KallistiOS changes threads only every 10 ms, so the save thread computes in short pieces and the
 * game does not wake up late. */
static bool sBackground;                        /* set in the save thread */
#define PIECE 1024

static void breathe(void)
{
    if (sBackground) thd_sleep(1);
}

/* --- compression (no KOS calls in this part) --------------------------------------------------------
 * A flag byte for every 8 items, lowest bit first: 0 = one byte as it is, 1 = two bytes for a copy of
 * 3 to 18 bytes from 1 to 4096 bytes back: low 8 bits of (distance - 1), then its high 4 bits and
 * (length - 3) << 4. */
#define MIN_COPY 3
#define MAX_COPY 18
#define MAX_DISTANCE 4096
#define PACKED_MAX(n) ((n) + (n) / 8 + 16)
#define HASH_SIZE 4096
#define MAX_TRIES 24

static u32 hash3(const u8 *p) { return ((p[0] | p[1] << 8 | p[2] << 16) * 2654435761u) >> 20; }

/* work: HASH_SIZE + n entries. Returns the packed size. */
static u32 pack(const u8 *src, u32 n, u8 *dst, u32 *work)
{
    u32 *head = work, *prev = work + HASH_SIZE; /* positions + 1, 0 = none */
    u32 pos = 0, out = 0, flags = 0, bit = 8;
    memset(head, 0, HASH_SIZE * sizeof *head);
    u32 pause = PIECE;
    while (pos < n) {
        u32 best = 0, from = 0;
        if (pos >= pause) {
            pause = pos + PIECE;
            breathe();
        }
        if (bit == 8) {
            bit = 0;
            flags = out++;
            dst[flags] = 0;
        }
        if (pos + MIN_COPY <= n) {
            u32 limit = n - pos < MAX_COPY ? n - pos : MAX_COPY;
            u32 c = head[hash3(src + pos)];
            for (int tries = MAX_TRIES; c != 0 && pos - (c - 1) <= MAX_DISTANCE && tries != 0; tries--) {
                const u8 *a = src + c - 1, *b = src + pos;
                u32 len = 0;
                while (len < limit && a[len] == b[len]) len++;
                if (len > best) {
                    best = len;
                    from = c - 1;
                    if (len == limit) break;
                }
                c = prev[c - 1];
            }
        }
        if (best >= MIN_COPY) {
            u32 d = pos - from - 1;
            dst[flags] |= 1 << bit;
            dst[out++] = (u8)d;
            dst[out++] = (u8)(d >> 8 | (best - MIN_COPY) << 4);
        } else {
            best = 1;
            dst[out++] = src[pos];
        }
        for (; best != 0; best--, pos++) {
            if (pos + MIN_COPY <= n) {
                u32 h = hash3(src + pos);
                prev[pos] = head[h];
                head[h] = pos + 1;
            }
        }
        bit++;
    }
    return out;
}

/* FALSE when the data does not decode to exactly n bytes. */
static bool unpack(const u8 *src, u32 packed, u8 *dst, u32 n)
{
    u32 in = 0, pos = 0, pause = 8 * PIECE;
    while (pos < n) {
        if (pos >= pause) {
            pause = pos + 8 * PIECE;
            breathe();
        }
        if (in >= packed) return false;
        u32 flags = src[in++];
        for (int bit = 0; bit < 8 && pos < n; bit++) {
            if (!(flags >> bit & 1)) {
                if (in >= packed) return false;
                dst[pos++] = src[in++];
                continue;
            }
            if (in + 2 > packed) return false;
            u32 d = (src[in] | (src[in + 1] & 15) << 8) + 1;
            u32 len = (src[in + 1] >> 4) + MIN_COPY;
            in += 2;
            if (d > pos || len > n - pos) return false;
            for (; len != 0; len--, pos++) dst[pos] = dst[pos - d];
        }
    }
    return in == packed;
}

static u32 crc32(const u8 *p, u32 n)
{
    u32 crc = ~0u;
    while (n-- != 0) {
        if (n % (8 * PIECE) == 0) breathe();
        crc ^= *p++;
        for (int i = 0; i < 8; i++) crc = crc >> 1 ^ (crc & 1 ? 0xedb88320u : 0);
    }
    return ~crc;
}
/* --- end of the compression ---------------------------------------------------------------------------- */

typedef struct {
    char magic[4];
    u32 id;                                     /* number of this save */
    u32 sequence;                               /* larger = newer */
    u32 imageSize, packedSize;
    u32 crc;                                    /* of the image */
} SaveHeader;

static const char kMagic[4] = { 'S', 'R', 'S', '1' };
static const char *const kFile[2] = { "RACEDATA_01", "RACEDATA_02" };

static u8 sImage[IMAGE_SIZE] __attribute__((aligned(4)));
static u8 sSnapshot[IMAGE_SIZE] __attribute__((aligned(4)));
static u32 sSaveId, sSequence;
static mutex_t sLock = MUTEX_INITIALIZER;       /* image and the times below */
static bool sDirty, sFlush;
static u64 sFirstChange, sLastChange;
static semaphore_t sWake = SEM_INITIALIZER(0);
static volatile int sStatus;

/* --- icon: a chequered flag on a pole, two pictures -------------------------------------------------------- */

static u8 sIcon[2][512];
static const u16 kIconPalette[16] = { 0x0000, 0xf111, 0xffff, 0xfbbb, 0xf444, 0xf07d, 0xf999 };

static void draw_icon(void)
{
    static const s8 kWave[2][24] = {
        { 0, 0, 1, 1, 2, 2, 2, 2, 1, 1, 0, 0, -1, -1, -2, -2, -2, -2, -1, -1, 0, 0, 1, 1 },
        { 0, 0, -1, -1, -2, -2, -2, -2, -1, -1, 0, 0, 1, 1, 2, 2, 2, 2, 1, 1, 0, 0, -1, -1 },
    };
    for (int frame = 0; frame < 2; frame++) {
        for (int y = 0; y < 32; y++) {
            for (int x = 0; x < 32; x++) {
                int c = 0;
                if (x >= 3 && x <= 4 && y >= 2) c = x == 3 ? 6 : 4;         /* pole */
                if (y >= 30 && x <= 9) c = 5;                              /* foot */
                if (x >= 5 && x < 29) {
                    int v = y - 5 - kWave[frame][x - 5];
                    if (v >= 0 && v < 16) {
                        bool white = ((x - 5) / 4 + v / 4) & 1;
                        bool shade = kWave[frame][x - 5] < 0;
                        c = white ? (shade ? 3 : 2) : (shade ? 4 : 1);
                    }
                }
                sIcon[frame][y * 16 + x / 2] |= x & 1 ? c : c << 4;
            }
        }
    }
}

/* --- card files ---------------------------------------------------------------------------------------------- */

/* Reads and checks one file. Returns 1 and the header, 0 = no such file, -1 = damaged or unreadable. */
static int read_file(maple_device_t *dev, const char *name, SaveHeader *h, u8 *image)
{
    void *file = NULL;
    int size = 0;
    vmu_pkg_t pkg;
    int r = vmufs_read(dev, name, &file, &size);
    if (r == -2) return 0;
    if (r < 0) return -1;
    r = -1;
    if (vmu_pkg_parse(file, size, &pkg) == 0 && pkg.data_len >= (int)sizeof *h) {
        memcpy(h, pkg.data, sizeof *h);
        if (memcmp(h->magic, kMagic, 4) == 0 && h->imageSize == IMAGE_SIZE &&
            h->packedSize <= pkg.data_len - sizeof *h &&
            unpack(pkg.data + sizeof *h, h->packedSize, image, IMAGE_SIZE) &&
            crc32(image, IMAGE_SIZE) == h->crc) {
            r = 1;
        }
    }
    free(file);
    return r;
}

typedef struct {
    int newest;                                 /* index in kFile, -1 = no valid save */
    int found;                                  /* bit per file that exists, valid or not */
    SaveHeader header;                          /* of the newest */
} CardState;

/* image receives the newest save, scratch is overwritten. */
static void examine(maple_device_t *dev, CardState *s, u8 *image, u8 *scratch)
{
    s->newest = -1;
    s->found = 0;
    for (int i = 0; i < 2; i++) {
        SaveHeader h;
        int r = read_file(dev, kFile[i], &h, scratch);
        if (r != 0) s->found |= 1 << i;
        if (r == 1 && (s->newest < 0 || (s32)(h.sequence - s->header.sequence) > 0)) {
            s->newest = i;
            s->header = h;
            if (image != NULL) memcpy(image, scratch, IMAGE_SIZE);
        }
    }
}

/* Writes the file for the image in sSnapshot; the work buffers are allocated for the call. */
static int write_card(maple_device_t *dev, const CardState *card)
{
    int target = card->newest < 0 ? 0 : card->newest ^ 1;
    int status = SAVE_ERROR;
    u8 *file = NULL;
    int size = 0;
    u8 *data = malloc(sizeof(SaveHeader) + PACKED_MAX(IMAGE_SIZE));
    u32 *work = malloc((HASH_SIZE + IMAGE_SIZE) * sizeof *work);
    if (data != NULL && work != NULL) {
        SaveHeader h = { .id = sSaveId, .sequence = sSequence + 1, .imageSize = IMAGE_SIZE };
        memcpy(h.magic, kMagic, 4);
        h.crc = crc32(sSnapshot, IMAGE_SIZE);
        h.packedSize = pack(sSnapshot, IMAGE_SIZE, data + sizeof h, work);
        memcpy(data, &h, sizeof h);
        vmu_pkg_t pkg = {
            .desc_short = "RACING SAVE", .desc_long = "Racing progress and settings",
            .app_id = "SASASR-DC", .icon_cnt = 2, .icon_anim_speed = 12,
            .eyecatch_type = VMUPKG_EC_NONE, .data_len = sizeof h + h.packedSize,
            .icon_data = sIcon[0], .data = data,
        };
        memcpy(pkg.icon_pal, kIconPalette, sizeof kIconPalette);
        if (vmu_pkg_build(&pkg, &file, &size) < 0) file = NULL;
    }
    free(work);
    free(data);
    if (file == NULL) return SAVE_ERROR;
    int whole = (size + VMU_BLOCK_SIZE - 1) / VMU_BLOCK_SIZE * VMU_BLOCK_SIZE;
    u8 *padded = realloc(file, whole);
    if (padded == NULL) {
        free(file);
        return SAVE_ERROR;
    }
    file = padded;
    memset(file + size, 0, whole - size);
    size = whole;

    int free_blocks = vmufs_free_blocks(dev);
    int need = size / VMU_BLOCK_SIZE;
    int r = -7;
    /* a damaged file or the older of two under the target name only wastes room */
    if (free_blocks >= 0 && (card->found >> target & 1) && vmufs_delete(dev, kFile[target]) == 0) {
        free_blocks = vmufs_free_blocks(dev);
    }
    if (free_blocks >= need) {
        r = vmufs_write(dev, kFile[target], file, size, VMUFS_OVERWRITE);
        if (r == 0 && (card->found >> (target ^ 1) & 1)) vmufs_delete(dev, kFile[target ^ 1]);
    } else if (free_blocks >= 0 && (card->found >> (target ^ 1) & 1)) {
        r = vmufs_write(dev, kFile[target ^ 1], file, size, VMUFS_OVERWRITE);
    } else if (free_blocks < 0) {
        r = -1;
    }
    free(file);
    if (r == 0) {
        sSequence++;
        status = SAVE_OK;
    } else if (r == -7) {
        status = SAVE_FULL;
    }
    return status;
}

/* Tries every card; the one with this save comes first. */
static int write_any(void)
{
    int status = SAVE_NO_CARD;
    maple_device_t *dev, *empty = NULL;
    CardState card, emptyState = { .newest = -1 };
    u8 *scratch = malloc(IMAGE_SIZE);
    if (scratch == NULL) return SAVE_ERROR;
    for (int i = 0; (dev = maple_enum_type(i, MAPLE_FUNC_MEMCARD)) != NULL; i++) {
        examine(dev, &card, NULL, scratch);
        if (card.newest >= 0 && card.header.id != sSaveId) {
            if (status == SAVE_NO_CARD) status = SAVE_OTHER;
            continue;
        }
        if (card.newest >= 0) {
            if ((s32)(card.header.sequence - sSequence) > 0) sSequence = card.header.sequence;
            free(scratch);
            return write_card(dev, &card);
        }
        /* a card with our file or with room for it */
        if (empty == NULL || (emptyState.found == 0 && card.found != 0)) {
            empty = dev;
            emptyState = card;
        }
    }
    free(scratch);
    return empty != NULL ? write_card(empty, &emptyState) : status;
}

static void *save_thread(void *unused)
{
    u64 retry = 0;
    (void)unused;
    sBackground = true;
    for (;;) {
        sem_wait_timed(&sWake, 500);
        mutex_lock(&sLock);
        u64 now = timer_ms_gettime64();
        bool go = sDirty && (sFlush || ((now - sLastChange >= SETTLE_MS ||
                                         now - sFirstChange >= SETTLE_MAX_MS) && now >= retry));
        if (go) {
            memcpy(sSnapshot, sImage, IMAGE_SIZE);
            sDirty = false;
        }
        mutex_unlock(&sLock);
        if (go) {
            int before = sStatus;
            sStatus = SAVE_WRITING;
            int status = write_any();
            if (status != SAVE_OK) {
                if (status != before) dbglog(DBG_WARNING, "save: %s\n", save_status_text(status));
                mutex_lock(&sLock);
                sDirty = true;
                mutex_unlock(&sLock);
                retry = timer_ms_gettime64() + RETRY_MS;
            } else {
                retry = 0;
            }
            sStatus = status;
        }
        sFlush = false;
    }
    return NULL;
}

int save_status(void) { return sStatus; }

const char *save_status_text(int status)
{
    switch (status) {
    case SAVE_WRITING: return "Saving. Do not remove the VMU or switch off the power.";
    case SAVE_NO_CARD: return "No VMU found. Progress will be saved when one is inserted.";
    case SAVE_FULL: return "Not enough free blocks on the VMU. Progress has not been saved.";
    case SAVE_OTHER: return "This VMU has a different save, which was not loaded. It is left unchanged.";
    case SAVE_DAMAGED: return "The save on the VMU is damaged and could not be loaded.";
    case SAVE_ERROR: return "The VMU could not be written.";
    default: return "";
    }
}

/* Writes the last changes before a restart. Gives up after 20 seconds. */
void save_shutdown(void)
{
    if (!sDirty && sStatus != SAVE_WRITING) return;
    for (int i = 0; i < 200 && (i == 0 || sFlush || sStatus == SAVE_WRITING); i++) {
        if (i == 0) {
            sFlush = true;
            sem_signal(&sWake);
        }
        thd_sleep(100);
    }
}

/* Loads the newest save of the first card that has one. */
void save_init(void)
{
    maple_device_t *dev;
    CardState card;
    bool loaded = false, damaged = false;
    draw_icon();
    memset(sImage, 0xff, IMAGE_SIZE);           /* an unused chip */
    int i = 0;
    for (; !loaded && (dev = maple_enum_type(i, MAPLE_FUNC_MEMCARD)) != NULL; i++) {
        examine(dev, &card, sImage, sSnapshot);
        if (card.newest >= 0) {
            loaded = true;
            sSaveId = card.header.id;
            sSequence = card.header.sequence;
        } else if (card.found != 0) {
            damaged = true;
        }
    }
    sStatus = loaded ? SAVE_OK : damaged ? SAVE_DAMAGED : i == 0 ? SAVE_NO_CARD : SAVE_OK;
    if (!loaded) sSaveId = (u32)rtc_unix_secs() * 2654435761u ^ (u32)timer_us_gettime64();
    kthread_attr_t attr = { .create_detached = true, .stack_size = 0x4000, .prio = PRIO_DEFAULT + 2, .label = "save" };
    if (thd_create_ex(&attr, save_thread, NULL) == NULL) arch_panic("save: no memory");
}

/* --- original interface ------------------------------------------------------------------------------------------ */

#define REQUEST_READ 6

void CARD_Init(void) {}
void CARD_LockBackup(u16 lock) { (void)lock; }
void CARD_UnlockBackup(u16 lock) { (void)lock; }
BOOL CARD_IdentifyBackup(u32 type) { (void)type; return TRUE; }
u32 CARD_GetResultCode(void) { return 0; }
u32 CARD_GetBackupType(void) { return 1; }

/* Reads: src = offset, dst = memory. Writes: the other way round. Finished when it returns. */
BOOL CARDi_RequestStreamCommand(u32 src, u32 dst, u32 len, void (*callback)(void *), void *arg,
                                BOOL async, u32 type, s32 retry, s32 mode)
{
    u32 offset = type == REQUEST_READ ? src : dst;
    (void)async;
    (void)retry;
    (void)mode;
    if (offset > IMAGE_SIZE) offset = IMAGE_SIZE;
    if (len > IMAGE_SIZE - offset) len = IMAGE_SIZE - offset;
    if (type == REQUEST_READ) {
        memcpy((void *)dst, sImage + offset, len);
    } else if (memcmp(sImage + offset, (const void *)src, len) != 0) {
        mutex_lock(&sLock);
        memcpy(sImage + offset, (const void *)src, len);
        sLastChange = timer_ms_gettime64();
        if (!sDirty) sFirstChange = sLastChange;
        sDirty = true;
        mutex_unlock(&sLock);
    }
    if (callback != NULL) callback(arg);
    return TRUE;
}
