/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2022, David Wronek <w.david0@protonmail.com>
 * Copyright (c) 2024, Ivaylo Ivanov <ivo.ivanov.ivanov1@gmail.com>
 * Copyright (c) 2026, faveoled <faveoled@yandex.com>
 * Copyright (c) 2026, Leah <leah@realfx.rocks>
 */

#include <board.h>
#include <util.h>
#include <drivers/framework.h>
#include <lib/simplefb.h>

#define DECON_F_BASE		0x19030000
#define HW_SW_TRIG_CONTROL	0x70

#define RAM_BASE			0x80000000
#define PMU_BASE			0x15860000
#define PMU_INFORM3			0x080C

// Early initialization
int beyond2lte_init(void)
{
	/* Allow framebuffer to be written to */
	*(int*) (DECON_F_BASE + HW_SW_TRIG_CONTROL) = 0x1281;

	// *(volatile unsigned int*) (RAM_BASE					) = 0x66262564;
	// *(volatile unsigned int*) (PMU_BASE + PMU_INFORM3	) = 0x00000074;
	// // To trigger reset
	// *(volatile unsigned int*) (PMU_BASE + 0x3A00		) = 0x00000002;

	return 0;
}

static struct video_info beyond2lte_fb = {
	.format = FB_FORMAT_ARGB8888,
	.width = 1440,
	.height = 3040,
	.stride = 4,
	.address = (void *)0xca000000
};

static const struct device beyond2lte_devices[] = {
	{ "simplefb", &beyond2lte_fb, "fb" },
};

struct board_data board_ops = {
	.name = "samsung-beyond2lte",
	.ops = {
		.early_init = beyond2lte_init,
	},
	.devices = beyond2lte_devices,
	.num_devices = ARRAY_SIZE(beyond2lte_devices),
	.quirks = 0
};
