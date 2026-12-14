// SPDX-License-Identifier: GPL-2.0-or-later
// SPDX-FileCopyrightText: 2026 OpenBoot contributors
/* firstlight.h. Reads system registers, the ADT and the layout; writes nothing but the console. */
#include "firstlight.h"
#include "adt.h"
#include "arm_cpu_regs.h"
#include "devanalyze.h"
#include "devident.h"
#include "flcon.h"
#include "ob_layout.h"
#include "string.h"
#include "utils.h"
#include "xnuboot.h"

extern const char *const openboot_version;

static struct da_report fl_rep; /* about 16 KiB: bss, not the stack */
static char fl_text[8192];

static const char *tier_name(u32 tier)
{
    return tier == DEVTABLE_TIER_SUPPORTED ? "supported" : tier == DEVTABLE_TIER_EXPERIMENTAL ? "experimental" : "unknown";
}

/* The analyser's report, one console line at a time, without the red rows (blocks with no driver: many, and not needed for this stage). */
static void print_analysis(const struct dev_identity *id)
{
    int rc = da_analyze(adt, cur_boot_args.devtree_size, &fl_rep);
    if (rc != DA_OK) {
        printf("first-light: device analysis failed (%d)\n", rc);
        return;
    }
    da_format_report(&fl_rep, fl_text, sizeof(fl_text));
    for (char *p = fl_text; *p;) {
        char *e = p;
        while (*e && *e != '\n')
            e++;
        bool skip = (p[0] == 'R' && p[1] == ' ') || (id->entry && strncmp(p, "DEVICE UNKNOWN", 14) == 0);
        if (!skip)
            printf("analysis: %.*s\n", (int)(e - p), p);
        p = *e ? e + 1 : e;
    }
}

void firstlight_gate(void)
{
    const struct dev_identity *id = devident();
    char quirks[160];

    if (id->tier == DEVTABLE_TIER_SUPPORTED) {
        printf("first-light: %s is a supported device: the boot continues; the screen console stops here\n", id->entry->name);
        flcon_hw_off();
        return;
    }

    u64 aidr = mrs(SYS_AIDR_EL1);
    devident_quirks_line(id, quirks, sizeof(quirks));
    printf("\nfirst-light: report (OpenBoot %s)\n", openboot_version);
    printf("first-light: device %s, tier %s, chip-id 0x%x board-id 0x%x, %s\n", id->entry ? id->entry->name : "none (no descriptor)",
           tier_name(id->tier), chip_id, board_id, quirks);
    printf("first-light: EL%lu, SPTM boot %s\n", (mrs(CurrentEL) >> 2) & 3, sptm_boot ? "yes" : "no");
    printf("first-light: MIDR 0x%lx MPIDR 0x%lx AIDR 0x%lx, supports_gxf %d\n", mrs(MIDR_EL1), mrs(MPIDR_EL1), aidr, supports_gxf());
    printf("first-light: layout lifeline 0x%lx debug 0x%lx firmware 0x%lx DRAM 0x%lx..0x%lx\n", ob_layout.lifeline_log_base, ob_layout.dbg_base,
           ob_layout.fd_base, ob_layout.dram_base, ob_layout.dram_end);
    print_analysis(id);
    printf("first-light: done. Nothing else was started on this Mac.\n");
    printf("first-light: take a photo of this screen, then hold the power button until the Mac turns off.\n");
    flcon_hw_off();
    while (1)
        sysop("wfe");
}
