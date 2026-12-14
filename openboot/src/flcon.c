// SPDX-License-Identifier: GPL-2.0-or-later
// SPDX-FileCopyrightText: 2026 OpenBoot contributors
/* The hardware half of the first-light console (flcon.h). Linked only with OB_FIRSTLIGHT=1. Same preconditions as early_logo_draw: the MMU off
 * (the framebuffer address in boot_args is physical) and the video fields sane. Drawn by the boot CPU only, before any secondary core runs. */
#include "flcon.h"
#include "arm_cpu_regs.h"
#include "early_logo.h"
#include "utils.h"

extern u8 _binary_build_font_bin_start[];
extern u8 _binary_build_font_retina_bin_start[];

static struct flcon flcon;

static bool mmu_on_now(void)
{
    sysop("isb");
    u64 sctlr = in_el2() ? mrs(SCTLR_EL2) : mrs(SCTLR_EL1);
    return (sctlr & SCTLR_M) != 0;
}

void flcon_hw_init(const struct boot_args *ba)
{
    const struct boot_video *v = &ba->video;

    flcon.on = false;
    if (mmu_on_now())
        return; /* path C or a mapped boot: the address is not a physical one; the screen stays as iBoot or the logo left it */
    if (!early_logo_geom_ok(v, ba->phys_base, ba->mem_size))
        return;
    /* the console font choice of fb.c: the 16x32 font on a Retina panel, 8x16 otherwise */
    if (v->depth & EARLY_LOGO_RETINA)
        flcon_setup(&flcon, (void *)v->base, v->stride, v->width, v->height, v->depth, _binary_build_font_retina_bin_start, 16, 32);
    else
        flcon_setup(&flcon, (void *)v->base, v->stride, v->width, v->height, v->depth, _binary_build_font_bin_start, 8, 16);
    sysop("dsb sy");
}

void flcon_hw_write(const void *buf, size_t n)
{
    if (!flcon.on || !is_boot_cpu())
        return;
    if (mmu_on_now()) {
        flcon.on = false; /* something mapped memory: the physical address may no longer be the right one to write */
        return;
    }
    flcon_write(&flcon, buf, n);
    sysop("dsb sy");
}

void flcon_hw_off(void)
{
    flcon.on = false;
    sysop("dsb sy");
}

bool flcon_hw_on(void)
{
    return flcon.on;
}
