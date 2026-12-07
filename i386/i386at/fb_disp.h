/*
 * Copyright (c) 2026 Free Software Foundation
 *
 * Permission to use, copy, modify and distribute this software and its
 * documentation is hereby granted, provided that both the copyright
 * notice and this permission notice appear in all copies of the
 * software, derivative works or modified versions, and any portions
 * thereof, and that both notices appear in supporting documentation.
 *
 * FSF ALLOWS FREE USE OF THIS SOFTWARE IN ITS "AS IS"
 * CONDITION.  FSF DISCLAIMS ANY LIABILITY OF ANY KIND FOR
 * ANY DAMAGES WHATSOEVER RESULTING FROM THE USE OF THIS SOFTWARE.
 */

#ifndef	_FB_DISP_H_
#define	_FB_DISP_H_

#include <mach/boolean.h>
#include <stdint.h>

/* This module provides a display for a visual console using an RGB
   frame buffer of 24 or 32 bits per pixel. It only supports
   characters even though the framebuffer is pixel scale. The font is
   builtin and unconfigurable. The display only supports white
   characters agains a black background and so there is no interface
   to specify the colour properties. It is assumed that the bit size
   for each of the RGB components is the same.

   Character position is the index into a linear array. Position 0 is
   the top left corner of the display. In general, for a display of C
   columns and R rows, the position of character (x, y) is (x + y*C)
   and the buffer is of length C * R. This array, supplied as a memory
   buffer by the user, stores the value of each character
   displayed. Array elements can have the value 0 which indicates that
   no character is needed at that position. It supports scrolling by
   redrawing moved characters rather than requiring a read from the
   video memory.

   The maximum number of rows and columns is determined by the frame
   buffer size and the inbuilt font dimensions. It is possible to
   restrict the display to a reduced number of rows or columns.

   It is mandatory to call fb_disp_init() followed by
   fb_disp_set_dimensions() before writing to the frame buffer with
   the remainder of the interface. Only a single display is supported
   although it can be reinitialised with the same function sequence.

   Care needs to be taken to prevent the possibility of arithmetic
   overflow during the various internal calculations. To keep things
   simple, character coordinates are limited to UINT16_MAX. Each
   character position is of a fixed size given the inbuilt fixed font
   size and cursor height dimensions. This leads to the following
   maximum display resolutions which are higher than any expected and
   in any case attempting to support such resolutions with this
   software implementation would perform very poorly.
*/
#define FB_DISP_MAX_HRES 524288
#define FB_DISP_MAX_VRES 1048576

typedef	uint32_t fb_disp_pos_t;

/* Initialise the display with the frame buffer's virtual address and
   pixel dimensions. 'pitch' is the number of bytes per scanline which
   might be larger than (width * (bpp / 8)). Initialisation fails and
   returns FALSE if:

   1) bpp is neither 24 nor 32.
   2) width exceeds FB_DISP_MAX_HRES
   3) height exceeds FB_DISP_MAX_VRES
   4) pitch is smaller than is implied by width and bpp.
   5) the display is so small it has 0 character width or height.
   6) the calculated high frame buffer address is invalid.
*/
boolean_t
fb_disp_init (void *v_addr,
	      uint32_t pitch, uint32_t width, uint32_t height,
	      uint8_t bpp);

/* The maximum number of character columns and rows supported by the
   frame buffer pixel dimensions. */
uint32_t
fb_disp_max_cols (void);
uint32_t
fb_disp_max_rows (void);

/* Set the usable portion of the display. 'cols' must be less than
   fb_disp_max_cols() and 'rows' less than fb_disp_max_rows().
   'charsbuf' is the memory buffer used to store the character linear
   array and must be of a minimum size (cols * rows). */
boolean_t
fb_disp_set_dimensions (uint32_t cols, uint32_t rows, uint8_t *charsbuf);

/* Move 'count' display characters up or down. Normally used for
   scrolling but also permits creation of empty space within the
   displayed content. */
void
fb_disp_mvup (fb_disp_pos_t from, fb_disp_pos_t to, int count);
void
fb_disp_mvdown (fb_disp_pos_t from, fb_disp_pos_t to, int count);

/* Replace and draw the character at a given position. */
void
fb_disp_put (fb_disp_pos_t pos, char ch);

/* Mark the display positions as having no character value and redraw
   with empty space if necessary. */
void
fb_disp_clear (fb_disp_pos_t from, int count);

/* Clears the entire frame buffer. */
void
fb_disp_cls (void);

void
fb_disp_show_cursor (fb_disp_pos_t pos);
void
fb_disp_hide_cursor (fb_disp_pos_t pos);

#endif /* _FB_DISP_H_ */
