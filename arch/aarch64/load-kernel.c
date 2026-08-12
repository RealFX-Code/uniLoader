// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2022, Ivaylo Ivanov <ivo.ivanov.ivanov1@gmail.com>
 * Copyright (c) 2026, Igor Belwon <igor.belwon@mentallysanemainliners.org>
 */

#include <main/boot.h>
#include <string.h>

#define RAM_BASE			0x80000000
#define PMU_BASE			0x15860000
#define PMU_INFORM3			0x080C


void arch_load_kernel(void* kernel, void* dt, void* ramdisk)
{
	memcpy((void*)CONFIG_PAYLOAD_ENTRY, kernel, (unsigned long) &kernel_size);

// BEGIN UPLOAD MODE TRIGGER
	*(volatile unsigned int*) (RAM_BASE					) = 0x66262564;
	*(volatile unsigned int*) (PMU_BASE + PMU_INFORM3	) = 0x00000074;
	// To trigger sw reset
	*(volatile unsigned int*) (PMU_BASE + 0x3A00		) = 0x00000002;
// END UPLOAD MODE TRIGGER

#ifndef CONFIG_RAMDISK_NO_COPY
	__optimized_memcpy((void*)CONFIG_RAMDISK_ENTRY, ramdisk, (unsigned long) &ramdisk_size);
#endif
	load_kernel_and_jump(dt, 0, 0, 0, (void*)CONFIG_PAYLOAD_ENTRY);
}
