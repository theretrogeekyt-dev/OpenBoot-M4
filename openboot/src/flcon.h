/* SPDX-License-Identifier: GPL-2.0-or-later */
/* SPDX-FileCopyrightText: 2026 OpenBoot contributors */
/* First-light console (OB_FIRSTLIGHT builds only): every console line drawn as text straight into the framebuffer iBoot hands over, with the MMU
 * off and no heap, the way early_logo.c draws the logo. It exists for bring-up on a Mac that has no debug link: what the boot prints is on the
 * screen. flcon_core.c is the pure half (host tested in tests/dbg_host/test_flcon.c); flcon.c is the hardware half. */
#ifndef FLCON_H
#define FLCON_H

#include "types.h"
#include "xnuboot.h"

#define FLCON_FIRST_GLYPH 0x20 /* the console font holds 0x20..0x7e, fw * fh gray bytes per glyph (fb.c font_get_pixel) */
#define FLCON_GLYPHS      95
#define FLCON_MIN_COLS    8
#define FLCON_MIN_ROWS    3 /* the text row, the cleared separator row below it, and one more */
#define FLCON_MAX_CELL    64

struct flcon {
    u8 *fb;
    u64 stride, w, h, depth;
    const u8 *font;
    u32 fw, fh;
    u32 x0, y0;     /* pixel origin of cell (0, 0): one cell of margin on every side */
    u32 cols, rows; /* the text grid inside the margin */
    u32 col, row;   /* the next cell to draw */
    u64 wraps;      /* how often the last row was passed and the text went on at the top */
    bool on;
};

/* Accept the geometry only when: fb and font are set, depth is 30 or 32 (low byte), the stride is a multiple of 4 and holds w pixels, the cell is
 * 1..FLCON_MAX_CELL pixels each way, and the grid inside a one-cell margin has at least FLCON_MIN_COLS x FLCON_MIN_ROWS cells. On success the
 * console is on, at cell (0, 0), with rows 0 and 1 cleared to black across the whole width. The framebuffer's address range is the caller's to
 * check (early_logo_geom_ok). Never writes anything when it returns false. */
bool flcon_setup(struct flcon *c, void *fb, u64 stride, u64 w, u64 h, u64 depth, const u8 *font, u32 fw, u32 fh);

/* Draw one byte: printable ASCII as its glyph, '\n' to the next row, '\r' to column 0, '\t' to the next multiple of 8 columns, anything else as '?'.
 * A full row continues on the next one. Leaving the last row goes on at row 0 (wraps counts it). Entering a row always finds it cleared: the row after
 * the one being entered is cleared, so a blank row separates the newest text from the oldest. Every write stays inside the grid. Nothing when off. */
void flcon_putc(struct flcon *c, char ch);
void flcon_write(struct flcon *c, const void *buf, size_t n);

/* hardware half (flcon.c): flcon_hw_init in _start_c right after early_logo_draw; flcon_hw_write from iodev_console_write; flcon_hw_off before
 * anything maps or caches the framebuffer. */
void flcon_hw_init(const struct boot_args *ba);
void flcon_hw_write(const void *buf, size_t n);
void flcon_hw_off(void);
bool flcon_hw_on(void);

#endif
