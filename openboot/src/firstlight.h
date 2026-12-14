/* SPDX-License-Identifier: GPL-2.0-or-later */
/* SPDX-FileCopyrightText: 2026 OpenBoot contributors */
/* First light (OB_FIRSTLIGHT=1 builds only): the stop for a Mac that is not a supported device. Called in openboot_main right after heapblock_init,
 * before anything starts hardware (memory controller, MMU, interrupts, other cores, watchdog, USB, display co-processor, SMC, storage). On a supported
 * device it prints one line, stops the screen console and returns. Otherwise it prints what this boot saw (exception level, SPTM, GXF, CPU ids, the
 * layout, the device analysis) and never returns: the Mac waits until its owner holds the power button. */
#ifndef FIRSTLIGHT_H
#define FIRSTLIGHT_H

void firstlight_gate(void);

#endif
