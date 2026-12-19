#include "game.h"
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "qrcodegen.h"
#define STBI_NO_STDIO
#define STBI_ONLY_PNG
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"
typedef unsigned char u8;
typedef uint32_t Col;
Scene g;
static float clamp(float v, float a, float b) {
    return v < a ? a : v > b ? b : v;
}
static float dist(float a, float b) {
    return sqrtf(a * a + b * b);
}
static unsigned randx(unsigned *x) {
    *x ^= *x << 13;
    *x ^= *x >> 17;
    *x ^= *x << 5;
    return *x;
}
static int choice(int max) {
    return randx(&g.seed) % (unsigned)max;
}

// Locally synthesized rain, glass harmonics, footsteps and paired tones.
typedef struct {
    float f, vol, phase, dc, slide;
} Voice;
static Voice voices[20];
static int slot;
static void tone(float f, float gain, float duration, float sweep) {
    voices[slot++ % 20] = (Voice){f, gain, 0, expf(-5.f / (duration * 22050)), sweep / 22050};
}
static void note(int i) {
    tone(i ? 660 : 440, .10, .42, -30);
    tone(i ? 990 : 880, .035, .6, 0);
}
static int scoreMode;
void mix_audio(int16_t *out, int n) {
    static unsigned noise = 987123;
    static float lp, hip, osc1, osc2, osc3;
    static int beat;
    static const int keys[] = {220, 330, 440, 494, 330, 294, 247, 165,
                               220, 330, 392, 440, 294, 247, 196, 165};
    static int idx;
    for (int i = 0; i < n; i++) {
        if (!(beat--)) {
            beat = scoreMode==1 ? 4790 : scoreMode==2 ? 13930 : 16700;
            int j = idx++ & 15;
            int freq = keys[j] + (scoreMode==2 && keys[j]==392 ? 23 : 0);
            tone(freq, .024, scoreMode==1?.55:2.7, -0.7);
            if(scoreMode==1) {tone(j%2?165:92, .052,.23,-60); if(j%4==0) tone(97,.075,.27,-208);}
            if(scoreMode==2 && j%2==0) tone(freq*1.5,.015,2.7,-.8);
            if (j % 4 == 0)
                tone(keys[j] / 2, .037, 4.2, 0);
        }
        float white = ((randx(&noise) & 65535) / 32768.f - 1);
        lp += .046f * (white - lp);
        hip += .36f * (white - hip);
        osc1 += 55.f / 22050;
        osc2 += 82.41f / 22050;
        osc3 += .15f / 22050;
        if (osc1 >= 1)
            osc1 -= 1;
        if (osc2 >= 1)
            osc2 -= 1;
        if (osc3 >= 1)
            osc3 -= 1;
        float v = .060f * lp + .021f * hip + .018f * sinf(osc1 * 6.2831853f) +
                  (.017f + .004f * sinf(osc3 * 6.28f)) * sinf(osc2 * 6.2831853f);
        for (int j = 0; j < 20; j++) {
            Voice *a = voices + j;
            if (a->vol < .00006f)
                continue;
            v += sinf(a->phase) * a->vol;
            a->vol *= a->dc;
            a->phase += a->f * (6.2831853f / 22050.f);
            if (a->phase > 6.284f)
                a->phase -= 6.2831853f;
            a->f += a->slide;
        }
        out[i] = g.muted ? 0 : (int16_t)clamp(v * (g.paused ? 8200 : 27500), -31500, 31500);
    }
}

// Small closed set of actual testnet ZIP-321 requests. No wallet, keys or transfers.
static const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
static const char *dest =
    "ztestsapling10yy2ex5dcqkclhc7z7yrnjq2z6feyjad56ptwlfgmy77dmaqqrl9gyhprdx59qgmsnyfska2kez";
typedef struct {
    int ratio, code, id;
    char uri[368];
    u8 qr[qrcodegen_BUFFER_LEN_FOR_VERSION(16)];
} Ticket;
static Ticket frames[3], receipts[3], revised;
static void encode64(const char *t, char *s) {
    unsigned val = 0;
    int bits = 0;
    while (*t) {
        val = val * 256 + (u8)*t++;
        bits += 8;
        while (bits >= 6) {
            bits -= 6;
            *s++ = alphabet[(val >> bits) & 63];
        }
    }
    if (bits)
        *s++ = alphabet[(val << (6 - bits)) & 63];
    *s = 0;
}
static int decodeNote(const char *uri, char *b) {
    *b=0;
    const char *s = strstr(uri, "&memo.1=");
    if (!s)
        return -1;
    s += 8;

    int n = 0, bits = 0;
    unsigned v = 0;
    while (*s && *s != '&' && n < 62) {
        const char *q = strchr(alphabet, *s++);
        if (!q)
            return -1;
        v = (v << 6) | (unsigned)(q - alphabet);
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            b[n++] = (v >> bits) & 255;
        }
    }
    b[n] = 0;
    return n;
}
static int readMemo(const char *uri){
    char b[64];
    return decodeNote(uri,b)>5 && !strncmp(b, "CODE ", 5) ? atoi(b + 5) : -1;
}
static void buildQR(Ticket *t) {
    u8 scratch[qrcodegen_BUFFER_LEN_FOR_VERSION(16)];
    if (!qrcodegen_encodeText(t->uri, scratch, t->qr, qrcodegen_Ecc_LOW, 1, 16, qrcodegen_Mask_AUTO,
                              false))
        abort();
}
static void make_request(Ticket *t, int amount, int code, int num) {
    char raw[32], b64[64];
    snprintf(raw, sizeof raw, "CODE %04d", code);
    encode64(raw, b64);
    snprintf(t->uri, sizeof t->uri,
             "zcash:?address=tmEZhbWHTpdKMw5it8YDspUXSMGQyFwovpU&amount=0.%02d&address.1=%s&amount.1=0.%"
             "02d&memo.1=%s",
             amount / 10, dest, 10 - amount / 10, b64);
    t->id = num;
    t->code = readMemo(t->uri);
    t->ratio = 10 * atoi(strstr(t->uri, "&amount=0.") + 10);
    buildQR(t);
}
// Only the game's own fixed template is supported. memo.1 is always its last field.
// Keep the selected frame intact so either player can compare the two QRs.
static void redactRequest(const Ticket *src, Ticket *dst) {
    const char *tail = strstr(src->uri, "&memo.1=");
    if (!tail || strchr(tail + 1, '&') || readMemo(src->uri) < 0)
        abort();
    *dst = *src;
    memset(dst->uri + (tail - src->uri), 0, sizeof(dst->uri) - (size_t)(tail - src->uri));
    dst->code = readMemo(dst->uri);
    buildQR(dst);
}
static bool revisedOK(const Ticket *src, const Ticket *candidate) {
    const char *tail = strstr(src->uri, "&memo.1=");
    if (!tail || strchr(tail + 1, '&') || readMemo(src->uri) < 0)
        return false;
    size_t n = (size_t)(tail - src->uri);
    return strlen(candidate->uri) == n && !memcmp(src->uri, candidate->uri, n) &&
           readMemo(candidate->uri) == -1;
}
static bool match(const Ticket *a, const Ticket *b) {
    return a->ratio == b->ratio && a->code % 100 == b->code;
}
static void prepare(unsigned seed) {
    bool mute = g.muted;
    g = (Scene){.seed = seed ? seed : 941, .muted = mute};
    int c = 10 + choice(90), v = 60 + choice(3) * 10, other = v == 80 ? 60 : v + 10;
    int i = choice(3), j = choice(3);
    if (i == 0 && j == 0)
        j = 1 + choice(2);
    make_request(&frames[i], v, 1000 + choice(90) * 100 + c, 116 + i);
    make_request(&frames[(i + 1) % 3], other, 1000 + choice(90) * 100 + c, 116 + (i + 1) % 3);
    make_request(&frames[(i + 2) % 3], v, 1000 + choice(90) * 100 + (c + 27) % 100, 116 + (i + 2) % 3);
    receipts[j] = (Ticket){.ratio = v, .code = c, .id = 801 + j};
    receipts[(j + 1) % 3] = (Ticket){.ratio = v, .code = (c + 49) % 100, .id = 801 + (j + 1) % 3};
    receipts[(j + 2) % 3] = (Ticket){.ratio = other, .code = (c + 27) % 100, .id = 801 + (j + 2) % 3};
}
Col pixels[W*H];
#define INK 0x091418
#define DARK 0x101c20
#define WHITE 0xfff3d8
#define DIM 0xabc1bf
#define SUN 0xffba51
#define CYAN 0x61eadb
#define RED 0xff785c
static const Col pen[2] = {SUN, CYAN};
typedef struct {
    int w, h;
    u8 *data;
} Image;
static stbtt_fontinfo type[2];
static inline Col blend(Col a, Col b, int amount) {
    unsigned f = amount + (amount >> 7), m = 256 - f;
    return (((a & 0xff00ff) * m + (b & 0xff00ff) * f) >> 8 & 0xff00ff) |
           (((a & 0xff00) * m + (b & 0xff00) * f) >> 8 & 0xff00);
}
static inline void dot(int x, int y, Col c, int a) {
    if ((unsigned)x < W && (unsigned)y < H) {
        Col *z = &pixels[y * W + x];
        *z = a >= 255 ? c : blend(*z, c, a);
    }
}
static void box(int x, int y, int w, int h, Col c, int a) {
    int x1 = x + w, y1 = y + h;
    if (x1 > W)
        x1 = W;
    if (y1 > H)
        y1 = H;
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    if (x >= x1 || y >= y1)
        return;
    for (; y < y1; y++) {
        Col *d = &pixels[y * W];
        if (a >= 255) {
            for (int i = x; i < x1; i++)
                d[i] = c;
        } else
            for (int i = x; i < x1; i++)
                d[i] = blend(d[i], c, a);
    }
}
static void border(int x, int y, int w, int h, Col c, int a) {
    box(x, y, w, 1, c, a);
    box(x, y + h - 1, w, 1, c, a);
    box(x, y, 1, h, c, a);
    box(x + w - 1, y, 1, h, c, a);
}
static void panel(int x, int y, int w, int h, Col edge) {
    box(x + 3, y + 5, w, h, 0, 90);
    box(x, y, w, h, INK, 243);
    border(x, y, w, h, edge, 150);
    box(x, y, 18, 2, edge, 240);
    box(x + w - 18, y + h - 2, 18, 2, edge, 240);
}
static void ellipse(int x, int y, int rx, int ry, Col c, int a) {
    for (int i = -ry; i <= ry; i++) {
        float r = 1 - (float)i * i / (ry * ry);
        int l = (int)(rx * sqrtf(fmaxf(0, r)));
        box(x - l, y + i, 2 * l + 1, 1, c, a);
    }
}
static void line(int x, int y, int u, int v, Col c, int a) {
    int dx = abs(u - x), sx = x < u ? 1 : -1, dy = -abs(v - y), sy = y < v ? 1 : -1, e = dx + dy;
    for (;;) {
        dot(x, y, c, a);
        if (x == u && y == v)
            break;
        int t = e * 2;
        if (t >= dy) {
            e += dy;
            x += sx;
        }
        if (t <= dx) {
            e += dx;
            y += sy;
        }
    }
}
static void arc(int x, int y, int rx, int ry, float part, Col c, int a, int thick) {
    int n = rx * 5;
    int x0 = x, y0 = y - ry;
    for (int j = 1; j <= n * part; j++) {
        float theta = (6.283185f * j) / n;
        int u = x + roundf(sinf(theta) * rx), v = y - roundf(cosf(theta) * ry);
        if (thick == 1)
            line(x0, y0, u, v, c, a);
        else
            box(u - thick / 2, v - thick / 2, thick, thick, c, a);
        x0 = u;
        y0 = v;
    }
}
static void glow(int x, int y, int r, Col c, int a) {
    for (int i = 10; i > 0; i--)
        ellipse(x, y, (r * i) / 10 + 1, (r * i) / 10 + 1, c, (a * (11 - i)) / 55);
}
static void diamond(int x, int y, int s, Col c, int a) {
    for (int j = -s; j <= s; j++)
        box(x - s + abs(j), y + j, 1 + 2 * (s - abs(j)), 1, c, a);
}
static void tick(int x, int y, Col c) {
    for (int i = 0; i < 3; i++) {
        line(x - 7, y - 1 + i, x - 3, y + 3 + i, c, 255);
        line(x - 3, y + 3 + i, x + 7, y - 7 + i, c, 255);
    }
}
typedef struct {
    int id, offX, offY, w, h, advance;
    u8 *buf;
} Glyph;
static Glyph glyphs[32768];
static Glyph *glyph(int font, int size, int cp) {
    int id = (font * 256 + size) * 65536 + cp;
    unsigned idx = ((unsigned)id * 2654435761u) >> 17;
    while (glyphs[idx].id && glyphs[idx].id != id)
        idx = (idx + 1) & 32767;
    Glyph *v = &glyphs[idx];
    if (!v->id) {
        v->id = id;
        stbtt_fontinfo *f = type + font;
        float scale = stbtt_ScaleForMappingEmToPixels(f, size);
        int adv;
        stbtt_GetCodepointHMetrics(f, cp, &adv, NULL);
        v->advance = roundf(adv * scale);
        v->buf = stbtt_GetCodepointBitmap(f, scale, scale, cp, &v->w, &v->h, &v->offX, &v->offY);
    }
    return v;
}
static int rune(const char **str) {
    const u8 *s = (const u8 *)*str;
    int v = *s++;
    if (v >= 192) {
        int k = v < 224 ? 1 : v < 240 ? 2 : 3;
        v &= (1 << (6 - k)) - 1;
        while (k-- && *s)
            v = v * 64 + (*s++ & 63);
    }
    *str = (const char *)s;
    return v;
}
static int width(int f, int size, const char *s) {
    int w = 0;
    while (*s)
        w += glyph(f, size, rune(&s))->advance;
    return w;
}
// Positive size is IBM Plex, negative is condensed Oswald. y is the baseline.
static int txt(int x, int y, int size, Col c, int align, const char *str, ...) {
    char b[560];
    va_list arg;
    va_start(arg, str);
    vsnprintf(b, sizeof b, str, arg);
    va_end(arg);
    int f = size < 0;
    size = abs(size);
    int w = width(f, size, b);
    if (align == 1)
        x -= w / 2;
    if (align == 2)
        x -= w;
    const char *s = b;
    while (*s) {
        Glyph *v = glyph(f, size, rune(&s));
        int u = x + v->offX, z = y + v->offY;
        for (int j = 0; j < v->h; j++)
            for (int i = 0; i < v->w; i++) {
                int a = v->buf[j * v->w + i];
                if (a)
                    dot(u + i, z + j, c, a);
            }
        x += v->advance;
    }
    return w;
}
static void keycap(int x, int y, int w, const char *s, Col c) {
    box(x, y, w, 26, c, 22);
    border(x, y, w, 26, c, 185);
    txt(x + w / 2, y + 19, 15, c, 1, "%s", s);
}
static Image load(u8 *start, u8 *end) {
    Image b = {0};
    int channels;
    b.data =
        stbi_load_from_memory(start, (int)((uintptr_t)end - (uintptr_t)start), &b.w, &b.h, &channels, 4);
    if (!b.data)
        abort();
    return b;
}
static inline Col rgb(u8 *p) {
    return ((unsigned)p[0] << 16) | ((unsigned)p[1] << 8) | p[2];
}
static inline Col interp(u8 *p, int stride, int fx, int fy) {
    u8 *q = p + stride;
    return blend(blend(rgb(p), rgb(p + 4), fx), blend(rgb(q), rgb(q + 4), fx), fy);
}
static inline int alpha(u8 *p, int st, int fx, int fy) {
    return ((p[3] * (256 - fx) + p[7] * fx) * (256 - fy) +
            (p[st + 3] * (256 - fx) + p[st + 7] * fx) * fy) >>
           16;
}
