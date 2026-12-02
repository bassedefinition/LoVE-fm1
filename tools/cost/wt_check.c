/* SPDX-License-Identifier: GPL-3.0-only
 * LXR's wavetables (saw, square, triangle: 11 tables of 1024 points, one an octave): each table's highest harmonic
 * above the 16-bit floor, the points it needs at band 0's oversampling (same linear-interpolation quality), and
 * the error left if it were stored that short and read back by linear interpolation. Decides how short each octave's
 * table can be without changing the sound. */
#include <math.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

extern const int16_t sawTable[11][1024], recTable[11][1024], triTable[11][1024];

static double amp[513];
static void spectrum(const int16_t *t)
{
    for (int k = 0; k <= 512; k++) {
        double re = 0, im = 0;
        for (int n = 0; n < 1024; n++) { double a = 2 * M_PI * k * n / 1024; re += t[n] * cos(a); im -= t[n] * sin(a); }
        amp[k] = sqrt(re * re + im * im) / 512;
    }
}
/* the table resampled to len points (its own values at those phases) and read back at 1024 phases, linearly */
static double lerp_err(const int16_t *t, int len)
{
    int step = 1024 / len; double worst = 0;
    for (int n = 0; n < 1024; n++) {
        int i = n / step, f = n % step;
        double a = t[(i * step) & 1023], b = t[((i + 1) * step) & 1023];
        double y = a + (b - a) * f / step, e = fabs(y - t[n]);
        if (e > worst) worst = e;
    }
    return worst;
}
int main(void)
{
    const char *name[3] = { "saw", "square", "tri" };
    const int16_t (*tab[3])[1024] = { sawTable, recTable, triTable };
    printf("| Wave | Band | Highest harmonic (> -90 dB) | Peak | Err at 512 | 256 | 128 | 64 |\n|---|---|---|---|---|---|---|---|\n");
    for (int w = 0; w < 3; w++)
        for (int b = 0; b < 11; b++) {
            const int16_t *t = tab[w][b];
            spectrum(t);
            double ref = 0; int peak = 0;
            for (int n = 0; n < 1024; n++) if (abs(t[n]) > peak) peak = abs(t[n]);
            for (int k = 1; k <= 512; k++) if (amp[k] > ref) ref = amp[k];
            int hi = 0;
            for (int k = 1; k <= 512; k++) if (amp[k] > ref * pow(10, -90 / 20.0)) hi = k;
            printf("| %s | %d | %d | %d | %.0f | %.0f | %.0f | %.0f |\n", name[w], b, hi, peak,
                   lerp_err(t, 512), lerp_err(t, 256), lerp_err(t, 128), lerp_err(t, 64));
        }
    /* symmetries that would let half a table (or a quarter) stand for it, exactly or within a few steps, and how
     * close each table is to the next octave's */
    printf("\n| Wave | Band | odd t[n]+t[-n] | half-wave t[n]+t[n+512] | mirror t[n]-t[512-n] | vs next band |\n|---|---|---|---|---|---|\n");
    for (int w = 0; w < 3; w++)
        for (int b = 0; b < 11; b++) {
            const int16_t *t = tab[w][b];
            int odd = 0, half = 0, mir = 0, nx = 0;
            for (int n = 0; n < 1024; n++) {
                int a = abs(t[n] + t[(1024 - n) & 1023]); if (a > odd) odd = a;
                a = abs(t[n] + t[(n + 512) & 1023]); if (a > half) half = a;
                a = abs(t[n] - t[(512 - n) & 1023]); if (a > mir) mir = a;
                if (b < 10) { a = abs(t[n] - tab[w][b + 1][n]); if (a > nx) nx = a; }
            }
            printf("| %s | %d | %d | %d | %d | %d |\n", name[w], b, odd, half, mir, nx);
        }
    /* the symmetry's phase may be shifted: the best offset for the odd one */
    for (int w = 0; w < 3; w++) {
        const int16_t *t = tab[w][0]; int best = 1 << 30, bo = 0;
        for (int o = 0; o < 1024; o++) {
            int m = 0;
            for (int n = 0; n < 1024; n++) { int a = abs(t[(o + n) & 1023] + t[(o - n + 2048) & 1023]); if (a > m) m = a; }
            if (m < best) { best = m; bo = o; }
        }
        printf("%s band 0: odd about point %d, worst %d\n", name[w], bo, best);
    }
    return 0;
}
