/*
 * retroduo_headless — headless libretro harness for P00 engine evaluation.
 *
 * Copyright (c) 2026 SwiftUp Solutions. Original RetroDuo code; internal
 * test tool, never shipped in a release build. Repository licence: ADR-001.
 *
 * The harness is linked statically against exactly one libretro core and
 * drives it without video/audio output. It measures what netplay needs:
 *   run      deterministic run with scripted inputs, periodic state hashes,
 *            optional state export/import at a given frame
 *   replay   in-process save -> continue -> restore -> replay comparison,
 *            serialization idempotence checks
 *   bench    frame time, serialize/unserialize time, rollback window cost
 *   fuzzstate  feeds mutated save states to retro_unserialize (robustness)
 * Results are printed as one JSON object on stdout; diagnostics on stderr.
 *
 * Hash: FNV-1a 64-bit over the core's serialized state. This is an
 * evaluation digest, not the canonical production hash (see ADR-005).
 */
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "libretro.h"

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <time.h>
#endif

#ifndef HARNESS_CORE_LABEL
#define HARNESS_CORE_LABEL "unknown"
#endif

#define MAX_FRAMES 2000000u
#define EXIT_USAGE 2
#define EXIT_LOAD 3
#define EXIT_MISMATCH 4
#define EXIT_SERIALIZE 5

/* ------------------------------------------------------------------ utils */

static uint64_t now_ns(void)
{
#if defined(_WIN32)
    static LARGE_INTEGER freq;
    LARGE_INTEGER t;
    if (freq.QuadPart == 0)
        QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&t);
    return (uint64_t)((double)t.QuadPart * 1e9 / (double)freq.QuadPart);
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
#endif
}

#define FNV_OFFSET 0xcbf29ce484222325ull
#define FNV_PRIME 0x100000001b3ull

static uint64_t fnv1a(uint64_t h, const void *data, size_t len)
{
    const uint8_t *p = (const uint8_t *)data;
    size_t i;
    for (i = 0; i < len; i++) {
        h ^= p[i];
        h *= FNV_PRIME;
    }
    return h;
}

static uint32_t xorshift32(uint32_t *s)
{
    uint32_t x = *s;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *s = x;
    return x;
}

static int cmp_u64(const void *a, const void *b)
{
    uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
    return (x > y) - (x < y);
}

static double percentile_us(uint64_t *v, size_t n, double p)
{
    size_t idx;
    if (n == 0)
        return 0.0;
    qsort(v, n, sizeof(*v), cmp_u64);
    idx = (size_t)(p * (double)(n - 1) + 0.5);
    return (double)v[idx] / 1000.0;
}

static void *xmalloc(size_t n)
{
    void *p = malloc(n ? n : 1);
    if (!p) {
        fprintf(stderr, "out of memory (%zu bytes)\n", n);
        exit(EXIT_LOAD);
    }
    return p;
}

/* -------------------------------------------------------- core callbacks */

static enum retro_pixel_format g_pixfmt = RETRO_PIXEL_FORMAT_0RGB1555;
static uint64_t g_quirks;
static bool g_quirks_set;
static uint16_t g_input[2];      /* libretro joypad bitmask per port */
static bool g_want_fb_hash;
static uint64_t g_fb_hash = FNV_OFFSET;
static unsigned g_fb_w, g_fb_h;
static uint64_t g_audio_hash = FNV_OFFSET;
static uint64_t g_audio_frames;
static bool g_log_quiet = true;

static void RETRO_CALLCONV core_log(enum retro_log_level level, const char *fmt, ...)
{
    va_list ap;
    if (g_log_quiet && level < RETRO_LOG_WARN)
        return;
    va_start(ap, fmt);
    fprintf(stderr, "[core] ");
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}

static bool RETRO_CALLCONV env_cb(unsigned cmd, void *data)
{
    switch (cmd) {
    case RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY:
    case RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY:
        *(const char **)data = ".";
        return true;
    case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT:
        g_pixfmt = *(const enum retro_pixel_format *)data;
        return true;
    case RETRO_ENVIRONMENT_GET_LOG_INTERFACE:
        ((struct retro_log_callback *)data)->log = core_log;
        return true;
    case RETRO_ENVIRONMENT_GET_CAN_DUPE:
        *(bool *)data = true;
        return true;
    case RETRO_ENVIRONMENT_SET_SERIALIZATION_QUIRKS:
        g_quirks = *(const uint64_t *)data;
        g_quirks_set = true;
        return true;
    case RETRO_ENVIRONMENT_GET_INPUT_BITMASKS:
        return true;
    case RETRO_ENVIRONMENT_GET_AUDIO_VIDEO_ENABLE:
        if (data)
            *(int *)data = 3; /* video + audio enabled: full emulation */
        return true;
    case RETRO_ENVIRONMENT_GET_VARIABLE:
        /* No overrides: core defaults. RetroDuo must pin options (ADR-005). */
        return false;
    case RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE:
        *(bool *)data = false;
        return true;
    default:
        return false;
    }
}

static void RETRO_CALLCONV video_cb(const void *data, unsigned w, unsigned h, size_t pitch)
{
    unsigned bpp, y;
    if (!g_want_fb_hash || !data)
        return; /* NULL = dupe: previous frame unchanged */
    bpp = (g_pixfmt == RETRO_PIXEL_FORMAT_XRGB8888) ? 4 : 2;
    g_fb_hash = FNV_OFFSET;
    for (y = 0; y < h; y++)
        g_fb_hash = fnv1a(g_fb_hash, (const uint8_t *)data + (size_t)y * pitch, (size_t)w * bpp);
    g_fb_w = w;
    g_fb_h = h;
}

static void RETRO_CALLCONV audio_cb(int16_t l, int16_t r)
{
    int16_t s[2];
    s[0] = l;
    s[1] = r;
    g_audio_hash = fnv1a(g_audio_hash, s, sizeof(s));
    g_audio_frames++;
}

static size_t RETRO_CALLCONV audio_batch_cb(const int16_t *data, size_t frames)
{
    g_audio_hash = fnv1a(g_audio_hash, data, frames * 2 * sizeof(int16_t));
    g_audio_frames += frames;
    return frames;
}

static void RETRO_CALLCONV input_poll_cb(void) {}

static int16_t RETRO_CALLCONV input_state_cb(unsigned port, unsigned device, unsigned index, unsigned id)
{
    (void)index;
    if (port > 1 || (device & RETRO_DEVICE_MASK) != RETRO_DEVICE_JOYPAD)
        return 0;
    if (id == RETRO_DEVICE_ID_JOYPAD_MASK)
        return (int16_t)g_input[port];
    if (id > 15)
        return 0;
    return (int16_t)((g_input[port] >> id) & 1u);
}

/* ------------------------------------------------------ scripted inputs */

/* NES buttons as libretro joypad ids. */
static const unsigned k_buttons[] = {
    RETRO_DEVICE_ID_JOYPAD_B, RETRO_DEVICE_ID_JOYPAD_SELECT,
    RETRO_DEVICE_ID_JOYPAD_START, RETRO_DEVICE_ID_JOYPAD_UP,
    RETRO_DEVICE_ID_JOYPAD_DOWN, RETRO_DEVICE_ID_JOYPAD_LEFT,
    RETRO_DEVICE_ID_JOYPAD_RIGHT, RETRO_DEVICE_ID_JOYPAD_A,
};

/* inputs[f*2 + port]: pure function of (seed, frame) so replays are exact. */
static uint16_t *make_inputs(uint32_t seed, unsigned frames)
{
    uint16_t *in = (uint16_t *)xmalloc((size_t)frames * 2 * sizeof(uint16_t));
    unsigned port;
    for (port = 0; port < 2; port++) {
        uint32_t s = seed ^ (0x9E3779B9u * (port + 1));
        unsigned f = 0;
        if (s == 0)
            s = 1;
        while (f < frames) {
            unsigned hold = 1 + xorshift32(&s) % 12;
            uint32_t r = xorshift32(&s);
            uint16_t mask = 0;
            unsigned b;
            for (b = 0; b < sizeof(k_buttons) / sizeof(k_buttons[0]); b++)
                if (r & (1u << (b * 3)))
                    mask |= (uint16_t)(1u << k_buttons[b]);
            if ((r >> 30) == 0)
                mask &= (uint16_t)~(1u << RETRO_DEVICE_ID_JOYPAD_START);
            while (hold-- && f < frames)
                in[(size_t)f++ * 2 + port] = mask;
        }
    }
    return in;
}

/* --------------------------------------------------------------- session */

typedef struct {
    uint8_t *rom;
    size_t rom_size;
    size_t state_size;
    struct retro_system_av_info av;
    struct retro_system_info info;
} session_t;

static uint8_t *read_file(const char *path, size_t *size)
{
    FILE *f = fopen(path, "rb");
    long n;
    uint8_t *buf;
    if (!f)
        return NULL;
    if (fseek(f, 0, SEEK_END) != 0 || (n = ftell(f)) < 0 || fseek(f, 0, SEEK_SET) != 0) {
        fclose(f);
        return NULL;
    }
    if (n > 64L * 1024 * 1024) { /* bounded: NES images are far smaller */
        fclose(f);
        return NULL;
    }
    buf = (uint8_t *)xmalloc((size_t)n);
    if (fread(buf, 1, (size_t)n, f) != (size_t)n) {
        fclose(f);
        free(buf);
        return NULL;
    }
    fclose(f);
    *size = (size_t)n;
    return buf;
}

static bool write_file(const char *path, const void *data, size_t size)
{
    FILE *f = fopen(path, "wb");
    bool ok;
    if (!f)
        return false;
    ok = fwrite(data, 1, size, f) == size;
    return (fclose(f) == 0) && ok;
}

static bool session_open(session_t *s, const char *rom_path)
{
    struct retro_game_info game;
    memset(s, 0, sizeof(*s));
    s->rom = read_file(rom_path, &s->rom_size);
    if (!s->rom) {
        fprintf(stderr, "cannot read ROM %s\n", rom_path);
        return false;
    }
    retro_set_environment(env_cb);
    retro_set_video_refresh(video_cb);
    retro_set_audio_sample(audio_cb);
    retro_set_audio_sample_batch(audio_batch_cb);
    retro_set_input_poll(input_poll_cb);
    retro_set_input_state(input_state_cb);
    retro_init();
    retro_get_system_info(&s->info);
    memset(&game, 0, sizeof(game));
    game.path = rom_path;
    game.data = s->rom;
    game.size = s->rom_size;
    if (!retro_load_game(&game)) {
        fprintf(stderr, "retro_load_game failed\n");
        retro_deinit();
        return false;
    }
    retro_set_controller_port_device(0, RETRO_DEVICE_JOYPAD);
    retro_set_controller_port_device(1, RETRO_DEVICE_JOYPAD);
    retro_get_system_av_info(&s->av);
    return true;
}

static void session_close(session_t *s)
{
    retro_unload_game();
    retro_deinit();
    free(s->rom);
    s->rom = NULL;
}

/* Negative control: flip one button of port 2 at a given frame so that the
 * comparison tests can be shown to detect a divergence. */
static unsigned g_perturb_frame = 0xFFFFFFFFu;
static bool g_perturb_active;

static void step(const uint16_t *inputs, unsigned frame)
{
    g_input[0] = inputs[(size_t)frame * 2];
    g_input[1] = inputs[(size_t)frame * 2 + 1];
    if (g_perturb_active && frame == g_perturb_frame)
        g_input[1] ^= (uint16_t)(1u << RETRO_DEVICE_ID_JOYPAD_RIGHT);
    retro_run();
}

/* Serialize into buf (capacity cap). Returns size or 0 on failure. Some
 * cores report a size that can change after the first frames. */
static size_t snapshot(uint8_t **buf, size_t *cap)
{
    size_t n = retro_serialize_size();
    if (n == 0)
        return 0;
    if (n > *cap) {
        free(*buf);
        *buf = (uint8_t *)xmalloc(n);
        *cap = n;
    }
    memset(*buf, 0, n);
    return retro_serialize(*buf, n) ? n : 0;
}

static uint64_t wram_hash(size_t *size_out, char hex_out[65])
{
    const uint8_t *ram = (const uint8_t *)retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
    size_t n = retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM);
    size_t i;
    *size_out = ram ? n : 0;
    hex_out[0] = 0;
    if (!ram || n == 0)
        return 0;
    for (i = 0; i < 32 && i < n; i++)
        sprintf(hex_out + i * 2, "%02x", ram[i]);
    return fnv1a(FNV_OFFSET, ram, n);
}

static void print_common(const session_t *s)
{
    printf("\"core\":\"%s\",\"library_name\":\"%s\",\"library_version\":\"%s\","
           "\"fps\":%.6f,\"sample_rate\":%.3f,\"base_width\":%u,\"base_height\":%u,"
           "\"pixel_format\":%d,\"serialization_quirks\":%llu,\"quirks_reported\":%s,"
           "\"rom_bytes\":%zu,\"rom_fnv\":\"%016llx\"",
           HARNESS_CORE_LABEL, s->info.library_name ? s->info.library_name : "",
           s->info.library_version ? s->info.library_version : "", s->av.timing.fps,
           s->av.timing.sample_rate, s->av.geometry.base_width, s->av.geometry.base_height,
           (int)g_pixfmt, (unsigned long long)g_quirks, g_quirks_set ? "true" : "false",
           s->rom_size, (unsigned long long)fnv1a(FNV_OFFSET, s->rom, s->rom_size));
}

/* ------------------------------------------------------------- commands */

typedef struct {
    const char *rom;
    unsigned frames;
    uint32_t seed;
    unsigned interval;
    unsigned at;
    unsigned iters;
    const char *state_out;
    const char *state_in;
    bool verbose;
} opts_t;

static int cmd_run(const opts_t *o)
{
    session_t s;
    uint16_t *inputs;
    uint8_t *buf = NULL;
    size_t cap = 0, n, wram_size;
    unsigned f, start = 0, checkpoints = 0;
    uint64_t chain = FNV_OFFSET, last_state = 0, t0, t1, wh;
    uint64_t first_hashes[3] = {0, 0, 0};
    char wram_hex[65];

    if (!session_open(&s, o->rom))
        return EXIT_LOAD;
    inputs = make_inputs(o->seed, o->frames);

    if (o->state_in) {
        size_t in_size;
        uint8_t *in = read_file(o->state_in, &in_size);
        /* Libretro cores may require one frame before unserialize. */
        retro_run();
        if (!in || !retro_unserialize(in, in_size)) {
            fprintf(stderr, "unserialize of %s failed\n", o->state_in);
            free(in);
            session_close(&s);
            return EXIT_SERIALIZE;
        }
        free(in);
        start = o->at;
    }

    g_perturb_active = true;
    t0 = now_ns();
    for (f = start; f < o->frames; f++) {
        g_want_fb_hash = ((f + 1) % o->interval == 0) || (f + 1 == o->frames);
        step(inputs, f);
        if (o->state_out && f + 1 == o->at) {
            n = snapshot(&buf, &cap);
            if (!n || !write_file(o->state_out, buf, n)) {
                fprintf(stderr, "state export failed\n");
                session_close(&s);
                return EXIT_SERIALIZE;
            }
        }
        if ((f + 1) % o->interval == 0) {
            n = snapshot(&buf, &cap);
            if (!n) {
                fprintf(stderr, "serialize failed at frame %u\n", f + 1);
                session_close(&s);
                return EXIT_SERIALIZE;
            }
            last_state = fnv1a(FNV_OFFSET, buf, n);
            chain = fnv1a(chain, &last_state, sizeof(last_state));
            if (checkpoints < 3)
                first_hashes[checkpoints] = last_state;
            checkpoints++;
            if (o->verbose)
                fprintf(stderr, "frame %u state %016llx\n", f + 1, (unsigned long long)last_state);
        }
    }
    t1 = now_ns();
    n = snapshot(&buf, &cap);
    last_state = n ? fnv1a(FNV_OFFSET, buf, n) : 0;
    wh = wram_hash(&wram_size, wram_hex);

    printf("{\"command\":\"run\",");
    print_common(&s);
    printf(",\"seed\":%u,\"start_frame\":%u,\"frames\":%u,\"interval\":%u,\"checkpoints\":%u,"
           "\"checkpoint_chain\":\"%016llx\",\"first_checkpoints\":[\"%016llx\",\"%016llx\",\"%016llx\"],"
           "\"final_state\":\"%016llx\",\"state_size\":%zu,\"wram_size\":%zu,\"wram_hash\":\"%016llx\","
           "\"wram_head\":\"%s\",\"fb_hash\":\"%016llx\",\"fb_w\":%u,\"fb_h\":%u,"
           "\"audio_hash\":\"%016llx\",\"audio_frames\":%llu,\"wall_ms\":%.3f,\"emu_fps\":%.1f}\n",
           o->seed, start, o->frames, o->interval, checkpoints, (unsigned long long)chain,
           (unsigned long long)first_hashes[0], (unsigned long long)first_hashes[1],
           (unsigned long long)first_hashes[2], (unsigned long long)last_state, n, wram_size,
           (unsigned long long)wh, wram_hex, (unsigned long long)g_fb_hash, g_fb_w, g_fb_h,
           (unsigned long long)g_audio_hash, (unsigned long long)g_audio_frames,
           (double)(t1 - t0) / 1e6,
           (double)(o->frames - start) / ((double)(t1 - t0) / 1e9));
    free(buf);
    free(inputs);
    session_close(&s);
    return 0;
}

static int cmd_replay(const opts_t *o)
{
    session_t s;
    uint16_t *inputs;
    uint8_t *snap = NULL, *b1 = NULL, *b2 = NULL;
    size_t snap_cap = 0, c1 = 0, c2 = 0, snap_n, n1, n2;
    unsigned f, ncp = 0, mismatches = 0, first_bad = 0;
    uint64_t *ref;
    bool double_ser_equal, roundtrip_equal;
    int rc = 0;

    if (o->at == 0 || o->at >= o->frames) {
        fprintf(stderr, "replay needs 0 < --at < --frames\n");
        return EXIT_USAGE;
    }
    if (!session_open(&s, o->rom))
        return EXIT_LOAD;
    inputs = make_inputs(o->seed, o->frames);
    ref = (uint64_t *)xmalloc(((o->frames - o->at) / o->interval + 2) * sizeof(uint64_t));

    for (f = 0; f < o->at; f++)
        step(inputs, f);

    /* Serialization idempotence at the snapshot frame. */
    snap_n = snapshot(&snap, &snap_cap);
    n1 = snapshot(&b1, &c1);
    double_ser_equal = snap_n && snap_n == n1 && memcmp(snap, b1, n1) == 0;
    if (!snap_n || !retro_unserialize(snap, snap_n)) {
        fprintf(stderr, "unserialize of fresh snapshot failed\n");
        rc = EXIT_SERIALIZE;
        goto out;
    }
    n2 = snapshot(&b2, &c2);
    roundtrip_equal = n2 == snap_n && memcmp(snap, b2, n2) == 0;

    /* Reference: continue from the snapshot frame. */
    for (f = o->at; f < o->frames; f++) {
        step(inputs, f);
        if ((f + 1 - o->at) % o->interval == 0 || f + 1 == o->frames) {
            n1 = snapshot(&b1, &c1);
            ref[ncp++] = fnv1a(FNV_OFFSET, b1, n1);
        }
    }
    /* Rewind to the snapshot and replay the same inputs. */
    g_perturb_active = true;
    if (!retro_unserialize(snap, snap_n)) {
        rc = EXIT_SERIALIZE;
        goto out;
    }
    ncp = 0;
    for (f = o->at; f < o->frames; f++) {
        step(inputs, f);
        if ((f + 1 - o->at) % o->interval == 0 || f + 1 == o->frames) {
            uint64_t h;
            n1 = snapshot(&b1, &c1);
            h = fnv1a(FNV_OFFSET, b1, n1);
            if (h != ref[ncp] && mismatches++ == 0)
                first_bad = f + 1;
            ncp++;
        }
    }
    if (mismatches || !double_ser_equal || !roundtrip_equal)
        rc = EXIT_MISMATCH;

    printf("{\"command\":\"replay\",");
    print_common(&s);
    printf(",\"seed\":%u,\"frames\":%u,\"at\":%u,\"interval\":%u,\"compared_checkpoints\":%u,"
           "\"mismatches\":%u,\"first_mismatch_frame\":%u,\"double_serialize_equal\":%s,"
           "\"roundtrip_equal\":%s,\"final_state\":\"%016llx\",\"state_size\":%zu,\"result\":\"%s\"}\n",
           o->seed, o->frames, o->at, o->interval, ncp, mismatches, first_bad,
           double_ser_equal ? "true" : "false", roundtrip_equal ? "true" : "false",
           (unsigned long long)(ncp ? ref[ncp - 1] : 0), snap_n, rc == 0 ? "PASS" : "FAIL");
out:
    free(ref);
    free(snap);
    free(b1);
    free(b2);
    free(inputs);
    session_close(&s);
    return rc;
}

static int cmd_bench(const opts_t *o)
{
    enum { WINDOW = 8 };
    session_t s;
    uint16_t *inputs;
    uint64_t *frame_t, *ser_t, *unser_t, *rb_t, t;
    uint8_t *buf = NULL;
    size_t cap = 0, n = 0;
    unsigned f, i, iters = o->iters ? o->iters : 2000;

    if (!session_open(&s, o->rom))
        return EXIT_LOAD;
    inputs = make_inputs(o->seed, o->frames + WINDOW * 2);
    frame_t = (uint64_t *)xmalloc(o->frames * sizeof(uint64_t));
    ser_t = (uint64_t *)xmalloc(iters * sizeof(uint64_t));
    unser_t = (uint64_t *)xmalloc(iters * sizeof(uint64_t));
    rb_t = (uint64_t *)xmalloc(iters * sizeof(uint64_t));

    for (f = 0; f < o->frames; f++) {
        t = now_ns();
        step(inputs, f);
        frame_t[f] = now_ns() - t;
    }
    for (i = 0; i < iters; i++) {
        t = now_ns();
        n = snapshot(&buf, &cap);
        ser_t[i] = now_ns() - t;
        if (!n) {
            fprintf(stderr, "serialize failed\n");
            return EXIT_SERIALIZE;
        }
        t = now_ns();
        retro_unserialize(buf, n);
        unser_t[i] = now_ns() - t;
    }
    /* Rollback cost: restore a checkpoint and re-simulate WINDOW frames. */
    n = snapshot(&buf, &cap);
    for (i = 0; i < iters; i++) {
        unsigned k;
        t = now_ns();
        retro_unserialize(buf, n);
        for (k = 0; k < WINDOW; k++)
            step(inputs, o->frames + k);
        rb_t[i] = now_ns() - t;
    }

    printf("{\"command\":\"bench\",");
    print_common(&s);
    printf(",\"frames\":%u,\"iters\":%u,\"state_size\":%zu,"
           "\"frame_us_p50\":%.2f,\"frame_us_p95\":%.2f,\"frame_us_p99\":%.2f,\"frame_us_max\":%.2f,"
           "\"serialize_us_p50\":%.2f,\"serialize_us_p95\":%.2f,"
           "\"unserialize_us_p50\":%.2f,\"unserialize_us_p95\":%.2f,"
           "\"rollback_window\":%d,\"rollback_us_p50\":%.2f,\"rollback_us_p95\":%.2f}\n",
           o->frames, iters, n, percentile_us(frame_t, o->frames, 0.50),
           percentile_us(frame_t, o->frames, 0.95), percentile_us(frame_t, o->frames, 0.99),
           percentile_us(frame_t, o->frames, 1.0), percentile_us(ser_t, iters, 0.50),
           percentile_us(ser_t, iters, 0.95), percentile_us(unser_t, iters, 0.50),
           percentile_us(unser_t, iters, 0.95), WINDOW, percentile_us(rb_t, iters, 0.50),
           percentile_us(rb_t, iters, 0.95));
    free(frame_t);
    free(ser_t);
    free(unser_t);
    free(rb_t);
    free(buf);
    free(inputs);
    session_close(&s);
    return 0;
}

static int cmd_fuzzstate(const opts_t *o)
{
    enum { WARMUP = 600, AFTER = 5 };
    session_t s;
    uint16_t *inputs;
    uint8_t *valid = NULL, *mut;
    size_t cap = 0, n, mut_cap;
    unsigned f, i, accepted = 0, rejected = 0, kind_acc[5] = {0}, kind_n[5] = {0};
    uint32_t rng = o->seed ? o->seed : 1;

    if (!session_open(&s, o->rom))
        return EXIT_LOAD;
    inputs = make_inputs(o->seed, WARMUP + AFTER);
    for (f = 0; f < WARMUP; f++)
        step(inputs, f);
    n = snapshot(&valid, &cap);
    if (!n) {
        session_close(&s);
        return EXIT_SERIALIZE;
    }
    mut_cap = n * 2;
    mut = (uint8_t *)xmalloc(mut_cap);

    for (i = 0; i < o->iters; i++) {
        unsigned kind = xorshift32(&rng) % 5, k;
        size_t len = n;
        bool ok;
        memcpy(mut, valid, n);
        switch (kind) {
        case 0: /* truncation */
            len = xorshift32(&rng) % n;
            break;
        case 1: /* sparse bit flips */
            for (k = 0; k < 1 + xorshift32(&rng) % 16; k++)
                mut[xorshift32(&rng) % n] ^= (uint8_t)(1u << (xorshift32(&rng) % 8));
            break;
        case 2: /* random garbage */
            for (k = 0; k < n; k++)
                mut[k] = (uint8_t)xorshift32(&rng);
            break;
        case 3: /* header/prefix corruption */
            for (k = 0; k < 64 && k < n; k++)
                mut[k] = (uint8_t)xorshift32(&rng);
            break;
        default: /* oversized input with valid prefix */
            for (k = (unsigned)n; k < mut_cap; k++)
                mut[k] = (uint8_t)xorshift32(&rng);
            len = mut_cap;
            break;
        }
        if (o->verbose)
            fprintf(stderr, "iter %u kind %u len %zu\n", i, kind, len);
        fflush(stderr);
        ok = retro_unserialize(mut, len);
        kind_n[kind]++;
        if (ok) {
            accepted++;
            kind_acc[kind]++;
            for (k = 0; k < AFTER; k++)
                step(inputs, WARMUP + k);
        } else {
            rejected++;
        }
        if (!retro_unserialize(valid, n)) {
            fprintf(stderr, "core cannot restore a valid state after mutation %u\n", i);
            break;
        }
    }
    printf("{\"command\":\"fuzzstate\",");
    print_common(&s);
    printf(",\"iters\":%u,\"state_size\":%zu,\"accepted\":%u,\"rejected\":%u,"
           "\"accepted_by_kind\":{\"truncate\":\"%u/%u\",\"bitflip\":\"%u/%u\",\"garbage\":\"%u/%u\","
           "\"prefix\":\"%u/%u\",\"oversize\":\"%u/%u\"},\"completed\":true}\n",
           i, n, accepted, rejected, kind_acc[0], kind_n[0], kind_acc[1], kind_n[1], kind_acc[2],
           kind_n[2], kind_acc[3], kind_n[3], kind_acc[4], kind_n[4]);
    free(valid);
    free(mut);
    free(inputs);
    session_close(&s);
    return 0;
}

/* ----------------------------------------------------------------- main */

static void usage(void)
{
    fprintf(stderr,
            "usage: retroduo_headless <run|replay|bench|fuzzstate> --rom FILE [options]\n"
            "  --frames N      frames to emulate (default 100000)\n"
            "  --seed S        input script seed (default 1)\n"
            "  --interval C    checkpoint interval in frames (default 120)\n"
            "  --at K          snapshot frame (replay, state export/import)\n"
            "  --iters I       iterations (bench, fuzzstate)\n"
            "  --state-out F   run: write serialized state at frame --at\n"
            "  --state-in F    run: start from state F taken at frame --at\n"
            "  --perturb F     negative control: flip port-2 RIGHT at frame F\n"
            "                  (run: whole run; replay: replay pass only)\n"
            "  --verbose       per-checkpoint traces on stderr\n");
}

static bool parse_uint(const char *s, unsigned *out)
{
    char *end;
    unsigned long v = strtoul(s, &end, 10);
    if (*s == 0 || *end != 0 || v > MAX_FRAMES)
        return false;
    *out = (unsigned)v;
    return true;
}

int main(int argc, char **argv)
{
    opts_t o;
    const char *cmd;
    int i;
    unsigned seed = 1;

    memset(&o, 0, sizeof(o));
    o.frames = 100000;
    o.interval = 120;
    if (argc < 2) {
        usage();
        return EXIT_USAGE;
    }
    cmd = argv[1];
    for (i = 2; i < argc; i++) {
        const char *a = argv[i];
        const char *v = (i + 1 < argc) ? argv[i + 1] : NULL;
        bool ok = true;
        if (!strcmp(a, "--verbose")) {
            o.verbose = true;
            g_log_quiet = false;
            continue;
        }
        if (!v) {
            usage();
            return EXIT_USAGE;
        }
        if (!strcmp(a, "--rom"))
            o.rom = v;
        else if (!strcmp(a, "--frames"))
            ok = parse_uint(v, &o.frames);
        else if (!strcmp(a, "--seed"))
            ok = parse_uint(v, &seed);
        else if (!strcmp(a, "--interval"))
            ok = parse_uint(v, &o.interval) && o.interval > 0;
        else if (!strcmp(a, "--at"))
            ok = parse_uint(v, &o.at);
        else if (!strcmp(a, "--iters"))
            ok = parse_uint(v, &o.iters);
        else if (!strcmp(a, "--state-out"))
            o.state_out = v;
        else if (!strcmp(a, "--state-in"))
            o.state_in = v;
        else if (!strcmp(a, "--perturb"))
            ok = parse_uint(v, &g_perturb_frame);
        else
            ok = false;
        if (!ok) {
            fprintf(stderr, "bad option %s %s\n", a, v);
            return EXIT_USAGE;
        }
        i++;
    }
    o.seed = seed;
    if (!o.rom || o.frames == 0) {
        usage();
        return EXIT_USAGE;
    }
    if ((o.state_out || o.state_in) && (o.at == 0 || o.at >= o.frames)) {
        fprintf(stderr, "--state-out/--state-in need 0 < --at < --frames\n");
        return EXIT_USAGE;
    }
    if (!strcmp(cmd, "run"))
        return cmd_run(&o);
    if (!strcmp(cmd, "replay"))
        return cmd_replay(&o);
    if (!strcmp(cmd, "bench"))
        return cmd_bench(&o);
    if (!strcmp(cmd, "fuzzstate"))
        return cmd_fuzzstate(&o);
    usage();
    return EXIT_USAGE;
}
