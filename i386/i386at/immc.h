/* Declarations for the immediate console.

   Copyright (C) 2015 Free Software Foundation, Inc.

   This file is part of the GNU Mach.

   The GNU Mach is free software; you can redistribute it and/or
   modify it under the terms of the GNU General Public License as
   published by the Free Software Foundation; either version 2, or (at
   your option) any later version.

   The GNU Mach is distributed in the hope that it will be useful, but
   WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with the GNU Mach.  If not, see <http://www.gnu.org/licenses/>.  */

#ifndef	_IMMC_H_
#define	_IMMC_H_

#if	ENABLE_IMMEDIATE_CONSOLE

#include <stdint.h>

void immc_enable (const void *mbi, const uint32_t magic);
void immc_disable (void);
void immc_pmap_configure (void);

#endif /* ENABLE_IMMEDIATE_CONSOLE */

#endif	/* _IMMC_H_ */
