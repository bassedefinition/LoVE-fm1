/* SPDX-License-Identifier: GPL-3.0-only
 * The FM-1 board, first part: a time base (timer 0, free running), the panel (ST7789 on SPI1) with a text
 * console, and the PLAY / REC keys. Polled, no interrupt: enough for the bench and for a RAM app.
 * Written for this project from the wiring facts in fm1.h. */
#include "fm1.h"
#include "board.h"

static uint32_t lsb_mhz = 60;

/* ---------------------------------------------------------------- time */
void time_init(uint32_t lsb)
{
    lsb_mhz = lsb ? lsb : 60;
    T0_CON = 0x4000u; T0_CNT = 0; T0_PRD = 0xFFFFFFFFu; T0_CON = 1;
}
uint32_t time_ticks(void) { return T0_CNT; }
uint32_t time_mhz(void) { return lsb_mhz; }
void time_wait_us(uint32_t us)
{
    while (us > 1000u) { time_wait_us(1000u); us -= 1000u; }      /* steps of 1 ms: no long count */
    uint32_t t0 = T0_CNT, n = us * lsb_mhz;
    while ((uint32_t)(T0_CNT - t0) < n) ;
}

/* ---------------------------------------------------------------- the panel */
static void spi_wait(void)
{
    uint32_t t0 = T0_CNT;
    while (!(SPI1_CON & (1u << 15))) if ((uint32_t)(T0_CNT - t0) > 20000u * lsb_mhz) break;   /* 20 ms at most */
    SPI1_CON |= 1u << 14;
}
static void spi_byte(uint8_t b) { SPI1_BUF = b; spi_wait(); }
static void lcd_cmd(uint8_t c) { pin_set(LCD_DC, 0); pin_set(LCD_CS, 0); spi_byte(c); pin_set(LCD_CS, 1); }
static void lcd_data(const uint8_t *d, int n) { pin_set(LCD_DC, 1); pin_set(LCD_CS, 0); while (n--) spi_byte(*d++); pin_set(LCD_CS, 1); }
static void lcd_dma(const void *p, uint32_t n)                   /* n bytes from internal RAM, n > 0 */
{
    pin_set(LCD_DC, 1); pin_set(LCD_CS, 0);
    const uint8_t *b = (const uint8_t *)p;
    while (n) {
        uint32_t k = n > 0x8000u ? 0x8000u : n;
        SPI1_CON &= ~(1u << 12);                                  /* transmit */
        SPI1_ADR = (uint32_t)(uintptr_t)b; SPI1_CNT = k; spi_wait();
        b += k; n -= k;
    }
    pin_set(LCD_CS, 1);
}
static void lcd_window(int x, int y, int w, int h)
{
    uint8_t d[4];
    lcd_cmd(0x2A); d[0] = 0; d[1] = (uint8_t)x; d[2] = 0; d[3] = (uint8_t)(x + w - 1); lcd_data(d, 4);
    lcd_cmd(0x2B); d[0] = 0; d[1] = (uint8_t)y; d[2] = 0; d[3] = (uint8_t)(y + h - 1); lcd_data(d, 4);
    lcd_cmd(0x2C);
}
static uint16_t line[240];
void lcd_fill(int x, int y, int w, int h, uint16_t rgb565)
{
    for (int i = 0; i < w; i++) line[i] = (uint16_t)((rgb565 >> 8) | (rgb565 << 8));   /* high byte first */
    lcd_window(x, y, w, h);
    pin_set(LCD_DC, 1);
    for (int r = 0; r < h; r++) lcd_dma(line, (uint32_t)w * 2u);
}
/* a tile sent while the CPU goes on: the window set (a few bytes, polled), then the pixels by DMA */
static int tile_on;
void lcd_tile_start(int x, int y, int w, int h, const void *px)
{
    {   /* the last tile's end; 3.3: never for ever (a tile is 4 ms at most: past 30, the transfer is given up) */
        uint32_t t0 = T0_CNT;
        while (lcd_tile_busy()) if ((uint32_t)(T0_CNT - t0) > 30000u * lsb_mhz) { SPI1_CON |= 1u << 14; pin_set(LCD_CS, 1); tile_on = 0; break; }
    }
    lcd_window(x, y, w, h);
    pin_set(LCD_DC, 1); pin_set(LCD_CS, 0);
    SPI1_CON &= ~(1u << 12);                                      /* transmit */
    SPI1_ADR = (uint32_t)(uintptr_t)px; SPI1_CNT = (uint32_t)(w * h * 2);
    tile_on = 1;
}
int lcd_tile_busy(void)
{
    if (!tile_on) return 0;
    if (!(SPI1_CON & (1u << 15))) return 1;
    SPI1_CON |= 1u << 14;
    pin_set(LCD_CS, 1);
    tile_on = 0;
    return 0;
}
void lcd_init(void)
{
    pin_out(LCD_CS, 1); pin_out(LCD_DC, 0); pin_out(LCD_CLK, 0); pin_out(LCD_MOSI, 0);
    pin_out(LCD_BL, 1);                                            /* dark until the panel is clean */
    IOMAP_CON1 |= 1u << 4;
    SPI1_CON = 0x4021u; SPI1_BAUD = 4;                             /* 12 MHz at a 60 MHz LSB */
    lcd_cmd(0x01); time_wait_us(150000);
    lcd_cmd(0x11); time_wait_us(120000);
    uint8_t v = 0x55; lcd_cmd(0x3A); lcd_data(&v, 1);
    v = 0x00; lcd_cmd(0x36); lcd_data(&v, 1);
    lcd_cmd(0x21); lcd_cmd(0x13);
    lcd_fill(0, 0, 240, 240, 0x0000);
    lcd_cmd(0x29);
    pin_set(LCD_BL, 0);
}
