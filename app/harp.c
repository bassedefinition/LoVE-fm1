/* SPDX-License-Identifier: GPL-3.0-only
 * HARP: the arpeggiator of OMNI's white keys (harp.h). Written for this project. */
#include "harp.h"
#include "harmony.h"
const char *const HARP_RATE[HR_N] = { "1/4", "1/8.", "1/8", "1/16.", "8T", "1/16", "16T", "1/32", "32T" };
const uint16_t HARP_TICKS[HR_N] = { 384, 288, 192, 144, 128, 96, 64, 48, 32 };
const char *const HARP_RHYTHM[HY_N] = { "FULL", "GALLOP", "OFF", "3-3-2", "CLAVE", "ROLL", "5/16", "7/16", "9/16", "11/16", "CALL", "FEW" };
const char *const HARP_MOVE[HV_N] = { "OFF", "+1", "+2", "OCT", "-1", "-2" };
const char *const HARP_DOUBLE[HD_N] = { "OFF", "HARM", "OCT", "BOTH" };
const char *harp_mode(int m) { static const char *const M[HM_N - AM_N] = { "CO+DI", "THIRDS", "STAIRS", "BROKEN", "SHUFFL" }; return m < AM_N ? ARP_MODE[m] : M[m - AM_N]; }
/* a rhythm: the places of 16 it plays (the first: bit 0), those it stresses */
static const uint16_t RHY[HY_N][2] = { { 0xFFFF, 0x1111 }, { 0xDDDD, 0x1111 }, { 0x4444, 0x4040 }, { 0x4949, 0x0101 }, { 0x1449, 0x0401 }, { 0xB6DB, 0x1249 },
    { 0x1249, 0x0041 }, { 0x4A95, 0x0811 }, { 0x55AB, 0x0181 }, { 0x6DB7, 0x0921 }, { 0x005F, 0x0011 }, { 0x0841, 0x0001 } };
static uint32_t hash(uint32_t x) { x ^= x >> 16; x *= 0x7FEB352Du; x ^= x >> 15; x *= 0x846CA68Bu; return x ^ x >> 16; }
/* the strings of the run, low to high (ORD: as pressed) */
static int strings(const uint8_t *om, const int8_t *held, int n, int8_t *L)
{
    int8_t b[HARP_KEYS]; int size = om[OMV_HSIZE], N = 0;
    if (n > HARP_KEYS) n = HARP_KEYS;
    if (n < 1) return 0;
    if (size < n) size = n;
    if (size > HARP_KEYS) size = HARP_KEYS;
    for (int i = 0; i < n; i++) b[i] = held[i];
    if (om[OMV_HMODE] != AM_ORD) for (int i = 1; i < n; i++) { int8_t x = b[i]; int j = i; while (j > 0 && b[j - 1] > x) { b[j] = b[j - 1]; j--; } b[j] = x; }
    for (int o = 0; N < size; o++) for (int i = 0; i < n && N < size; i++) {
        int x = b[i] + (n > 1 ? 3 : 1) * o, was = 0;
        for (int j = 0; j < N; j++) was |= L[j] == x;
        if (!was) L[N++] = (int8_t)x;
    }
    if (om[OMV_HMODE] != AM_ORD) for (int i = 1; i < N; i++) { int8_t x = L[i]; int j = i; while (j > 0 && L[j - 1] > x) { L[j] = L[j - 1]; j--; } L[j] = x; }
    return N;
}
static int conv(int j, int N) { return j & 1 ? N - 1 - j / 2 : j / 2; }
/* how many notes the mode takes to come round */
static int round_of(int m, int N)
{
    int two = N > 1 ? 2 * N - 2 : 1;
    switch (m) {
    case AM_UPDN: case AM_DNUP: case AM_PINKY: case AM_THUMB: case HM_CD: return two;
    case AM_UP8: return N + 1;
    case AM_REPEAT: return 4;
    case AM_CHORD: return N > 3 ? N - 2 : 1;
    case HM_THIRDS: return N > 2 ? 2 * (N - 2) : N;
    case HM_STAIRS: return N > 2 ? 3 * (N - 2) : N;
    case HM_BROKEN: return 4 * ((N + 2) / 3);
    default: return N;
    }
}
void harp_pick(const uint8_t *om, const int8_t *held, int n, uint32_t pos, uint32_t step, uint32_t seed, int *walk, harp_hit *h)
{
    static const int8_t MV[HV_N] = { 0, 1, 2, 3, -1, -2 };
    int8_t L[HARP_KEYS]; int N = strings(om, held, n, L), m = om[OMV_HMODE], three = om[OMV_HRATE] == 4 || om[OMV_HRATE] == 6 || om[OMV_HRATE] == 8;
    uint32_t p = three ? pos % 12u : pos & 15u, r = hash(seed + step * 0x9E3779B9u), v = hash(seed ^ (pos + 1u) * 0x85EBCA6Bu);
    h->n = h->twice = h->go = 0; h->vel = 100;
    if (!N || m == AM_OFF || !((RHY[om[OMV_HRHY]][0] >> p) & 1u)) return;
    int acc = three && !om[OMV_HRHY] ? p % 3u == 0 : (RHY[om[OMV_HRHY]][1] >> p) & 1, P = round_of(m, N), k = (int)(step % (uint32_t)P), i, x;
    uint32_t turn = step / (uint32_t)P;
    h->go = 1;
    switch (m) {
    case AM_REPEAT: x = held[n - 1]; break;
    case AM_UP8: x = k < N ? L[k] : L[0] + 3 * ((L[N - 1] - L[0]) / 3 + 1); break;
    case AM_CHORD: x = L[k]; break;
    case HM_CD: x = L[conv(k < N ? k : 2 * N - 2 - k, N)]; break;
    case HM_THIRDS: x = L[N > 2 ? k / 2 + 2 * (k & 1) : k]; break;
    case HM_STAIRS: x = L[N > 2 ? k / 3 + k % 3 : k]; break;
    case HM_BROKEN: i = k / 4 * 3 + (k & 1 ? 2 : (k & 3) / 2); x = L[i < N ? i : N - 1]; break;
    case HM_SHUF: {                                           /* (never a string twice running: over the seam, the next one) */
        int8_t o[2][HARP_KEYS];
        for (int t = 0; t < 2; t++) {
            uint32_t q = hash(seed + (turn - 1u + (uint32_t)t) * 0xC2B2AE35u);
            for (i = 0; i < N; i++) o[t][i] = L[i];
            for (i = N - 1; i > 0; i--) { q = hash(q + 1u); int j = (int)(q % (uint32_t)(i + 1)); int8_t y = o[t][i]; o[t][i] = o[t][j]; o[t][j] = y; }
        }
        if (N > 2 && turn && o[1][0] == o[0][N - 1]) { int8_t y = o[1][0]; o[1][0] = o[1][1]; o[1][1] = y; }
        x = o[1][k]; break; }
    case AM_RND:                                              /* (nor here) */
        i = (int)(r % (uint32_t)N);
        if (N > 1 && step && i == *walk) i = (i + 1 + (int)((r >> 16) % (uint32_t)(N - 1))) % N;
        *walk = i; x = L[i]; break;
    default: {                                                /* the arpeggiator's, on the places 0..N-1 */
        static const arp_cfg A1 = { .oct = 1, .ord = 1 };
        arp_cfg c = A1; uint8_t id[HARP_KEYS], o[4] = { 0 }; for (i = 0; i < N; i++) id[i] = (uint8_t)i;
        c.mode = (uint8_t)m; arp_pick(&c, id, N, step, &r, walk, o);
        x = L[o[0]]; }
    }
    x += MV[om[OMV_HMOVE]] * (int)(turn & 3u);
    if (om[OMV_HVARY] && !acc && v % 200u < om[OMV_HVARY]) switch ((v >> 12) & 3u) {   /* VARY: one note in two at most, never a stressed one */
    case 0: x += 3; break;
    case 1: x += (v >> 14) & 1u ? 1 : -1; break;
    case 2: h->twice = 1; break;
    default: return;                                          /* (a hole) */
    }
    int d = om[OMV_HDBL], c = m == AM_CHORD ? (N < 3 ? N : 3) : 1;
    for (i = 0; i < c; i++) h->s[h->n++] = (int8_t)(c > 1 ? x + L[k + i] - L[k] : x);
    if ((d & HD_HARM) && c == 1) h->s[h->n++] = (int8_t)(x + 2);
    if ((d & HD_OCT) || (d && c > 1)) h->s[h->n++] = (int8_t)(x + 3);
    if (c > 1 && h->n == c + 1) for (i = 0; i < c; i++) if (h->s[i] == h->s[c]) { h->n--; break; }
    if (!acc) h->vel = (uint8_t)(100 - om[OMV_HACC] * 65 / 100);
}
