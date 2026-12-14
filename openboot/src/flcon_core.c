// SPDX-License-Identifier: GPL-2.0-or-later
// SPDX-FileCopyrightText: 2026 OpenBoot contributors
/* The pure half of the first-light console (flcon.h): geometry, glyphs, the ring. Host tested by tests/dbg_host/test_flcon.c. */
#include "flcon.h"
#include "early_logo.h"

/* One pixel. The grid math keeps every caller inside w x h; the check is the guard should it ever not. */
static void put_px(struct flcon *c, u64 x, u64 y, u32 v)
{
    if (x >= c->w || y >= c->h)
        return;
    *(volatile u32 *)(c->fb + y * c->stride + x * 4) = v;
}

/* Every scanline of text row r, black across the whole visible width (the logo or older text under it goes). */
static void clear_row(struct flcon *c, u32 r)
{
    u64 y = (u64)c->y0 + (u64)r * c->fh;

    for (u32 j = 0; j < c->fh; j++)
        for (u64 x = 0; x < c->w; x++)
            put_px(c, x, y + j, 0);
}

static void draw_glyph(struct flcon *c, u8 ch)
{
    const u8 *g = c->font + (u64)(ch - FLCON_FIRST_GLYPH) * c->fw * c->fh;
    u64 x = (u64)c->x0 + (u64)c->col * c->fw;
    u64 y = (u64)c->y0 + (u64)c->row * c->fh;

    for (u32 j = 0; j < c->fh; j++)
        for (u32 i = 0; i < c->fw; i++) {
            u8 v = g[j * c->fw + i];
            put_px(c, x + i, y + j, early_logo_pack(c->depth, v, v, v));
        }
}

/* To the start of the next row, at row 0 after the last. The row entered was cleared as the separator one newline ago; clear the one after it. */
static void newline(struct flcon *c)
{
    c->col = 0;
    if (++c->row >= c->rows) {
        c->row = 0;
        c->wraps++;
    }
    clear_row(c, (c->row + 1) % c->rows);
}

bool flcon_setup(struct flcon *c, void *fb, u64 stride, u64 w, u64 h, u64 depth, const u8 *font, u32 fw, u32 fh)
{
    u64 d = depth & 0xff;

    c->on = false;
    if (!fb || !font || (d != 30 && d != 32))
        return false;
    if (fw < 1 || fw > FLCON_MAX_CELL || fh < 1 || fh > FLCON_MAX_CELL)
        return false;
    if ((stride & 3) || stride / 4 < w || w < 2 * (u64)fw || h < 2 * (u64)fh)
        return false;
    u64 cols = (w - 2 * (u64)fw) / fw, rows = (h - 2 * (u64)fh) / fh;
    if (cols < FLCON_MIN_COLS || rows < FLCON_MIN_ROWS || cols > 0xffffffffull || rows > 0xffffffffull)
        return false;

    c->fb = fb;
    c->stride = stride;
    c->w = w;
    c->h = h;
    c->depth = depth;
    c->font = font;
    c->fw = fw;
    c->fh = fh;
    c->x0 = fw;
    c->y0 = fh;
    c->cols = (u32)cols;
    c->rows = (u32)rows;
    c->col = c->row = 0;
    c->wraps = 0;
    clear_row(c, 0);
    clear_row(c, 1);
    c->on = true;
    return true;
}

void flcon_putc(struct flcon *c, char ch)
{
    u8 b = (u8)ch;

    if (!c->on)
        return;
    if (b == '\n') {
        newline(c);
        return;
    }
    if (b == '\r') {
        c->col = 0;
        return;
    }
    if (b == '\t') {
        do
            flcon_putc(c, ' ');
        while (c->col % 8 && c->col < c->cols);
        return;
    }
    if (b < FLCON_FIRST_GLYPH || b >= FLCON_FIRST_GLYPH + FLCON_GLYPHS)
        b = '?';
    if (c->col >= c->cols)
        newline(c);
    draw_glyph(c, b);
    c->col++;
}

void flcon_write(struct flcon *c, const void *buf, size_t n)
{
    const char *p = buf;

    for (size_t i = 0; i < n; i++)
        flcon_putc(c, p[i]);
}
