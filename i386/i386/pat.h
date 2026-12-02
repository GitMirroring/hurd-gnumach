/*
 * Copyright (C) 2026 Free Software Foundation, Inc.
 *
 * Permission to use, copy, modify and distribute this software and its
 * documentation is hereby granted, provided that both the copyright
 * notice and this permission notice appear in all copies of the
 * software, derivative works or modified versions, and any portions
 * thereof, and that both notices appear in supporting documentation.
 *
 * THE FREE SOFTWARE FOUNDATION ALLOWS FREE USE OF THIS SOFTWARE IN ITS "AS IS"
 * CONDITION.  THE FREE SOFTWARE FOUNDATION DISCLAIMS ANY LIABILITY OF ANY KIND
 * FOR ANY DAMAGES WHATSOEVER RESULTING FROM THE USE OF THIS SOFTWARE.
 */

#ifndef _I386_PAT_H
#define _I386_PAT_H

#include <vm/pmap.h>

/* The Page Attribute Table (PAT) allows a 'memory type' (for example
   Write Combining) to be associated with each page table entry
   (PTE). The PAT itself is an 8 element table with each entry
   containing one of the required memory types. The PTE stores the
   index into this table, that contains the memory type required by
   that page. An index is therefore a 3 bit value which is encoded in
   the PTE thus:

   Bit 0: Page Write Though (PWT pte bit 3)
   Bit 1: Page Cache Disable (PCD pte bit 4)
   Bit 2: Page Attribute Table (bit 7 for pte and bit 12 for page dir)

   To support processors which pre-date the PAT, those indexes that
   are encoded using only PWT and PCD are used for memory types
   appropriate to the original meaning for PWT and PCD. This is the
   processor default and maintained here in this code:

   PAT0 WB  (Write Back)
   PAT1 WT  (Write Through)
   PAT2 UCM (Uncached - memory type can be overridden by MTRR)
   PAT3 UC  (Uncached)

   This module interface is usable with or without the PAT hardware
   support. The following memory types are always supported:
   X86_PAT_UC, X86_PAT_WT, X86_PAT_WB and X86_PAT_UCM. The remaining
   types are conditional on the PAT hardware and code needs to
   consider that those types might not be supported.
*/

#define X86_PAT_MSR (0x277)

/* The values for these enumerations match the INTEL values which are
   stored in the page attribute table entries. This is a convenience
   for implementation and should not be relied on.
*/
typedef enum
  {
    X86_PAT_UC  = 0,
    X86_PAT_WC  = 1,
    X86_PAT_WT  = 4,
    X86_PAT_WP  = 5,
    X86_PAT_WB  = 6,
    X86_PAT_UCM = 7,

    X86_PAT_MAX = 7
  } x86_memcache_type;

void
x86_pat_init (void);

/* Return the index into the PAT that should be used for the given
   memory cache type. Returns FALSE in the case where the system
   cannot support mem_type. */
boolean_t
x86_pat_memtype_to_pte (const x86_memcache_type mem_type, pt_mem_type_t *pte);

/* The PAT configuration needs to be the same across all CPUs.
   Copy the configuration of the boot CPU into the current one.
*/
void
x86_pat_copy_boot_cpu (void);

/* The type X86_PAT_UC is always supported. */
pt_mem_type_t
x86_pat_uncached (void);

#endif /* _I386_PAT_H */
