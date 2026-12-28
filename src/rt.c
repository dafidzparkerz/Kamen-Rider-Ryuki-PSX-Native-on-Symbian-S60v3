/* The console around the translated program: clock and picture interrupt, disc, pads, sound chip, drawing.  H(name): stands in for the function of that name
   in Sony's library, HA(address): for one without a name (tools/rec.py leaves them out). Arguments as on the console: r4-r7, then the stack; result in r2. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "plat_api.h"
#include "rec.h"
#include "spad.h"
#include "state.h"
typedef unsigned long long u64; typedef long long s64;
void *memcpy(void *, const void *, __SIZE_TYPE__); void *memset(void *, int, __SIZE_TYPE__); int memcmp(const void *, const void *, __SIZE_TYPE__);
#define H(n) void h_##n(C *c)
#define HA(a) void h_##a(C *c)
#define HW(a) void h_##a(C *c)      /* the translated function stays as f_a */
#define A0 c->r[4]
#define A1 c->r[5]
#define A2 c->r[6]
#define A3 c->r[7]
#define ST(n) L32(c->r[29] + 4 * (n))
#define V0 c->r[2]
#define HP(a) ((a) ? (void *)P(a) : 0)
NOSAVE u8 g_ram[0x200000 + 4096] __attribute__((aligned(4096)));
#ifndef PHONE
u8 *memBad(u32 a, const char *f) { static int n; if (n++ < 60) hle_log("bad address %x in %s\n", a, (u32)f); return g_ram + (a & 0x1fffff); }
#endif
short GEnv[8]; NOSAVE char g_dir[256]; static C s_c;
#include <stdarg.h>
static int fmt(char *o, int cap, const char *f, const u32 *a) { int n = 0;
#define PUT(c) { if (n < cap - 1) o[n] = c; n++; }
	for (; *f; f++) { int w = 0, z = 0, i = 0, neg = 0; char t[16]; u32 v; if (*f != '%') { PUT(*f); continue; } f++; if (*f == '0') z = 1; while (*f >= '0' && *f <= '9') w = w * 10 + *f++ - '0'; while (*f == 'l') f++;
		if (!*f) break; if (*f == '%') { PUT('%'); continue; } if (*f == 'c') { PUT((char)*a++); continue; }
		if (*f == 's') { const char *s = (const char *)*a++; if (!s) s = "(null)"; while (*s) { PUT(*s); s++; } continue; }
		v = *a++; if (*f == 'd' && (int)v < 0) { neg = 1; v = -v; }
		if (*f == 'x' || *f == 'X') do t[i++] = "0123456789abcdef"[v & 15]; while (v >>= 4); else do t[i++] = '0' + v % 10; while (v /= 10);
		if (neg) t[i++] = '-'; for (; w > i; w--) PUT(z ? '0' : ' '); while (i) PUT(t[--i]); }
	o[n < cap ? n : cap - 1] = 0; return n; }
void hle_log(const char *f, ...) { char b[300]; va_list a; va_start(a, f); fmt(b, sizeof b, f, (const u32 *)a); plat_log(b); }
int hle_sprintf(char *o, const char *f, ...) { va_list a; int n; va_start(a, f); n = fmt(o, 1000, f, (const u32 *)a); return n; }
void BRK(u32 a) { static int n; if (n++ < 40) hle_log("stop instruction at %x (ra %x)\n", a, s_c.r[31]); }

/* ---- calls by address ---- */
extern const OvlEnt g_ovl[]; extern const int g_novl; 
enum { OVL_BASE = 0x80088000, FILES = 227 };                            /* RUDATA.BIN lies from sector 227 on */
static int s_ov = -1;                                                   /* the task's program at OVL_BASE: number in g_ovl */
static struct { u32 a; Fn f; } s_dc[256];
static Fn find(const OvlEnt *o, u32 a) { int l = 0, h = *o->cnt - 1; while (l <= h) { int m = (l + h) >> 1; u32 x = o->t[m].a; if (x == a) return o->t[m].f; if (x < a) l = m + 1; else h = m - 1; } return 0; }
void DYN(C *c, u32 a) { u32 k = a >> 2 & 255; Fn f; if (s_dc[k].a == a) { s_dc[k].f(c); return; }
	f = a < OVL_BASE ? find(&g_ovl[0], a) : s_ov >= 0 ? find(&g_ovl[s_ov], a) : 0;
	if (!f) { static int n; if (n++ < 60) hle_log("no function at %x (called near %x, overlay %s, task %d)\n", a, c->r[31], (u32)(s_ov < 0 ? "none" : g_ovl[s_ov].n), L32(0x80074a2cu)); V0 = 0; return; }
	s_dc[k].a = a; s_dc[k].f = f; f(c); }
/* sector sec of RUDATA.BIN was read to the overlays' place */
static void ovl_loaded(int sec) { static const struct { short sec; char n; } t[6] = { { 1517, '0' }, { 1523, '3' }, { 1528, '4' }, { 1539, '5' }, { 1552, '7' }, { 1560, '9' } }; int i, j; s_ov = -1; for (i = 0; i < 6; i++) if (t[i].sec == sec) for (j = 1; j < g_novl; j++) if (g_ovl[j].n[0] == t[i].n) s_ov = j;
	memset(s_dc, 0, sizeof s_dc); hle_log("overlay %s, sector %d\n", (u32)(s_ov < 0 ? "none" : g_ovl[s_ov].n), sec); }
/* the program's own functions called from here, e.g. as an interrupt: with registers of their own and, as on the console, a stack of their own: the game puts its own into the 1 KB scratchpad while it draws */
static u32 guest(u32 f, u32 a, u32 b) { static u32 sp; C x = s_c; u32 was = sp; x.r[29] = sp ? sp - 512 : 0x8000d000u; sp = x.r[29]; x.r[4] = a; x.r[5] = b; x.r[31] = 0; DYN(&x, f); sp = was; return x.r[2]; }

#ifndef PHONE
void hle_stacks(void);
u32 hle_guest(u32 f, u32 a, u32 b) { return guest(f, a, b); }
#endif

/* ---- clock and picture interrupt ---- */
#define VB_US 16718
static u64 s_next; static int s_vb, s_seen, in_irq, s_ssOn; static u32 s_vbCb; static void pad_put(void); static void pad_step(void); static NOSAVE int s_vbReal; static void drive(void), card_done(void); static int s_padOn;
static NOSAVE int s_stop; static NOSAVE u64 s_held; static NOSAVE s64 s_off;      /* the clock stands still while a state is saved or loaded, and goes on from the state's time */
static u64 now(void) { return s_stop ? s_held : plat_us() + s_off; }
u64 hle_now(void) { return now(); } void hle_setNow(u64 t) { s_held = t; } void hle_away(int begin) { if (begin) { s_held = now(); s_stop = 1; } else if (s_stop) { s_off = s_held - plat_us(); s_stop = 0; } }
static void wantState(void);
#define SEQ_FN 0x80053898u                                              /* libsnd: SsSeqCalledTbyT */
static void rumble(void);
static void vblank(void) { s_vb++; s_vbReal++; pad_put(); if (s_vbCb) guest(s_vbCb, 0, 0); rumble(); if (s_ssOn) guest(SEQ_FN, 0, 0); card_done(); spu_sync(); }
void hle_poll(void) { u64 n; if (in_irq) return; if (plat_quit()) p_exit(0); in_irq = 1; n = now(); if (!s_next) s_next = n + VB_US; if (n > s_next + 30 * VB_US) s_next = n; while (n >= s_next) { vblank(); s_next += VB_US; } drive(); gpu_vblank(); in_irq = 0; }
static int loading(void);
void hle_wait(void) { u64 n; hle_poll(); if (in_irq) return; n = now(); if (n < s_next) { unsigned t = (unsigned)(s_next - n); if (loading() && t > 2000) t = 2000; plat_sleep_us(t); } hle_poll(); }
int VSync(int mode) { int t; if (mode < 0) { hle_poll(); return s_vb; } if (mode == 1) return (int)((now() / 64) & 0xffff); hle_poll(); if (in_irq) return 0;
	if (mode == 0) t = s_vb + 1; else { t = s_seen + mode; if (t < s_vb - 3) t = s_vb; } while (s_vb < t) hle_wait(); s_seen = mode ? t : s_vb; return 0; }
/* The game makes 60 steps a second, one for each blank, and draws a picture after each. A step that comes too late is not drawn, so the game keeps its speed: at most SKIPS in a row.
   With Frame Skip off every picture is drawn and the game gets slower instead, as on the console */
NOSAVED int g_optSkip = 1; int g_steps, g_skipped; static int s_skNow, s_skRow; extern int s_skipDraw, s_noShow; enum { SKIPS = 3 };
#ifndef THOLLOW
#define THOLLOW 0
#endif
int g_tHollow = THOLLOW; void gpu_showDrawn(void); NOSAVED int g_tOld;
static int pace(int k) { int t = s_seen + k; if (in_irq) return 0; hle_poll(); if (s_vb > t + 8) { VSync(0); return 0; } if (s_vb > t) { s_seen = t; return 1; } while (s_vb < t) hle_wait(); s_seen = t; return 0; }
static void step(void) { int late = pace(1); s_skNow = g_tHollow ? !s_skNow : late && g_optSkip && s_skRow < SKIPS; s_skRow = s_skNow ? s_skRow + 1 : 0; g_steps++; g_skipped += s_skNow; if (!late || !g_optSkip) s_skRow = s_skNow ? s_skRow : 0; wantState(); if (!in_irq) pad_step(); }
/* 800176b0, the end of a step: a0 nothing. The console waited here, showed the picture drawn during the step before and began to draw this one. Here this one is drawn and shown at once, and then comes the wait.
   80074d20 picture mode, 80074d24 which of the two pictures; 80074e18 DRAWENV[2], 80074ed0 DISPENV[2] (the other half of what is drawn); mode 1 is one picture of 480 lines */
void h_rand(C *); static void drawList(u32 a); extern int g_noDraw;
HA(800176b0) { u32 k = L32(0x80074d24u), lace = L8(0x800749dbu + L32(0x80074d20u) * 4) & 1; int hide = s_skNow || g_noDraw;
	if (!hide) { if (lace) ClearImage((RECT *)P(0x80074e18u + k * 0x5c), L8(0x800749ccu), L8(0x800749cdu), L8(0x800749ceu)); else PutDrawEnv((DRAWENV *)P(0x80074e18u + k * 0x5c)); }
	drawList(0x80074dd4u + k * 0x40); if (!hide) PutDispEnv((DISPENV *)P(0x80074ed0u + (lace ? k : k ^ 1) * 0x14));
	S32(0x800749d0u, L32(0x800749d4u)); S32(0x800749d4u, ~0u); V0 = k ^ 1; S32(0x80074d24u, V0); step(); }
/* The main loop. A task is a class: its table holds the step at +10/+14 and the drawing at +18/+1c.
   The drawing also moves the figures on, so it always runs; but the polygons of a figure's part (80019af4) are not put together for a picture nobody sees */
NOSAVED int g_tFull; void f_80019af4(C *); HW(80019af4) { if (!s_skNow || g_tFull) f_80019af4(c); }
static u32 method(C *c, u32 o, int k) { u32 t = L32(o + 4); A0 = o + (u32)L16S(t + k); DYN(c, L32(t + k + 4)); return V0; }
void f_80044e84(C *), f_8002d088(C *), f_80017970(C *), f_80017810(C *), f_80035e8c(C *), f_8001ef94(C *);
HA(8002cfd4) { u32 o; int r; c->r[29] -= 32; f_80044e84(c); f_8002d088(c); o = V0; SetDispMask(1);
	for (;;) { h_rand(c); f_80017970(c); f_80017810(c); r = method(c, o, 0x10); f_80035e8c(c); method(c, o, 0x18); if (r < 0) { A0 = o; f_8001ef94(c); o = V0; f_80017810(c); } h_800176b0(c); } }
H(VSync) { V0 = VSync(A0); }
H(VSyncCallback) { V0 = s_vbCb; s_vbCb = A0; }
H(InterruptCallback) { hle_log("InterruptCallback %x %x\n", A0, A1); V0 = 0; }
H(ResetCallback) { V0 = 0; } H(StopCallback) { V0 = 0; } H(DMACallback) { V0 = 0; } H(SetIntrMask) { V0 = 0; }
H(SpuInitHot) { s_ssOn = 1; V0 = 0; } H(SsStart2) { s_ssOn = 1; V0 = 0; } H(SsEnd) { s_ssOn = 0; V0 = 0; }      /* SpuInitHot is really SsStart: the music's step, once for each picture tick. SpuInit is the true one here and has to run: it switches the chip on */
H(GetODE) { V0 = s_vb & 1; } H(GetRCnt) { V0 = 0; }    /* GetVideoMode: NTSC */
HA(80046020) { hle_log("puts\n"); } HA(80046730) { V0 = 0; }
HA(80046778) { V0 = 1; } HA(80046788) { hle_poll(); }                   /* EnterCriticalSection, ExitCriticalSection */
H(FlushCache) { } H(ChangeClearPAD) { } H(ChangeClearRCnt) { V0 = 0; } H(ResetRCnt) { V0 = 1; } H(SetRCnt) { V0 = 1; } H(InitHeap) { V0 = 0; } H(_patch_gte) { } 
/* ---- small functions of the system ---- */
H(bzero) { if (A0 && (int)A1 > 0) { if (A0 - 0x80000000u + A1 > 0x200000u) hle_log("bzero %x %x\n", A0, A1); else memset(P(A0), 0, A1); } V0 = A0; }
H(memcpy) { if (A0) memcpy(P(A0), P(A1), A2); V0 = A0; }
static u32 s_seed = 1; H(rand) { s_seed = s_seed * 0x41C64E6Du + 0x3039; V0 = s_seed >> 16 & 0x7fff; }
H(srand) { s_seed = A0; } H(strcmp) { const u8 *a = P(A0), *b = P(A1); while (*a && *a == *b) a++, b++; V0 = *a - *b; }
H(strncmp) { const u8 *a = P(A0), *b = P(A1); int n = A2; V0 = 0; for (; n > 0; n--, a++, b++) { if (*a != *b) { V0 = *a - *b; return; } if (!*a) return; } }
H(memset) { if (A0) memset(P(A0), A1, A2); V0 = A0; } H(strlen) { const u8 *a = P(A0); int n = 0; if (A0) while (a[n]) n++; V0 = n; } H(strcat) { u8 *d = P(A0); const u8 *s = P(A1); while (*d) d++; while ((*d++ = *s++)) ; V0 = A0; }
H(memmove) { u8 *d = P(A0); const u8 *s = P(A1); int n = A2; if (d < s) while (n-- > 0) *d++ = *s++; else while (n-- > 0) d[n] = s[n]; V0 = A0; } H(memchr) { const u8 *s = P(A0); int i; V0 = 0; for (i = 0; i < (int)A2; i++) if (s[i] == (u8)A1) { V0 = A0 + i; return; } }
H(strncpy) { u8 *d = P(A0); const u8 *s = P(A1); int n = A2; while (n > 0) { n--; if (!(*d++ = *s++)) break; } while (n-- > 0) *d++ = 0; V0 = A0; }
H(strcpy) { u8 *d = P(A0); const u8 *s = P(A1); while ((*d++ = *s++)) ; V0 = A0; }
H(printf) { char b[300]; u32 a[8]; int i, k = 0; const char *f = (const char *)P(A0); a[0] = A1; a[1] = A2; a[2] = A3; for (i = 3; i < 8; i++) a[i] = ST(i + 1); for (i = 0; f[i] && k < 8; i++) if (f[i] == '%') { i++; while ((f[i] >= '0' && f[i] <= '9') || f[i] == 'l') i++; if (!f[i]) break; if (f[i] == 's') a[k] = a[k] ? (u32)P(a[k]) : 0; if (f[i] != '%') k++; } fmt(b, sizeof b, f, a); plat_log("game: "); plat_log(b); V0 = 0; }
/* ---- events, memory card ---- */
H(OpenEvent) { static int n; V0 = 0xf1000000u + n++; } H(CloseEvent) { V0 = 1; } H(EnableEvent) { V0 = 1; } H(DisableEvent) { V0 = 1; } H(TestEvent) { hle_poll(); V0 = 1; } H(WaitEvent) { V0 = 1; } H(DeliverEvent) { }
H(_bu_init) { } H(_card_info) { V0 = 1; } H(_card_load) { V0 = 1; } H(_card_clear) { V0 = 1; } H(_card_write) { V0 = 1; } H(_card_read) { V0 = 1; } H(_new_card) { }
H(MemCardStop) { } H(InitCARD) { } H(StartCARD) { } H(StopCARD) { }                     /* MemCardInit, MemCardEnd */
/* the card is a folder with a file for each saved game. Results: 0 good, 5 no such file, 6 it is there already, 1 no card (the phone's card cannot be written) */
static int s_mc, s_mcr, s_mcTold; static u32 s_mcCb; H(MemCardCallback) { V0 = s_mcCb; s_mcCb = A0; } static void card_done(void) { if (!s_mc) s_mcTold = 0; else if (s_mcCb && !s_mcTold) { s_mcTold = 1; guest(s_mcCb, s_mc, s_mcr); } }
 static void cardName(char *o, u32 n) { int k = 0; const char *p = (const char *)P(n); hle_sprintf(o, "%s/card", g_dir); p_mkdir(o); while (o[k]) k++; o[k++] = '/'; { int e = k + 20; for (; *p && *p > 32 && k < e; p++) o[k++] = (*p >= '0' && *p <= '9') || (*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') || *p == '-' ? *p : '_'; } o[k] = 0; }        /* a name of 20 letters ends without a zero */
H(MemCardStart) { } H(MemCardExist) { s_mc = 1; s_mcTold = 0; s_mcr = 0; V0 = 1; } H(MemCardAccept) { s_mc = 2; s_mcTold = 0; s_mcr = 0; V0 = 1; } H(MemCardFormat) { V0 = 0; }
H(MemCardReadFile) { char n[300]; int f, z = ST(4); cardName(n, A1); f = p_open(n, 0); s_mc = 3; s_mcTold = 0; s_mcr = 5; if (f >= 0) { s_mcr = p_read(f, A3, P(A2), z) == z ? 0 : 2; p_close(f); } hle_log("card: read %s, %d bytes: %d\n", (u32)n, z, s_mcr); V0 = 1; }
H(MemCardWriteFile) { static NOSAVE u8 b[8192]; char n[300], t[310]; int f, i, k, z = ST(4), at = A3, have = 0, bad = 0; cardName(n, A1); hle_sprintf(t, "%s.tmp", n); s_mc = 4; s_mcTold = 0; s_mcr = 5;
	if (p_stat(n, &have) == 1) { f = p_open(t, 1); if (f < 0) bad = 1; else { int o = p_open(n, 0); for (i = 0; !bad && i < have; i += k) { k = have - i < 8192 ? have - i : 8192; bad = o < 0 || p_read(o, i, b, k) != k || p_write(f, i, b, k) != k; } if (o >= 0) p_close(o); if (!bad) bad = p_write(f, at, P(A2), z) != z; p_close(f); if (!bad) { p_remove(n); bad = p_rename(t, n) != 0; } else p_remove(t); } s_mcr = bad ? 2 : 0; }
	hle_log("card: write %s, %d bytes at %d: %d\n", (u32)n, z, at, s_mcr); V0 = 1; }
static void cardAdd(u32 name);
H(MemCardCreateFile) { static NOSAVE u8 b[8192]; char n[300]; int f, i, z; cardName(n, A1); if (p_stat(n, &z) == 1) V0 = 6; else { f = p_open(n, 1); V0 = f < 0 ? 1 : 0; for (i = 0; f >= 0 && i < (int)A2; i++) if (p_write(f, i * 8192, b, 8192) != 8192) V0 = 1; if (f >= 0) p_close(f); if (V0) p_remove(n); else cardAdd(A1); } hle_log("card: new %s, %d blocks: %d\n", (u32)n, A2, V0); }
/* the names lie in card/LIST, 32 bytes each, written when a file is made; the game always asks for all (*) */
static void listName(char *o) { hle_sprintf(o, "%s/card", g_dir); p_mkdir(o); hle_sprintf(o, "%s/card/LIST", g_dir); }
static void cardAdd(u32 name) { char l[300], r[32], m[32]; const char *p = (const char *)P(name); int f, z = 0, i, k; listName(l); memset(r, 0, 32); for (k = 0; k < 20 && *p > 32; k++) r[k] = *p++; if (p_stat(l, &z) != 1) z = 0; z &= ~31; f = p_open(l, z ? 2 : 1); if (f < 0) return; for (i = 0; i < z; i += 32) if (p_read(f, i, m, 32) == 32 && !memcmp(m, r, 32)) break; if (i >= z) p_write(f, z, r, 32); p_close(f); }
H(MemCardGetDirentry) { char l[300], r[32]; int f, i, k, z = 0, n = 0, at = 0, ofs = ST(4), max = ST(5), y; u32 d; listName(l); f = p_stat(l, &z) == 1 ? p_open(l, 0) : -1;
	for (i = 0; f >= 0 && i + 32 <= z; i += 32) { if (p_read(f, i, r, 32) != 32) break; r[20] = 0; hle_sprintf(l, "%s/card/%s", g_dir, r); for (k = 0; r[k]; k++) if (r[k] == '/') break; if (r[k] || p_stat(l, &y) != 1) continue; if (at++ < ofs || n >= max) continue;
		if (A2) { d = A2 + n * 40; memset(P(d), 0, 40); for (k = 0; r[k]; k++) S8(d + k, r[k]); S32(d + 20, 0x50); S32(d + 24, y); } n++; }
	if (f >= 0) p_close(f); if (A3) S32(A3, n); V0 = 0; hle_log("card: %d files\n", n); }
H(MemCardSync) { hle_poll(); if (!s_mc) { V0 = -1; return; } if (A1) S32(A1, s_mc); if (A2) S32(A2, s_mcr); s_mc = 0; V0 = 1; }
H(open) { V0 = -1; } H(close) { V0 = -1; } H(read) { V0 = -1; } H(write) { V0 = -1; } H(lseek) { V0 = -1; } H(firstfile) { V0 = 0; } H(nextfile) { V0 = 0; }
/* ---- pads ---- */
static u32 s_pad[2], s_act; static int s_actN;
static NOSAVE u32 s_padNow; static NOSAVE int s_padEnd;
static void pad_put(void) { u32 b; if (!s_padOn || !s_pad[0]) return; b = ~(s_vbReal < s_padEnd ? s_padNow : plat_buttons()); S8(s_pad[0], 0); S8(s_pad[0] + 1, 0x41); S8(s_pad[0] + 2, b); S8(s_pad[0] + 3, b >> 8); if (s_pad[1]) S8(s_pad[1], 0xff); }
/* The game looks at the pad once a step, 33 ms or more apart. Called right before it: a key pressed and let go in between still counts for this step, one let go and pressed again is let go now and pressed in the next (as in the CTR port) */
static void pad_step(void) { static NOSAVE u8 h0[16], r0[16]; static NOSAVE u32 last, carry; const volatile unsigned char *n = plat_key_counts(); u32 hit = 0, rel = 0, b, again; int i;
	for (i = 0; n && i < 16; i++) { u8 h = n[i], r = n[16 + i]; if ((signed char)(h - h0[i]) > 0) hit |= 1u << i; if (r != r0[i]) rel |= 1u << i; h0[i] = h; r0[i] = r; }
	b = plat_buttons() | hit | carry; again = last & rel & hit; b &= ~again; carry = again; last = b; s_padNow = b; s_padEnd = s_vbReal + 6; pad_put(); }
/* the game puts the small motor into byte 1 and the big one into byte 3 (its PadSetActAlign: ff 0 ff 1) */
static void rumble(void) { u8 b[2]; const u8 *a = s_padOn && s_act && s_actN >= 4 ? (const u8 *)P(s_act) : 0; if (a) { b[0] = a[1] != 0; b[1] = a[3]; } rumble_game(a ? b : 0); }
H(PadInitDirect) { s_pad[0] = A0; s_pad[1] = A1; S8(A0, 0xff); S8(A1, 0xff); } H(PadStartCom) { s_padOn = 1; } H(PadStopCom) { s_padOn = 0; }
H(PadGetState) { V0 = A0 ? 0 : 6; } H(PadSetAct) { if (!A0) { s_act = A1; s_actN = A2; } } H(PadSetActAlign) { V0 = 1; } 

/* ---- disc ---- */
#define BCD(v) ((v) / 10 << 4 | (v) % 10)
#define UNB(v) (((v) >> 4) * 10 + ((v) & 15))
static NOSAVED int s_disc = -1; static int s_set;
static int msf(u32 p) { return (UNB(L8(p)) * 60 + UNB(L8(p + 1))) * 75 + UNB(L8(p + 2)) - 150; }
static void setmsf(u32 p, int i) { i += 150; S8(p + 2, BCD(i % 75)); i /= 75; S8(p + 1, BCD(i % 60)); S8(p, BCD(i / 60)); }
/* The drive. The game keeps a queue of orders (80024cfc): data by DsPacket(ReadN) and a function called for every sector, voices by a filter and DsPacket(ReadS) - of 32 or 8 voices
   that lie sector by sector beside each other only the wanted one is read here -, films by DsRead2. Answers come at the next look at the clock, never inside the call: the game notes its own state after it */
#define RES 0x8000e000u
int cdda_room(void);
static struct { int on, lba; u32 cb; } s_dr; static struct { int on, lba, step, from; u64 t0; } s_v; static struct { u32 cb; int loc; } s_ans[8];   /* loc: 1 the answer holds the place at 0 (GetlocL), 2 at 5 (GetlocP) */ static int s_nans, s_id, s_chan;
static NOSAVE u8 s_sec[16][2352], s_one[2352]; static NOSAVE int s_bufAt, s_bufN; static u32 s_cur; static NOSAVE int busy, s_was;           /* busy: 1 data, 2 a voice is being read in the background */
enum { VOICE = 13005, VOICES = 47005, FILM = 47005 };                      /* RY_XA00.XA: eight pieces of music or speech lie sector by sector beside each other */
static int loading(void) { return s_dr.cb || s_nans; }
/* The English pictures (tools/eng/english.py): sectors of RUDATA.BIN that take the place of the disc's. eng_open before gt_run; without it the game stays Japanese */
enum { RUDATA = 227, ENGMAX = 1020 };
static NOSAVED int s_eng = -1; static NOSAVE int s_engN; static NOSAVE struct { char id[4]; int n; u16 sec[ENGMAX]; } s_engH;
int eng_open(const char *f) { int i; s_eng = p_open(f, 0); if (s_eng < 0) return 0; if (p_read(s_eng, 0, &s_engH, sizeof s_engH) != sizeof s_engH || memcmp(s_engH.id, "ENG1", 4) || s_engH.n < 1 || s_engH.n > ENGMAX) { p_close(s_eng); s_eng = -1; return 0; }
	for (i = 1; i < s_engH.n; i++) if (s_engH.sec[i] <= s_engH.sec[i - 1]) { p_close(s_eng); s_eng = -1; return 0; } s_engN = s_engH.n; return s_engN; }
/* and a few numbers of the program: how wide the pieces of these pictures are */
static void eng_numbers(void) { static NOSAVE u8 b[2048]; int i, n; if (!s_engN || p_read(s_eng, 2048, b, 2048) != 2048) return; n = b[0] | b[1] << 8; for (i = 0; i < n && i < 340; i++) { const u8 *q = b + 4 + i * 6; S16(q[0] | q[1] << 8 | q[2] << 16 | (u32)q[3] << 24, q[4] | q[5] << 8); } }
static void english(int lba, u8 (*b)[2352], int k) { int a = 0, z = s_engN, first = lba - RUDATA; if (!z || first < 0 || first + k <= s_engH.sec[0] || first > s_engH.sec[z - 1]) return;
	while (a < z) { int m = (a + z) >> 1; if (s_engH.sec[m] < first) a = m + 1; else z = m; }
	for (; a < s_engN && s_engH.sec[a] < first + k; a++) if (p_read(s_eng, (a + 2) * 2048, b[s_engH.sec[a] - first] + 24, 2048) != 2048) hle_log("eng.bin: read error at %d\n", a); }
static void discRead(int lba, u32 to, int n) { while (n-- > 0) { p_read(s_disc, lba++ * 2352, s_sec[0], 2352); memcpy(P(to), s_sec[0] + 24, 2048); to += 2048; } s_bufN = 0; }
static void drive_stop(void) { if (s_v.on) { s_v.on = 0; xa_stop(); } s_dr.on = 0; }
static int answer(u32 cb, int loc) { if (++s_id > 0x7fff) s_id = 1; if (cb && s_nans < 8) { s_ans[s_nans].cb = cb; s_ans[s_nans++].loc = loc; } return s_id; }
static int head(void) { return s_v.on ? s_v.from + (int)((now() - s_v.t0) * 3 / 20000) : s_set; }                     /* 150 sectors a second */
static void drive(void) { int i, n = s_nans; u32 cb[8]; int loc[8];
	for (i = 0; i < n; i++) { cb[i] = s_ans[i].cb; loc[i] = s_ans[i].loc; } s_nans = 0; for (i = 0; i < n; i++) { memset(P(RES), 0, 8); if (loc[i]) setmsf(loc[i] == 2 ? RES + 5 : RES, head()); guest(cb[i], 2, RES); }
	if (busy) { int got; if (!p_read_ready()) return; got = p_read_wait(); i = busy; busy = 0;
		if (i == 1) { s_bufAt = s_was; s_bufN = got < 0 ? 0 : got / 2352; english(s_was, s_sec, s_bufN); if (!s_bufN && s_dr.cb) { hle_log("disc: read error at %d\n", s_was); plat_sleep_us(20000); } } else if (s_v.on && s_was == s_v.lba) { if (got == 2352) { if (s_one[18] & 4) xa_sector(s_one); } else hle_log("voice: read error\n"); s_v.lba += s_v.step; } }
	while (s_dr.on && s_dr.cb && s_dr.lba >= s_bufAt && s_dr.lba < s_bufAt + s_bufN) { s_cur = s_dr.lba++ - s_bufAt; guest(s_dr.cb, 1, RES); }
	if (busy) return; if (s_v.on && s_v.lba < VOICES && cdda_room() >= 4100) { busy = 2; s_was = s_v.lba; p_read_start(s_disc, s_was * 2352, s_one, 2352); }
	else if (s_dr.on && s_dr.cb) { busy = 1; s_was = s_dr.lba; p_read_start(s_disc, s_was * 2352, s_sec, 16 * 2352); } }
H(DsInit) { V0 = 1; } H(DsReset) { drive_stop(); s_nans = 0; s_dr.cb = 0; V0 = 1; } HA(800613d8) { s_dr.cb = 0; s_dr.on = 0; } H(DsMix) { V0 = 1; } H(DsStatus) { V0 = 2; } H(DsQueueLen) { hle_poll(); V0 = 0; } H(DsSync) { hle_poll(); if (A1) memset(P(A1), 0, 8); V0 = 2; }
H(DsControl) { int k = A0 & 255; if (k == 0xd && A1) s_chan = L8(A1 + 1); if (k == 9 || k == 8) drive_stop(); V0 = 1; }
H(DsCommand) { int k = A0 & 255; if (k == 0xd && A1) s_chan = L8(A1 + 1); if (k == 9 || k == 8) drive_stop(); V0 = answer(A2, k == 0x10 ? 1 : k == 0x11 ? 2 : 0); }
H(DsPacket) { int k = A2 & 255; if (A1) s_set = msf(A1); drive_stop();
	if (k == 6) { s_dr.on = 1; s_dr.lba = s_set; }
	else if (k == 0x1b) { if (s_set < VOICE || s_set >= VOICES) hle_log("voice: not at %d\n", s_set); else { s_v.on = 1; s_v.step = 8; s_v.from = s_set; s_v.t0 = now(); s_v.lba = s_set + ((s_chan - (s_set - VOICE)) & 7); xa_start(5000); hle_log("voice at %d, %d of 8\n", s_set - VOICE, s_chan); } }
	V0 = answer(A3, 0); }
H(DsStartReadySystem) { s_dr.cb = A0; V0 = 1; } H(DsEndReadySystem) { s_dr.cb = 0; s_dr.on = 0; }
H(DsGetSector) { memcpy(P(A0), s_sec[s_cur] + 24, A1 * 4); V0 = 1; }
static int isoFind(const char *n, int *size) { static NOSAVE u8 d[2352]; int l, p, i, k; u32 at, z = 4096; if (p_read(s_disc, 16 * 2352, d, 2352) < 2352) return 0; at = d[24 + 158] | d[24 + 159] << 8 | d[24 + 160] << 16;
	for (;;) { int hit = 0; if (*n == '\\') n++; for (k = 0; !hit && k < (int)(z >> 11); k++) { if (p_read(s_disc, (at + k) * 2352, d, 2352) < 2352) return 0; for (p = 24; !hit && p < 24 + 2048 && (l = d[p]); p += l) { for (i = 0; i < d[p + 32] && n[i] == (char)d[p + 33 + i]; i++) ; if (i == d[p + 32] && (!n[i] || n[i] == '\\')) { hit = 1; z = d[p + 10] | d[p + 11] << 8 | d[p + 12] << 16 | d[p + 13] << 24; at = d[p + 2] | d[p + 3] << 8 | d[p + 4] << 16; n += i; } } }
		if (!hit) return 0; if (!*n) { *size = z; return at; } } }
H(DsSearchFile) { int z = 0, at = isoFind((const char *)P(A1), &z); hle_log("file %s at %d, %d bytes\n", (u32)P(A1), at, z); V0 = 0; if (!at) return; setmsf(A0, at); S8(A0 + 3, 0); S32(A0 + 4, z); V0 = A0; }
/* 80035b74: a0 file of the disc (0 RUDATA.BIN), a1 where to, a2 first sector, a3 bytes, 0 all. The table at 80066d28: place and size. 80035cc4: is it there? The game does nothing but wait for it, so it is read here at once */
static void quiet(void) { drive_stop(); if (busy) { p_read_wait(); busy = 0; } s_bufN = 0; }
HA(80035b74) { u32 q = 0x80066d28u + A0 * 8, to = A1; int lba = msf(q) + A2, n = A3 ? A3 : L32(q + 4), all = n; if (to == OVL_BASE) ovl_loaded(A0 ? -1 : (int)A2); quiet(); if ((to & 0x1fffff) + n > 0x200000) { hle_log("file: %d bytes to %x\n", n, to); n = 0; }
	while (n > 0) { int k = (n + 2047) >> 11, i, got, tries = 0; if (k > 16) k = 16; while ((got = p_read(s_disc, lba * 2352, s_sec, k * 2352)) < k * 2352 && tries++ < 20) plat_sleep_us(20000); if (got < k * 2352) { hle_log("disc: read error at %d\n", lba); break; }
		english(lba, s_sec, k); for (i = 0; i < k && n > 0; i++, n -= 2048, to += 2048) memcpy(P(to), s_sec[i] + 24, n < 2048 ? n : 2048); lba += k; }
	S8(0x80075164u, 7); (void)all; hle_poll(); }
HA(80035cc4) { hle_poll(); V0 = L8(0x80075164u) == 7; }
/* The film. 80088b7c of overlay 0 plays it from beginning to end; a0 its record: +4 first, +8 last picture, +14 the line it begins in */
NOSAVED int g_optFilm = 1; int film_play(int h, int lba, int secs, int last, int y);
void h_film(C *c) { int last = L32(A0 + 8), y = L16S(A0 + 14); hle_log("film of %d pictures, line %d\n", last, y); V0 = 1; if (g_optFilm) { quiet(); film_play(s_disc, FILM, 11600, last, y); } s_seen = s_vb; }
H(DsRead2) { V0 = 1; }
H(DecDCTReset) { } H(DecDCToutCallback) { V0 = 0; } H(DecDCTvlcBuild) { } H(StSetRing) { } H(StSetStream) { }

/* ---- drawing ---- */
/* the library's own functions that build commands (SetDrawEnv) keep areas inside the picture memory: they need its size */
H(ResetGraph) { V0 = ResetGraph(A0); S16(0x80072774u, 1024); S16(0x80072776u, 512); } H(SetGraphDebug) { V0 = 0; } H(DrawSyncCallback) { V0 = 0; } H(DrawSync) { V0 = DrawSync(A0); } H(SetDispMask) { SetDispMask(A0); }
H(ClearImage) { V0 = ClearImage(HP(A0), A1, A2, A3); } H(ClearImage2) { V0 = ClearImage(HP(A0), A1, A2, A3); } H(LoadImage2) { V0 = LoadImage(HP(A0), HP(A1)); } H(StoreImage2) { V0 = StoreImage(HP(A0), HP(A1)); } H(MoveImage2) { V0 = MoveImage(HP(A0), A1, A2); }
H(LoadImage) { V0 = LoadImage(HP(A0), HP(A1)); } H(StoreImage) { V0 = StoreImage(HP(A0), HP(A1)); } H(MoveImage) { V0 = MoveImage(HP(A0), A1, A2); }
extern int g_lowWorld; void gpu_low(int), gpu_lowList(void *);
#ifndef PHONE
#else
int g_noDraw;                                                            /* tests: the pictures nobody looks at are not drawn */
#endif
static void drawList(u32 a) { if (g_noDraw) return; s_skipDraw = s_skNow; DrawOTag(P(a)); s_skipDraw = 0; }
H(DrawOTag) { drawList(A0); } H(DrawPrim) { DrawPrim(HP(A0)); } H(PutDrawEnv) { PutDrawEnv(HP(A0)); V0 = A0; }
H(PutDispEnv) { PutDispEnv(HP(A0)); V0 = A0; } H(GetDrawEnv) { GetDrawEnv(HP(A0)); V0 = A0; }
H(ClearOTagR) { int n = A1, i; u32 a = A0; if (n > 0x8000 || (a & 0x1fffff) + n * 4u > 0x200000u) { static int k; if (k++ < 20) hle_log("ClearOTagR %x %x from %x\n", a, n, c->r[31]); V0 = a; return; } w32 *o = (w32 *)P(a); o[0] = 0xffffff; for (i = 1; i < n; i++, a += 4) o[i] = a & 0xffffff; V0 = A0; }
/* ---- sound chip: what touches its registers directly. The rest of the library is the translated one ---- */
int SpuClearReverbWorkArea(int); int _spu_rev_startaddr[10]; extern u16 _spu_tsa; u32 SpuWrite(u8 *, u32); void SpuSetKey(int, u32); void SpuInit(void);
#define V_TSA 0x80072998u
#define V_IDLE 0x800729b4u
H(_spu_init) { SpuInit(); S16(V_TSA, 0x200); S32(0x8007299cu, 0); S32(0x800729a0u, 0); S32(0x800729a4u, 2); S32(0x800729a8u, 3); S32(0x800729acu, 8); S32(0x800729b0u, 7); S32(V_IDLE, 1); S32(0x800729b8u, 0); S32(0x800729bcu, 0); V0 = 0; }
H(SpuStart) { } H(_spu_Fw1ts) { }
H(_spu_t) { V0 = 0; if (A0 == 1) S32(0x800729d0u, 0); else if (A0 == 0) S32(0x800729d0u, 1); else if (A0 == 2) S16(V_TSA, A1 >> 3); else if (A0 == 3) { if (L32(0x800729d0u)) hle_log("sound memory read\n"); else { _spu_tsa = L16(V_TSA); snd_lock(); SpuWrite(P(A1), A2); snd_unlock(); } S32(V_IDLE, 1); if (L32(0x800729b8u)) guest(L32(0x800729b8u), 0, 0); } }
H(SpuIsTransferCompleted) { S32(V_IDLE, 1); V0 = 1; }
H(SpuSetKey) { SpuSetKey(A0, A1); }
H(SpuClearReverbWorkArea) { int i; for (i = 0; i < 10; i++) _spu_rev_startaddr[i] = L32(0x80072df0u + 4 * i); V0 = SpuClearReverbWorkArea(A0); }

/* ---- start ---- */
/* for the phone's log: the overlay and the piece of music */
const char *hle_where(int k) { static char m[8]; hle_sprintf(m, "%d", k ? s_v.on : L32(0x80074a2cu)); return m; }
/* The game has a stack of its own: so all it knows lies in variables, and a state can be saved and loaded from the thread's own stack while the game waits */
static u32 s_stack[0x20000 / 4] __attribute__((aligned(16))), s_gameSp; static int s_ended; static NOSAVE u32 s_mainSp; static NOSAVE int s_ask, s_keyWas; extern int g_optW, g_optH; void popup_open(int);
void co_switch(u32 *from, u32 to);
#if defined(__arm__)
__asm__(".text\n.arm\n.align 2\n.global co_switch\n.type co_switch, %function\nco_switch:\n stmfd sp!, {r4-r11, lr}\n str sp, [r0]\n mov sp, r1\n ldmfd sp!, {r4-r11, pc}\n");
enum { COREGS = 8 };
#else
__asm__(".text\n.global co_switch\nco_switch:\n mov 4(%esp), %eax\n mov 8(%esp), %ecx\n push %ebp\n push %ebx\n push %esi\n push %edi\n mov %esp, (%eax)\n mov %ecx, %esp\n pop %edi\n pop %esi\n pop %ebx\n pop %ebp\n ret\n");
enum { COREGS = 4 };
#endif
#ifndef PHONE
void hle_stacks(void) { int k; for (k = 1; k < (int)(sizeof s_stack / 4) && !s_stack[k]; k++) ; hle_log("stack: %d of %d bytes never used\n", k * 4, sizeof s_stack); }
#endif
static void game(void) { DYN(&s_c, 0x80044e8cu); s_ended = 1; for (;;) co_switch(&s_gameSp, s_mainSp); }
static void wantState(void) { int b = plat_buttons() & PAD_STATE, hit = g_stateKey || (b && !s_keyWas); s_keyWas = b; g_stateKey = 0; if (!hit || in_irq || s_mc) return; s_ask = 1; co_switch(&s_gameSp, s_mainSp); }
void hle_idle(void) { if (busy) { p_read_wait(); busy = 0; } }
#ifdef PHONE
extern char st_c0[], st_c1[]; void hle_code(char **a, char **b) { *a = st_c0; *b = st_c1; }
#else
void hle_code(char **a, char **b) { *a = *b = 0; }
#endif
void hle_stack(unsigned *low, unsigned *top) { *low = (u32)s_stack; *top = *low + sizeof s_stack; }
static void sizes(void) { }                       /* the 3D picture smaller; the user's choice, not the state's */
static int place(void) { return L32(0x80074a2cu); }
int gt_run(const char *disc, const char *dir, int x) { static NOSAVE u8 h[2352]; u32 a, n, i; C *c = &s_c; (void)x; for (i = 0; dir[i] && i < sizeof g_dir - 1; i++) g_dir[i] = dir[i]; g_dir[i] = 0;
	s_disc = p_open(disc, 0); if (s_disc < 0) { hle_log("no disc image\n"); return 1; }
	sizes();
	gte_start(); gpu_init(); spu_init(); p_read(s_disc, 24 * 2352, h, 2352); if (memcmp(h + 24, "PS-X EXE", 8) || *(w32 *)(h + 24 + 0x10) != 0x80044e8cu) { hle_log("not the disc SLPS-03495\n"); return 2; }
	a = *(w32 *)(h + 24 + 0x18); n = *(w32 *)(h + 24 + 0x1c); discRead(25, a, n >> 11); eng_numbers(); for (i = 0x80072000u; i < 0x80074d20u; i += 4) if (L32(i) >> 13 == 0x1f800000u >> 13) S32(i, 0x80004000u | (L32(i) & 0x1fff));       /* addresses of chip registers: see rec.py */
	S32(0x80044f3cu, 0x1ffff8);       /* the top of the memory: written for 8 MB, which the console shows as the same 2 MB four times */
	c->r[29] = 0x801fff00u; { u32 *t = s_stack + sizeof s_stack / 4 - 8 - COREGS - 1; s_stack[0] = 0x51ac4; t[COREGS] = (u32)game; s_gameSp = (u32)t; }
#ifndef PHONE
	{ extern const char *g_filmTest; if (g_filmTest) { film_play(s_disc, FILM, 11600, 2276, 30); return 0; } }
#endif
	while (!s_ended) { co_switch(&s_mainSp, s_gameSp); if (s_stack[0] != 0x51ac4) { hle_log("stack too small\n"); return 3; } if (s_ask) { s_ask = 0; popup_open(place()); s_keyWas = plat_buttons() & PAD_STATE; sizes(); } } return 0; }
