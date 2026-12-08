/* Virtual memory parameters for loongarch64.
 *
 * Copyright (C) 2026 Free Software Foundation, Inc.
 *
 * Author: DonjuanPlatinum <donplat@barrensea.org>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.  */

#ifndef _MACH_LOONGARCH64_VM_PARAM_H_
#define _MACH_LOONGARCH64_VM_PARAM_H_

#include <mach/machine/vm_types.h>

/* byte size in bits */
#define BYTE_SIZE 8

#define VM_MIN_ADDRESS (0ULL)
/* LoongArch default use 16KiB pages and 3-level page tables.  */
#define VM_MAX_ADDRESS (1UL << 47)

#endif /* _MACH_LOONGARCH64_VM_PARAM_H_ */
