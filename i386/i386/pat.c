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

#include <i386/locore.h>
#include <i386/msr.h>
#include <i386/pat.h>
#include <kern/debug.h>
#include <stdint.h>
#include <string.h>

static boolean_t pat_support = 0;
#ifndef MACH_XEN
static uint64_t  boot_cpu_pat;
#endif

#define X86_PAT_NUMTYPES (X86_PAT_MAX + 1)
#define X86_PAT_UNSUPPORTED X86_PAT_NUMTYPES

/* This is the x86_memcache_type to PAT index mapping:
   Note that mappings might be altered during x86_pat_init ().
*/
static uint8_t x86_pat_mct2pi[X86_PAT_NUMTYPES] = {
  [X86_PAT_WB]  = 0,
  [X86_PAT_WT]  = 1,
  [X86_PAT_UCM] = 2,
  [X86_PAT_UC]  = 3,
  [X86_PAT_WC]  = X86_PAT_UNSUPPORTED,
  [X86_PAT_WP]  = X86_PAT_UNSUPPORTED
};

inline
static uint64_t
x86_pat_entry (const uint8_t index,
	       const x86_memcache_type mem_type)
{
  return (((uint64_t)mem_type) << (index * 8));
}

void
x86_pat_init (void)
{
  if (pat_support)
    return;

  if (CPU_HAS_FEATURE (CPU_FEATURE_PAT))
    {
      uint64_t pat;

#ifndef MACH_XEN
      pat = (x86_pat_entry(0, X86_PAT_WB)  |
	     x86_pat_entry(1, X86_PAT_WT)  |
	     x86_pat_entry(2, X86_PAT_UCM) |
	     x86_pat_entry(3, X86_PAT_UC)  |
	     x86_pat_entry(4, X86_PAT_WC)  |
	     x86_pat_entry(5, X86_PAT_WP)  |
	     x86_pat_entry(6, X86_PAT_UCM) |
	     x86_pat_entry(7, X86_PAT_UC));

      wrmsr (X86_PAT_MSR, pat);
      boot_cpu_pat = pat;

#else
      pat = rdmsr (X86_PAT_MSR);
#endif

      memset (x86_pat_mct2pi, X86_PAT_UNSUPPORTED, sizeof (x86_pat_mct2pi));

      for (int i = 7; i >= 0; i--)
	{
	  uint8_t memcache_type = ((pat >> (i * 8)) & 0x7);

	  if (memcache_type < X86_PAT_NUMTYPES)
	    x86_pat_mct2pi[memcache_type] = i;
	}

      /* We guarantee to support certain memory cache types. */
      if (x86_pat_mct2pi[X86_PAT_UC] == X86_PAT_UNSUPPORTED)
	panic ("PAT has missing cache types");

      pat_support = 1;
    }
}

#define INTEL_PWT_BIT     3
#define INTEL_PCD_BIT     4
#define INTEL_PTE_PAT_BIT 7

inline
static pt_mem_type_t
x86_pat_index_to_pte(uint8_t index)
{
  /* PWT and PCD are adjacent bits. */
  pt_mem_type_t mem_type = ((index & 0x3) << INTEL_PWT_BIT);

  if (index & 0x4)
    mem_type |= (1 << INTEL_PTE_PAT_BIT);

  return mem_type;
}

boolean_t
x86_pat_memtype_to_pte (const x86_memcache_type mem_type, pt_mem_type_t *pte)
{
  if (mem_type >= 0 && mem_type < X86_PAT_NUMTYPES
      && x86_pat_mct2pi[mem_type] != X86_PAT_UNSUPPORTED)
    {
      *pte = x86_pat_index_to_pte (x86_pat_mct2pi[mem_type]);
      return TRUE;
    }

  return FALSE;
}

void
x86_pat_copy_boot_cpu (void)
{
#ifndef MACH_XEN
  if (pat_support && CPU_HAS_FEATURE (CPU_FEATURE_PAT))
    {
      wrmsr (X86_PAT_MSR, boot_cpu_pat);
    }
#endif  
}

pt_mem_type_t
x86_pat_uncached (void)
{
  return x86_pat_index_to_pte (x86_pat_mct2pi[X86_PAT_UC]);
}
