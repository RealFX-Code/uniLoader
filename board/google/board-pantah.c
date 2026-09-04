/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2022, halal-beef <78730004+halal-beef@users.noreply.github.com>
 * Copyright (c) 2024, Ivaylo Ivanov <ivo.ivanov.ivanov1@gmail.com>
 */
#include <board.h>
#include <string.h>
#include <stdint.h>
#include <util.h>
#include <drivers/framework.h>
#include <lib/simplefb.h>
#include <lib/debug.h>

#define DECON_F_BASE		0x1C240000
#define HW_SW_TRIG_CONTROL	0x70

#define DPP_BASE			0x1C0B0000
#define DPP_FBADDR_REG		0x0040

#ifdef CONFIG_EARLYCON
#define UART_BASE			0x10A00000

/* UART Registers */
#define UTRSTAT_OFFSET		0x10  /* UART TX/RX Status Register */
#define UTXH_OFFSET			0x20  /* UART Transmit Buffer Register */

/* UART Flags */
#define UTRSTAT_TX_EMPTY	(1 << 1) /* Bit 1: Transmit buffer empty */
#define UTRSTAT_TX_DONE		(1 << 2) /* Bit 2: Transmitter empty */

void uart_putc(char c) {
    volatile uint32_t *utrstat = (volatile uint32_t *)(UART_BASE + UTRSTAT_OFFSET);
    volatile uint32_t *utxh    = (volatile uint32_t *)(UART_BASE + UTXH_OFFSET);

    while ((*utrstat & UTRSTAT_TX_DONE) == 0) {
        /* Wait until we're done transmitting */
    }

    *utxh = (uint32_t)(uint8_t)c;
}

void uart_puts(const char *s) {
    while (*s) {
        uart_putc(*s++);
    }
}
#endif /* CONFIG_EARLYCON */

// Early initialization
int pantah_init(void)
{
	/* Allow framebuffer to be written to */
	*(int*) (DECON_F_BASE + HW_SW_TRIG_CONTROL) = 0x1281;

	printk(KERN_INFO, "Framebuffer address: 0x%x\n", readl((volatile unsigned int *)(DPP_BASE + DPP_FBADDR_REG)));
	return 0;
}

static struct video_info pantah_fb = {
	.format = FB_FORMAT_ARGB8888,
	.width = 1440,
	.height = 3120,
	.stride = 4,
	.address = (void *)0xfac00000
};

static const struct device pantah_devices[] = {
	{ "simplefb", &pantah_fb, "fb" },
};

struct board_data board_ops = {
	.name = "google-pantah",
	.ops = {
		.early_init = pantah_init,
	},
	.devices = pantah_devices,
	.num_devices = ARRAY_SIZE(pantah_devices),
	.quirks = 0
};
