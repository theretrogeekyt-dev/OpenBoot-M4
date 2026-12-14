// SPDX-License-Identifier: GPL-2.0-or-later
// SPDX-FileCopyrightText: 2026 OpenBoot contributors
/* flcon_core.c: the first-light console's geometry checks, glyph drawing, row wrap, the ring at the bottom and its separator row, and that no write
 * ever leaves the grid: canaries around the buffer and in the stride padding of every row. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dbg_test.h"
#include "early_logo.h"
#include "flcon.h"

#define FILL   0x5a
#define CANARY 4096
#define FW     8
#define FH     16

static u8 font[FLCON_GLYPHS * FW * FH];
static u8 *mem;
static u8 *fb;
static u64 g_stride, g_w, g_h;

/* glyph g: every pixel g + 0x20, so a drawn cell is never black and each glyph is told apart by its value */
static void make_font(void)
{
    for (u32 g = 0; g < FLCON_GLYPHS; g++)
        memset(font + (size_t)g * FW * FH, (int)(g + FLCON_FIRST_GLYPH), FW * FH);
}

static void alloc_fb(u64 stride, u64 w, u64 h)
{
    free(mem);
    g_stride = stride;
    g_w = w;
    g_h = h;
    mem = malloc(stride * h + 2 * CANARY);
    memset(mem, FILL, stride * h + 2 * CANARY);
    fb = mem + CANARY;
    make_font();
}

static u32 px(u64 x, u64 y)
{
    u32 v;
    memcpy(&v, fb + y * g_stride + x * 4, 4);
    return v;
}

static const u32 FILLPX = 0x5a5a5a5au;

/* nothing outside the framebuffer and nothing in the padding past w pixels of any row was touched */
static int outside_untouched(void)
{
    for (u32 i = 0; i < CANARY; i++)
        if (mem[i] != FILL || mem[CANARY + g_stride * g_h + i] != FILL)
            return 0;
    for (u64 y = 0; y < g_h; y++)
        for (u64 b = g_w * 4; b < g_stride; b++)
            if (fb[y * g_stride + b] != FILL)
                return 0;
    return 1;
}

static int cell_is(const struct flcon *c, u32 col, u32 row, char ch)
{
    u32 want = early_logo_pack(c->depth, (u8)ch, (u8)ch, (u8)ch);
    for (u32 y = 0; y < c->fh; y++)
        for (u32 x = 0; x < c->fw; x++)
            if (px(c->x0 + col * c->fw + x, c->y0 + row * c->fh + y) != want)
                return 0;
    return 1;
}

static int row_black(const struct flcon *c, u32 row)
{
    for (u32 y = 0; y < c->fh; y++)
        for (u64 x = 0; x < c->w; x++)
            if (px(x, c->y0 + row * c->fh + y) != 0)
                return 0;
    return 1;
}

static struct flcon small(void)
{
    struct flcon c;
    /* 12 x 6 cells of 8 x 16 inside a one-cell margin, 16 bytes of stride padding per row */
    alloc_fb(14 * FW * 4 + 16, 14 * FW, 8 * FH);
    CHECK(flcon_setup(&c, fb, g_stride, g_w, g_h, 30, font, FW, FH));
    return c;
}

TEST(setup_rejects_bad_geometry_and_writes_nothing)
{
    struct flcon c;
    alloc_fb(400 * 4, 400, 300);
    CHECK(!flcon_setup(&c, NULL, g_stride, g_w, g_h, 30, font, FW, FH));
    CHECK(!flcon_setup(&c, fb, g_stride, g_w, g_h, 30, NULL, FW, FH));
    CHECK(!flcon_setup(&c, fb, g_stride, g_w, g_h, 24, font, FW, FH));
    CHECK(!flcon_setup(&c, fb, g_w * 4 - 4, g_w, g_h, 30, font, FW, FH)); /* stride holds fewer than w pixels */
    CHECK(!flcon_setup(&c, fb, g_stride + 2, g_w, g_h, 30, font, FW, FH)); /* not a multiple of 4 */
    CHECK(!flcon_setup(&c, fb, g_stride, g_w, g_h, 30, font, 0, FH));
    CHECK(!flcon_setup(&c, fb, g_stride, g_w, g_h, 30, font, FW, FLCON_MAX_CELL + 1));
    CHECK(!flcon_setup(&c, fb, g_stride, (FLCON_MIN_COLS + 1) * FW, g_h, 30, font, FW, FH)); /* 7 columns inside the margin */
    CHECK(!flcon_setup(&c, fb, g_stride, g_w, (FLCON_MIN_ROWS + 1) * FH, 30, font, FW, FH)); /* 2 rows inside the margin */
    for (u64 i = 0; i < g_stride * g_h; i++)
        if (fb[i] != FILL) {
            CHECK(0);
            break;
        }
    CHECK(outside_untouched());
}

TEST(setup_grid_of_a_retina_screen_and_cleared_rows)
{
    struct flcon c;
    alloc_fb(2560 * 4, 2560, 1664);
    CHECK(flcon_setup(&c, fb, g_stride, g_w, g_h, 30 | EARLY_LOGO_RETINA, font, FW, FH));
    CHECK_EQ(c.cols, 318);
    CHECK_EQ(c.rows, 102);
    CHECK_EQ(c.x0, FW);
    CHECK_EQ(c.y0, FH);
    CHECK(c.on && c.col == 0 && c.row == 0 && c.wraps == 0);
    CHECK(row_black(&c, 0));
    CHECK(row_black(&c, 1));
    CHECK_EQ(px(0, FH + 2 * FH), FILLPX); /* row 2 was not touched */
    CHECK_EQ(px(0, 0), FILLPX);           /* nor the top margin */
    CHECK(outside_untouched());
}

TEST(glyphs_land_in_their_cells_30_and_32_bit)
{
    struct flcon c = small();
    flcon_write(&c, "Az", 2);
    CHECK(cell_is(&c, 0, 0, 'A'));
    CHECK(cell_is(&c, 1, 0, 'z'));
    CHECK_EQ(px(c.x0 + 2 * FW, c.y0), 0); /* cell 2 of the cleared row is still black */
    CHECK_EQ(c.col, 2);

    alloc_fb(14 * FW * 4, 14 * FW, 8 * FH);
    CHECK(flcon_setup(&c, fb, g_stride, g_w, g_h, 32, font, FW, FH));
    flcon_putc(&c, '~');
    CHECK(cell_is(&c, 0, 0, '~'));
    CHECK_EQ(px(c.x0, c.y0), 0x7e7e7eu);
    CHECK(outside_untouched());
}

TEST(controls_and_non_ascii)
{
    struct flcon c = small();
    flcon_write(&c, "ab\rX", 4);
    CHECK(cell_is(&c, 0, 0, 'X'));
    CHECK(cell_is(&c, 1, 0, 'b'));
    CHECK_EQ(c.col, 1);
    flcon_putc(&c, '\t');
    CHECK_EQ(c.col, 8);
    flcon_putc(&c, (char)0x01);
    flcon_putc(&c, (char)0xc3);
    CHECK(cell_is(&c, 8, 0, '?'));
    CHECK(cell_is(&c, 9, 0, '?'));
    flcon_putc(&c, '\t'); /* from column 10 the next stop (16) is past the 12 columns: the row ends there */
    CHECK_EQ(c.col, c.cols);
    flcon_putc(&c, 'q');
    CHECK_EQ(c.row, 1);
    CHECK(cell_is(&c, 0, 1, 'q'));
    CHECK(outside_untouched());
}

TEST(full_row_continues_below_without_a_blank_row)
{
    struct flcon c = small();
    for (u32 i = 0; i < c.cols; i++)
        flcon_putc(&c, 'a');
    CHECK_EQ(c.row, 0);
    CHECK_EQ(c.col, c.cols);
    flcon_putc(&c, '\n'); /* a newline right after a full row is one row down, not two */
    CHECK_EQ(c.row, 1);
    CHECK_EQ(c.col, 0);
    for (u32 i = 0; i < c.cols + 1; i++)
        flcon_putc(&c, 'b');
    CHECK_EQ(c.row, 2);
    CHECK(cell_is(&c, 0, 2, 'b'));
    CHECK(cell_is(&c, c.cols - 1, 1, 'b'));
    CHECK(row_black(&c, 3)); /* the separator below the row in use */
    CHECK(outside_untouched());
}

TEST(ring_at_the_bottom_keeps_a_separator_and_older_text)
{
    struct flcon c = small();
    char line[3] = {'0', '\n', 0};
    for (u32 i = 0; i < c.rows + 2; i++) { /* rows + 2 lines: the last two are on rows 0 and 1 again */
        line[0] = (char)('0' + i);
        flcon_write(&c, line, 2);
    }
    CHECK_EQ(c.wraps, 1);
    CHECK_EQ(c.row, 2);
    CHECK(cell_is(&c, 0, 0, (char)('0' + c.rows)));
    CHECK(cell_is(&c, 0, 1, (char)('0' + c.rows + 1)));
    CHECK(row_black(&c, 2));             /* the row about to be written: cleared before it is entered */
    CHECK(row_black(&c, 3));             /* the separator */
    CHECK(cell_is(&c, 0, 4, '4'));       /* older text below the separator stays readable */
    CHECK(cell_is(&c, 0, c.rows - 1, (char)('0' + c.rows - 1)));
    CHECK(outside_untouched());
}

TEST(many_wraps_stay_inside_the_grid)
{
    struct flcon c = small();
    for (u32 i = 0; i < 5000; i++)
        flcon_putc(&c, (char)(i % 97 == 0 ? '\n' : 0x20 + (i % 95)));
    CHECK(c.wraps > 5);
    CHECK(c.row < c.rows && c.col <= c.cols);
    CHECK(row_black(&c, (c.row + 1) % c.rows));
    CHECK(outside_untouched());
}

TEST(off_draws_nothing)
{
    struct flcon c = small();
    u8 *copy = malloc(g_stride * g_h);
    memcpy(copy, fb, g_stride * g_h);
    c.on = false;
    flcon_write(&c, "hello\nworld\n", 12);
    CHECK_MEM(fb, copy, g_stride * g_h);
    CHECK(c.col == 0 && c.row == 0);
    free(copy);
}

static void font_size_is(const char *path, long size)
{
    FILE *f = fopen(path, "rb");
    CHECK(f != NULL);
    if (!f)
        return;
    fseek(f, 0, SEEK_END);
    CHECK_EQ(ftell(f), size);
    fclose(f);
}

/* flcon.c draws with these two fonts: 8x16, and 16x32 on a Retina panel (the choice of fb.c) */
TEST(real_console_fonts_have_the_layout_assumed)
{
    font_size_is("../../openboot/font/font.bin", FLCON_GLYPHS * 8 * 16);
    font_size_is("../../openboot/font/font_retina.bin", FLCON_GLYPHS * 16 * 32);
}
