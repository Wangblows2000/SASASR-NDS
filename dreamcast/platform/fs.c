/* Files (FS_*) from the disc, or from a KOS directory during development.
 *
 * FS_Init reads the whole directory tree once and keeps 12 bytes per file, so opening a file never
 * seeks. On the disc the tree comes straight from the ISO9660 records (Joliet names if present);
 * elsewhere KOS lists the directories. Path names are not case sensitive.
 *
 * One worker thread does all disc reads. While a game thread waits for it, the other game threads
 * and the picture go on (dc_os_wait_done). */
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dc_platform.h"

void dc_os_event(void);                         /* os.c */
void dc_os_wait_done(volatile bool *done);
void dc_os_loading_tick(void);

#define SECTOR 2048
#define FAD_OFFSET 150
#define WINDOW_SECTORS 16                       /* read ahead of small reads */
#define NUM_WINDOWS 4
#define DIRECT_SECTORS 64                       /* longest single transfer */
#define KEEP_FREE (1024 * 1024)                 /* main memory that dc_files_keep leaves */

/* --- index of all files and directories (no KOS calls in this part) --------------------------------- */

typedef struct {
    u32 hash;                                   /* of the lower-case path */
    u32 where;                                  /* disc: first sector; else: offset of the stored path */
    u32 size;                                   /* bytes, FS_IS_DIR for a directory */
} FsEntry;

#define FS_IS_DIR 0xffffffffu
#define FS_HASH_ROOT 0x811c9dc5u                /* FNV-1a */
#define MAX_DIR_DEPTH 12

typedef const u8 *(*SectorReader)(u32 lba);     /* the sector stays valid until the next call */

static FsEntry *sEntry;
static u32 sEntryCount, sEntryMax;
static bool sIndexError, sJoliet;

static inline u32 hash_char(u32 h, int c)
{
    return (h ^ (u32)(c >= 'A' && c <= 'Z' ? c + 32 : c)) * 0x01000193u;
}

/* Hash of parent/name, given the hash of the parent. */
static u32 hash_child(u32 h, const char *name)
{
    if (h != FS_HASH_ROOT) h = hash_char(h, '/');
    while (*name != 0) h = hash_char(h, (u8)*name++);
    return h;
}

/* Accepts both kinds of slashes, leading, double and trailing ones, "." and an archive prefix. */
static u32 hash_path(const char *path)
{
    u32 h = FS_HASH_ROOT;
    const char *colon = strchr(path, ':');
    if (colon != NULL) path = colon + 1;
    while (*path != 0) {
        const char *end = path;
        while (*end != 0 && *end != '/' && *end != '\\') end++;
        if (end != path && !(end == path + 1 && *path == '.')) {
            if (h != FS_HASH_ROOT) h = hash_char(h, '/');
            while (path != end) h = hash_char(h, (u8)*path++);
        }
        path = *end != 0 ? end + 1 : end;
    }
    return h;
}

static void index_add(u32 hash, u32 where, u32 size)
{
    if (sEntryCount == sEntryMax) {
        FsEntry *grown = realloc(sEntry, (sEntryMax + 1024) * sizeof *sEntry);
        if (grown == NULL) {
            sIndexError = true;
            return;
        }
        sEntry = grown;
        sEntryMax += 1024;
    }
    sEntry[sEntryCount++] = (FsEntry){ hash, where, size };
}

static int compare_entries(const void *a, const void *b)
{
    u32 x = ((const FsEntry *)a)->hash, y = ((const FsEntry *)b)->hash;
    return x < y ? -1 : x > y;
}

/* Sorts the index. FALSE when it is empty, incomplete or ambiguous. */
static bool index_finish(void)
{
    if (sEntryCount == 0 || sIndexError) return false;
    qsort(sEntry, sEntryCount, sizeof *sEntry, compare_entries);
    for (u32 i = 1; i < sEntryCount; i++) {
        if (sEntry[i].hash == sEntry[i - 1].hash) return false;
    }
    return true;
}

static const FsEntry *index_find(u32 hash)
{
    u32 lo = 0, hi = sEntryCount;
    while (lo < hi) {
        u32 mid = (lo + hi) / 2;
        if (sEntry[mid].hash < hash) lo = mid + 1;
        else hi = mid;
    }
    return lo < sEntryCount && sEntry[lo].hash == hash ? &sEntry[lo] : NULL;
}

static u32 get32(const u8 *p) { return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24; }

/* Name of an ISO9660 directory record as text, without the version number. */
static void record_name(const u8 *rec, char *out)
{
    u32 n = 0, len = rec[32];
    const u8 *s = rec + 33;
    if (sJoliet) {                              /* UTF-16, big endian; the game uses ASCII only */
        for (u32 i = 0; i + 1 < len; i += 2) out[n++] = s[i] != 0 ? '?' : (char)s[i + 1];
    } else {
        for (; n < len; n++) out[n] = (char)s[n];
    }
    out[n] = 0;
    char *version = strchr(out, ';');
    if (version != NULL) *version = 0;
    else version = out + n;
    if (version > out && version[-1] == '.') version[-1] = 0;
}

typedef struct {
    u32 lba, left, pos;                         /* current sector, bytes of the directory left, offset */
} DirCursor;

static DirCursor open_dir(SectorReader read, u32 lba)
{
    /* the first record of a directory describes the directory itself */
    DirCursor c = { lba, get32(read(lba) + 10), 0 };
    return c;
}

/* The next record that is not "." or "..", NULL at the end. */
static const u8 *next_record(SectorReader read, DirCursor *c)
{
    while (c->left != 0) {
        const u8 *rec = read(c->lba) + c->pos;
        if (c->pos >= 2048 - 33 || rec[0] == 0) {
            c->left = c->left > 2048 ? c->left - 2048 : 0;
            c->lba++;
            c->pos = 0;
            continue;
        }
        c->pos += rec[0];
        if (!(rec[32] == 1 && rec[33] <= 1)) return rec;
    }
    return NULL;
}

static void scan_dir(SectorReader read, u32 lba, u32 hash, int depth, u32 *end)
{
    char name[256];
    const u8 *rec;
    DirCursor c = open_dir(read, lba);
    if (depth > MAX_DIR_DEPTH) return;
    while ((rec = next_record(read, &c)) != NULL) {
        bool dir = (rec[25] & 2) != 0;
        u32 where = get32(rec + 2), size = get32(rec + 10);
        record_name(rec, name);
        u32 h = hash_child(hash, name);
        if (where + (size + 2047) / 2048 > *end) *end = where + (size + 2047) / 2048;
        index_add(h, where, dir ? FS_IS_DIR : size);
        if (dir) scan_dir(read, where, h, depth + 1, end);
    }
}

/* Indexes the directory `top` of the file system that starts at sector `base`. */
static bool index_iso(SectorReader read, u32 base, const char *top, u32 *end)
{
    char name[256];
    const u8 *rec;
    u32 root = 0;
    sJoliet = false;
    for (u32 i = 16; i < 32; i++) {
        const u8 *d = read(base + i);
        if (memcmp(d + 1, "CD001", 5) != 0 || d[0] == 255) break;
        if (d[0] == 1 && root == 0) {
            root = get32(d + 156 + 2);
        } else if (d[0] == 2 && d[88] == '%' && d[89] == '/') {
            root = get32(d + 156 + 2);
            sJoliet = true;
        }
    }
    if (root == 0) return false;
    DirCursor c = open_dir(read, root);
    while ((rec = next_record(read, &c)) != NULL) {
        record_name(rec, name);
        if ((rec[25] & 2) && strcasecmp(name, top) == 0) {
            scan_dir(read, get32(rec + 2), FS_HASH_ROOT, 0, end);
            return sEntryCount != 0;
        }
    }
    return false;
}

static void iso_list(SectorReader read, u32 lba, void (*add)(const char *name, bool dir))
{
    char name[256];
    const u8 *rec;
    DirCursor c = open_dir(read, lba);
    while ((rec = next_record(read, &c)) != NULL) {
        record_name(rec, name);
        add(name, (rec[25] & 2) != 0);
    }
}
/* --- end of the index ------------------------------------------------------------------------------------ */

/* --- disc access and read cache (index building, then only the thread that holds sDiscLock) ------ */

typedef struct {
    u32 lba;                                    /* first sector */
    u32 count;                                  /* valid sectors, 0 = empty */
    u32 used;
} Window;

static u8 sWindowData[NUM_WINDOWS][WINDOW_SECTORS * SECTOR] __attribute__((aligned(32)));
static Window sWindow[NUM_WINDOWS];
static u32 sWindowClock;
static u32 sDiscEnd;                            /* first sector behind the file system */
static mutex_t sDiscLock = MUTEX_INITIALIZER;

static volatile int sTrouble;                   /* DISC_*, for the message on the screen */
static u32 sDiscBase;                           /* first sector of the file system */
static u32 sDiscMark;                           /* sum of its volume descriptor: is it our disc? */
static u8 sMarkSector[SECTOR] __attribute__((aligned(32)));

int dc_disc_trouble(void) { return sTrouble; }

static bool disc_present(void)
{
    int status = CD_STATUS_READ_FAIL;
    return cdrom_get_status(&status, NULL) == ERR_OK && status != CD_STATUS_OPEN && status != CD_STATUS_NO_DISC;
}

/* A read with an open lid may look as if it had worked (it does in the emulator), so ask afterwards. */
static int read_checked(void *buf, u32 lba, u32 count)
{
    int r = cdrom_read_sectors_ex(buf, lba + FAD_OFFSET, count, true);
    return r == ERR_OK && !disc_present() ? ERR_NO_DISC : r;
}

static bool find_disc(u32 *base, u32 *mark)
{
    static cd_toc_t toc;
    int status, type;
    if (!disc_present() || cdrom_reinit() != ERR_OK || cdrom_get_status(&status, &type) < 0) return false;
    if (cdrom_read_toc(&toc, type == CD_GDROM) != ERR_OK) return false;
    *base = cdrom_locate_data_track(&toc);
    if (*base == 0) return false;
    *base -= FAD_OFFSET;
    if (read_checked(sMarkSector, *base + 16, 1) != ERR_OK) return false;
    *mark = 0;
    for (u32 i = 0; i < SECTOR; i++) *mark = *mark * 31 + sMarkSector[i];
    return memcmp(sMarkSector + 1, "CD001", 5) == 0;
}

/* Reads until it works: the game has no way to handle a disc error. The player gets a message while
 * the lid is open, another disc is in the drive or the sectors stay unreadable. */
static void disc_read(void *buf, u32 lba, u32 count)
{
    int tries = 0, r;
    while ((r = read_checked(buf, lba, count)) != ERR_OK) {
        u32 base, mark;
        if (++tries == 1) dbglog(DBG_WARNING, "fs: read error %d at %lu\n", r, lba);
        if (tries >= 3) sTrouble = DISC_ERROR;
        while (!find_disc(&base, &mark) || base != sDiscBase || mark != sDiscMark) {
            sTrouble = DISC_OPEN;
            thd_sleep(300);
        }
    }
    sTrouble = DISC_OK;
}

static Window *find_window(u32 lba)
{
    for (int i = 0; i < NUM_WINDOWS; i++) {
        if (lba - sWindow[i].lba < sWindow[i].count) {
            sWindow[i].used = ++sWindowClock;
            return &sWindow[i];
        }
    }
    return NULL;
}

/* The cached bytes from lba on; *avail = how many. A window begins at a multiple of its size: files that
 * lie together are often read in descending order, and so are the directories. */
static const u8 *cached(u32 lba, u32 *avail)
{
    Window *w = find_window(lba);
    if (w == NULL) {
        w = &sWindow[0];
        for (int i = 1; i < NUM_WINDOWS; i++) {
            if (sWindow[i].used < w->used) w = &sWindow[i];
        }
        u32 n = WINDOW_SECTORS, first = lba - lba % WINDOW_SECTORS;
        if (sDiscEnd > lba && sDiscEnd - first < n) n = sDiscEnd - first;
        w->count = 0;
        disc_read(sWindowData[w - sWindow], first, n);
        w->lba = first;
        w->count = n;
        w->used = ++sWindowClock;
    }
    *avail = (w->lba + w->count - lba) * SECTOR;
    return sWindowData[w - sWindow] + (lba - w->lba) * SECTOR;
}

static bool all_cached(u32 lba, u32 pos, u32 len)
{
    u32 end = lba + (pos + len - 1) / SECTOR;
    for (lba += pos / SECTOR; lba <= end; lba++) {
        if (find_window(lba) == NULL) return false;
    }
    return true;
}

static void disc_copy(u32 lba, u32 pos, u8 *dst, u32 len)
{
    lba += pos / SECTOR;
    pos %= SECTOR;
    while (len != 0) {
        u32 n;
        if (pos == 0 && len >= WINDOW_SECTORS * SECTOR && ((u32)dst & 31) == 0) {
            n = len / SECTOR;
            if (n > DIRECT_SECTORS) n = DIRECT_SECTORS;
            disc_read(dst, lba, n);
            lba += n;
            n *= SECTOR;
        } else {
            const u8 *src = cached(lba, &n);
            n -= pos;
            if (n > len) n = len;
            memcpy(dst, src + pos, n);
            pos += n;
            lba += pos / SECTOR;
            pos %= SECTOR;
        }
        dst += n;
        len -= n;
    }
}

/* --- development directory (serial/network link or romdisk) -------------------------------------- */

static bool sOnDisc;
static char *sNames;                            /* stored paths; FsEntry.where is the offset */
static u32 sNamesSize, sNamesMax;
static const char *sRoot;

static file_t sHostFile = FILEHND_INVALID;      /* the file read last stays open */
static u32 sHostWhere;

static void host_copy(u32 where, u32 pos, u8 *dst, u32 len)
{
    if (sHostFile == FILEHND_INVALID || sHostWhere != where) {
        if (sHostFile != FILEHND_INVALID) fs_close(sHostFile);
        sHostFile = fs_open(sNames + where, O_RDONLY);
        sHostWhere = where;
    }
    if (sHostFile == FILEHND_INVALID || fs_seek(sHostFile, pos, SEEK_SET) < 0 ||
        fs_read(sHostFile, dst, len) != (ssize_t)len) {
        dbglog(DBG_ERROR, "fs: cannot read %s\n", sNames + where);
        memset(dst, 0, len);
    }
}

static u32 store_name(const char *path)
{
    u32 n = strlen(path) + 1;
    if (sNamesSize + n > sNamesMax) {
        sNamesMax += 0x8000;
        sNames = realloc(sNames, sNamesMax);
        if (sNames == NULL) arch_panic("fs: no memory for the file names");
    }
    memcpy(sNames + sNamesSize, path, n);
    sNamesSize += n;
    return sNamesSize - n;
}

static void host_scan(const char *path, u32 hash)
{
    char full[256];
    file_t d = fs_open(path, O_RDONLY | O_DIR);
    const dirent_t *e;
    if (d == FILEHND_INVALID) return;
    while ((e = fs_readdir(d)) != NULL) {
        if (e->name[0] == '.') continue;
        if (snprintf(full, sizeof full, "%s/%s", path, e->name) >= (int)sizeof full) continue;
        u32 h = hash_child(hash, e->name);
        bool dir = e->size < 0 || (e->attr & O_DIR) != 0;
        index_add(h, store_name(full), dir ? FS_IS_DIR : (u32)e->size);
        if (dir) host_scan(full, h);
    }
    fs_close(d);
}

/* --- building the index ------------------------------------------------------------------------------ */

/* The directories lie together, about 270 sectors, but the scan goes to and fro between parents and
 * children: keep what has been read until the index is complete. */
#define INDEX_WINDOWS 12
#define INDEX_SECTORS 32

static u8 *sIndexData;
static u32 sIndexLba[INDEX_WINDOWS], sIndexNext;

static const u8 *index_read(u32 lba)
{
    u32 first = lba - lba % INDEX_SECTORS, i;
    if (sIndexData == NULL || first < sDiscBase) {
        u32 avail;
        return cached(lba, &avail);
    }
    for (i = 0; i < INDEX_WINDOWS && sIndexLba[i] != first; i++) {}
    if (i == INDEX_WINDOWS) {
        i = sIndexNext++ % INDEX_WINDOWS;
        disc_read(sIndexData + i * INDEX_SECTORS * SECTOR, first, INDEX_SECTORS);
        sIndexLba[i] = first;
    }
    return sIndexData + (i * INDEX_SECTORS + lba % INDEX_SECTORS) * SECTOR;
}

static bool index_disc(void)
{
    if (!find_disc(&sDiscBase, &sDiscMark)) return false;
    memset(sIndexLba, 0, sizeof sIndexLba);
    sIndexData = memalign(32, INDEX_WINDOWS * INDEX_SECTORS * SECTOR);
    bool ok = index_iso(index_read, sDiscBase, "data", &sDiscEnd);
    free(sIndexData);
    sIndexData = NULL;
    return ok;
}

/* Start with an open lid, after a restart: there is no font yet except the one of the console. */
static void wait_for_disc(void)
{
    static const char kText[] = "PLEASE INSERT THE GAME DISC";
    bfont_draw_str(vram_s + 640 * 228 + (640 - 12 * (sizeof kText - 1)) / 2, 640, true, kText);
    while (!index_disc()) {
        dc_boot_alive();
        thd_sleep(300);
    }
    vid_clear(0, 0, 0);
}

/* --- requests --------------------------------------------------------------------------------------------- */

typedef struct {
    u32 where, pos, len;
    u8 *dst;
    volatile bool *done;
} Request;

#define NUM_REQUESTS 8
static Request sRequest[NUM_REQUESTS];
static u32 sFirst, sUsed;                       /* protected by irq_disable */
static semaphore_t sWork = SEM_INITIALIZER(0);
static semaphore_t sSpace = SEM_INITIALIZER(NUM_REQUESTS);

/* Long reads give the lock back between parts, so that music streaming gets its turn. */
static void read_locked(u32 where, u32 pos, u8 *dst, u32 len)
{
    while (len != 0) {
        u32 n = len > DIRECT_SECTORS * SECTOR ? DIRECT_SECTORS * SECTOR : len;
        mutex_lock(&sDiscLock);
        if (sOnDisc) disc_copy(where, pos, dst, n);
        else host_copy(where, pos, dst, n);
        mutex_unlock(&sDiscLock);
        pos += n;
        dst += n;
        len -= n;
        if (len != 0) thd_pass();   /* the lock is not handed over: let a waiting reader take it */
    }
}

static void perform(const Request *r) { read_locked(r->where, r->pos, r->dst, r->len); }

static void *worker(void *unused)
{
    (void)unused;
    for (;;) {
        sem_wait(&sWork);
        u32 old = irq_disable();
        Request r = sRequest[sFirst];
        sFirst = (sFirst + 1) % NUM_REQUESTS;
        sUsed--;
        irq_restore(old);
        sem_signal(&sSpace);
        perform(&r);
        *r.done = true;
        dc_os_event();
    }
    return NULL;
}

static void submit(const FsEntry *e, u32 pos, void *dst, u32 len, volatile bool *done)
{
    *done = false;
    sem_wait(&sSpace);
    u32 old = irq_disable();
    sRequest[(sFirst + sUsed++) % NUM_REQUESTS] = (Request){ e->where, pos, len, dst, done };
    irq_restore(old);
    sem_signal(&sWork);
}

/* --- groups of files in main memory (voices.c). Only the main thread uses these functions; the worker fills
 * the memory a piece at a time, so that other reads get their turn. */

#define MAX_KEPT 8

static struct {
    u32 first, count;                           /* sectors on the disc */
    u32 loaded;                                 /* how many of them are in memory */
    u8 *data;
} sKept[MAX_KEPT];
static int sKeptCount;
static volatile bool sPieceDone = true;
static u32 *sPieceOwner, sPieceSectors;

static bool kept_copy(const FsEntry *e, u32 pos, void *dst, u32 len)
{
    for (int i = 0; i < sKeptCount; i++) {
        u32 at = e->where - sKept[i].first;
        if (at < sKept[i].count && at * SECTOR + pos + len <= sKept[i].loaded * SECTOR) {
            memcpy(dst, sKept[i].data + at * SECTOR + pos, len);
            return true;
        }
    }
    return false;
}

/* The sectors of a file, or false when it does not come from the disc. */
bool dc_file_sectors(const char *path, u32 *first, u32 *end)
{
    const FsEntry *e = index_find(hash_path(path));
    if (!sOnDisc || e == NULL || e->size == FS_IS_DIR) return false;
    *first = e->where;
    *end = e->where + (e->size + SECTOR - 1) / SECTOR;
    return true;
}

/* False when there is no memory for them. */
bool dc_files_keep(u32 first, u32 end)
{
    for (int i = 0; i < sKeptCount; i++) {
        if (sKept[i].first == first) return true;
    }
    u8 *data = sKeptCount < MAX_KEPT && dc_memory_free() > (end - first) * SECTOR + KEEP_FREE
                   ? memalign(32, (end - first) * SECTOR) : NULL;
    if (data == NULL) return false;
    sKept[sKeptCount].first = first;
    sKept[sKeptCount].count = end - first;
    sKept[sKeptCount].loaded = 0;
    sKept[sKeptCount++].data = data;
    return true;
}

/* Once per frame: takes over the piece that is ready and asks for the next one. */
void dc_files_keep_frame(void)
{
    if (!sPieceDone) return;
    if (sPieceOwner != NULL) *sPieceOwner += sPieceSectors;
    sPieceOwner = NULL;
    for (int i = 0; i < sKeptCount; i++) {
        u32 at = sKept[i].loaded, n = sKept[i].count - at;
        if (n == 0) continue;
        if (n > DIRECT_SECTORS) n = DIRECT_SECTORS;
        FsEntry piece = { .where = sKept[i].first + at };
        sPieceOwner = &sKept[i].loaded;
        sPieceSectors = n;
        submit(&piece, 0, sKept[i].data + at * SECTOR, n * SECTOR, &sPieceDone);
        return;
    }
}

/* Frees the memory; false while the worker still writes to it. */
bool dc_files_drop(void)
{
    if (!sPieceDone) return false;
    sPieceOwner = NULL;
    while (sKeptCount > 0) free(sKept[--sKeptCount].data);
    return true;
}

static void read_now(const FsEntry *e, u32 pos, void *dst, u32 len)
{
    volatile bool done;
    if (kept_copy(e, pos, dst, len)) return;
    if (sOnDisc && mutex_trylock(&sDiscLock) == 0) {
        bool hit = all_cached(e->where, pos, len);
        if (hit) disc_copy(e->where, pos, dst, len);
        mutex_unlock(&sDiscLock);
        if (hit) {
            dc_os_loading_tick();
            return;
        }
    }
    submit(e, pos, dst, len, &done);
    dc_os_wait_done(&done);
}

/* --- files for other platform modules (music, movie) --------------------------------------------------------
 * All disc access goes through this file: a second reader (the KOS file system) would reset the drive
 * under a running transfer. Callable from any thread. */

bool dc_file_open(DcFile *f, const char *path)
{
    const FsEntry *e = index_find(hash_path(path));
    f->id = e != NULL && e->size != FS_IS_DIR ? e - sEntry : -1;
    f->pos = 0;
    f->size = f->id >= 0 ? e->size : 0;
    return f->id >= 0;
}

/* Returns the number of bytes read, less than len only at the end of the file. */
u32 dc_file_read(DcFile *f, void *dst, u32 len)
{
    if (f->id < 0 || f->pos >= f->size) return 0;
    if (len > f->size - f->pos) len = f->size - f->pos;
    read_locked(sEntry[f->id].where, f->pos, dst, len);
    f->pos += len;
    return len;
}

/* Reads a whole file as the last access to the disc: every later read of another thread waits for
 * ever, so nothing is written to memory while the next program starts. */
bool dc_file_read_last(DcFile *f, void *dst)
{
    if (f->id < 0) return false;
    mutex_lock(&sDiscLock);
    if (sOnDisc) disc_copy(sEntry[f->id].where, 0, dst, f->size);
    else host_copy(sEntry[f->id].where, 0, dst, f->size);
    return true;
}

/* --- original interface ------------------------------------------------------------------------------------- */

typedef struct {                                /* same offsets as the original structure */
    void *next;
    volatile bool done;                         /* 04: end of the asynchronous read */
    void *archive;                              /* 08 */
    u32 stat;                                   /* 0c */
    void *argument;
    u32 error;                                  /* 14 */
    u32 queue[2];
    u32 id;                                     /* 20: index of the entry */
    u32 top, bottom, pos;                       /* 24: read directly by the movie player */
    u32 arg[6];
} FSFile;
_Static_assert(sizeof(FSFile) == 0x48, "FSFile is allocated by the game");

typedef struct {
    void *archive;                              /* not NULL when valid */
    u32 id;
} FSFileID;

typedef struct {
    void *archive;
    u32 id, pos;
    u32 isDir, nameLength;
    char name[0x80];
} FSDirEntry;

#define STAT_BUSY 0x01
#define STAT_FILE 0x10
#define STAT_DIR 0x20
#define STAT_INIT 0x2300

static u8 sArchive[4];                          /* only its address matters */
static bool sReady;

static const FsEntry *find_path(const char *path, bool dir)
{
    const FsEntry *e = index_find(hash_path(path));
    return e != NULL && (e->size == FS_IS_DIR) == dir ? e : NULL;
}

void FS_Init(s32 dma)
{
    static const char *const kRoots[] = { "/pc/data", "/pc/extract/eur/files", "/rd/data", "/rd" };
    (void)dma;
    if (sReady) return;
    sReady = true;
    sOnDisc = index_disc();
    for (u32 i = 0; !sOnDisc && sEntryCount == 0 && i < sizeof kRoots / sizeof kRoots[0]; i++) {
        sRoot = kRoots[i];
        host_scan(sRoot, FS_HASH_ROOT);
    }
    if (!sOnDisc && sEntryCount == 0) {
        wait_for_disc();
        sOnDisc = true;
    }
    if (!index_finish()) arch_panic("fs: no game files found, or two names with the same hash");
    dbglog(DBG_INFO, "fs: %lu entries from %s\n", sEntryCount, sOnDisc ? "disc" : sRoot);
    kthread_attr_t attr = { .create_detached = true, .stack_size = 0x4000, .prio = 6, .label = "files" };
    if (thd_create_ex(&attr, worker, NULL) == NULL) arch_panic("fs: no memory");
}

/* The tables are in memory already. The game allocates what the first call asks for. */
u32 FS_TryLoadTable(void *mem, u32 size) { (void)mem; (void)size; return 32; }
s32 FS_SetDefaultDMA(s32 dma) { static s32 current = 2; s32 old = current; current = dma; return old; }
BOOL FS_SetCurrentDirectory(const char *path) { (void)path; return TRUE; } /* only the root is used */
void FS_SetSeekCache(FSFile *f, void *buf, u32 size) { (void)f; (void)buf; (void)size; }

void FS_InitFile(FSFile *f)
{
    memset(f, 0, 0x20);
    f->done = true;
    f->stat = STAT_INIT;
}

BOOL FS_ConvertPathToFileID(FSFileID *id, const char *path)
{
    const FsEntry *e = find_path(path, false);
    if (e == NULL) return FALSE;
    id->archive = sArchive;
    id->id = (u32)(e - sEntry);
    return TRUE;
}

BOOL FS_OpenFileFast(FSFile *f, FSFileID id)
{
    if (id.archive == NULL || id.id >= sEntryCount) return FALSE;
    f->archive = sArchive;
    f->id = id.id;
    f->top = 0;
    f->bottom = (&sEntry[id.id])->size;
    f->pos = 0;
    f->done = true;
    f->stat = (f->stat & ~(STAT_DIR | STAT_BUSY)) | STAT_FILE;
    return TRUE;
}

BOOL FS_OpenFileEx(FSFile *f, const char *path, u32 mode)
{
    FSFileID id;
    (void)mode;
    return FS_ConvertPathToFileID(&id, path) && FS_OpenFileFast(f, id);
}

BOOL FS_OpenFile(FSFile *f, const char *path) { return FS_OpenFileEx(f, path, 1); }

BOOL FS_WaitAsync(FSFile *f)
{
    if (!f->done) dc_os_wait_done(&f->done);
    f->stat &= ~STAT_BUSY;
    return TRUE;
}

/* A read that has started is short; letting it finish keeps the target buffer safe. */
void FS_CancelFile(FSFile *f) { FS_WaitAsync(f); }

BOOL FS_CloseFile(FSFile *f)
{
    if (f->stat & STAT_FILE) FS_WaitAsync(f);
    f->archive = NULL;
    f->stat &= ~(STAT_FILE | STAT_DIR);
    return TRUE;
}

u32 FS_GetLength(FSFile *f) { return f->bottom - f->top; }
u32 FS_GetPosition(FSFile *f) { return f->pos - f->top; }

BOOL FS_SeekFile(FSFile *f, s32 offset, u32 origin)
{
    s32 pos = offset + (s32)(origin == 1 ? f->pos : origin == 2 ? f->bottom : f->top);
    if (pos < (s32)f->top) pos = f->top;
    if (pos > (s32)f->bottom) pos = f->bottom;
    f->pos = pos;
    return TRUE;
}

static s32 clamp_length(const FSFile *f, s32 len)
{
    s32 left = f->bottom - f->pos;
    return len < 0 ? 0 : len > left ? left : len;
}

s32 FS_ReadFile(FSFile *f, void *dst, s32 len)
{
    if (!(f->stat & STAT_FILE)) return -1;
    FS_WaitAsync(f);
    len = clamp_length(f, len);
    if (len > 0) {
        read_now((&sEntry[f->id]), f->pos, dst, len);
        f->pos += len;
    }
    return len;
}

s32 FS_ReadFileAsync(FSFile *f, void *dst, s32 len)
{
    if (!(f->stat & STAT_FILE)) return -1;
    FS_WaitAsync(f);
    len = clamp_length(f, len);
    if (len > 0) {
        f->stat |= STAT_BUSY;
        submit((&sEntry[f->id]), f->pos, dst, len, &f->done);
        f->pos += len;
    }
    return len;
}

/* --- directories: the names of one directory at a time, sorted as in the original file table ------- */

#define MAX_LISTED 256
static struct {
    u32 id;
    u32 count;
    char *name[MAX_LISTED];
    bool isDir[MAX_LISTED];
} sList = { .id = ~0u };

static void list_add(const char *name, bool dir)
{
    u32 i = sList.count;
    char *copy = sList.count < MAX_LISTED ? strdup(name) : NULL;
    if (copy == NULL) return;
    for (; i > 0 && strcasecmp(sList.name[i - 1], copy) > 0; i--) {
        sList.name[i] = sList.name[i - 1];
        sList.isDir[i] = sList.isDir[i - 1];
    }
    sList.name[i] = copy;
    sList.isDir[i] = dir;
    sList.count++;
}

static void list_load(u32 id)
{
    if (sList.id == id) return;
    while (sList.count != 0) free(sList.name[--sList.count]);
    sList.id = id;
    mutex_lock(&sDiscLock);
    if (sOnDisc) {
        iso_list(index_read, (&sEntry[id])->where, list_add);
    } else {
        file_t d = fs_open(sNames + (&sEntry[id])->where, O_RDONLY | O_DIR);
        const dirent_t *e;
        while (d != FILEHND_INVALID && (e = fs_readdir(d)) != NULL) {
            if (e->name[0] != '.') list_add(e->name, e->size < 0 || (e->attr & O_DIR) != 0);
        }
        if (d != FILEHND_INVALID) fs_close(d);
    }
    mutex_unlock(&sDiscLock);
}

BOOL FS_FindDir(FSFile *f, const char *path)
{
    const FsEntry *e = find_path(path, true);
    if (e == NULL) return FALSE;
    f->archive = sArchive;
    f->id = (u32)(e - sEntry);
    f->pos = 0;
    f->stat = (f->stat & ~STAT_FILE) | STAT_DIR;
    return TRUE;
}

BOOL FS_ReadDir(FSFile *f, FSDirEntry *entry)
{
    if (!(f->stat & STAT_DIR)) return FALSE;
    list_load(f->id);
    if (f->pos >= sList.count) return FALSE;
    entry->archive = sArchive;
    entry->id = f->pos;
    entry->pos = f->pos;
    entry->isDir = sList.isDir[f->pos];
    entry->nameLength = strlen(sList.name[f->pos]);
    if (entry->nameLength > sizeof entry->name - 1) entry->nameLength = sizeof entry->name - 1;
    memcpy(entry->name, sList.name[f->pos], entry->nameLength);
    entry->name[entry->nameLength] = 0;
    f->pos++;
    return TRUE;
}

BOOL FS_RewindDir(FSFile *f)
{
    f->pos = 0;
    return TRUE;
}
