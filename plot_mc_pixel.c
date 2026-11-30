// plot_mc_pixel - Library for enabling the multicolor bitmap
// mode on the C64, leaving this mode, and putting a pixel on
// the screen.

// Jan Klingel, 11/2026, v0.2
// With some heavy lifting done by Google Gemini

#include <stdint.h>
#include <string.h>
#include "plot_mc_pixel.h"

/* Map input values (1-10) to C64 VIC-II color indices (0-15) */
extern const uint8_t VALUE_TO_C64_COLOR[11] = {
    0,  /* 0: Unused (Black) */
    1,  /* 1 -> White */
    2,  /* 2 -> Red */
    3,  /* 3 -> Cyan */
    4,  /* 4 -> Purple */
    5,  /* 5 -> Green */
    6,  /* 6 -> Blue */
    7,  /* 7 -> Yellow */
    8,  /* 8 -> Orange */
    10, /* 9 -> Light Red */
    13  /* 10 -> Light Green */
};

/* Precomputed bitmasks for the 4 double-wide pixels in a byte */
extern const uint8_t PIXEL_MASK[4]  = { 0x3F, 0xCF, 0xF3, 0xFC };
extern const uint8_t PIXEL_SHIFT[4] = { 6, 4, 2, 0 };

/* Initialize VIC-II for Multicolor Bitmap Mode (160x200) */
void init_multicolor_bitmap(void) {
    BG_COL     = 0;    /* Global background color (00) = Black */
    BORDER_COL = 0;

    /* Clear bitmap, screen RAM, and color RAM */
    memset(BITMAP_RAM, 0x00, 8000);
    memset(SCREEN_RAM, 0x00, 1000);
    memset(COLOR_RAM,  0x00, 1000);

    /* Switch VIC-II to Bank 2 ($8000-$BFFF): clear lower 2 bits, set to 01 */
    CIA2_PRA = (CIA2_PRA & 0xFC) | 0x01;

    VIC_CTRL1  |= 0x20; /* Set BMM (Bit 5): Enable Bitmap Mode */
    VIC_CTRL2  |= 0x10; /* Set MCM (Bit 4): Enable Multicolor Mode */

    /* Inside Bank 2: Screen offset +$0400 (bits 7-4 = 1), Bitmap offset +$2000 (bit 3 = 1) */
    VIC_MEMPTR = 0x18;
}

/*
 * Plots a multicolor pixel at (x, y) where x = 0..159, y = 0..199
 * val: unsigned integer from 1 to 10
 */
void plot_mc_pixel(uint8_t x, uint8_t y, uint8_t val) {
    uint8_t col_cell, row_cell;
    uint16_t cell_idx, bmp_offset;
    uint8_t c64_color, bit_pair;
    uint8_t scr_byte, col_byte;
    uint8_t c01, c10, c11;
    uint8_t sub_x;

    /* Bounds check */
    if (x >= 160 || y >= 200 || val < 1 || val > 10) {
        return;
    }

    c64_color = VALUE_TO_C64_COLOR[val];

    /* Calculate 8x8 character cell coordinates */
    col_cell = x >> 2;              /* x / 4 (4 multicolor pixels per 8-bit cell) */
    row_cell = y >> 3;              /* y / 8 (8 rows per cell) */
    cell_idx = (row_cell * 40) + col_cell;

    /* Read existing colors assigned to this 8x8 cell */
    scr_byte = SCREEN_RAM[cell_idx];
    col_byte = COLOR_RAM[cell_idx] & 0x0F;

    c01 = (scr_byte >> 4) & 0x0F;   /* Bit-pair 01: Upper nibble of Screen RAM */
    c10 = scr_byte & 0x0F;          /* Bit-pair 10: Lower nibble of Screen RAM */
    c11 = col_byte;                 /* Bit-pair 11: Lower nibble of Color RAM */

    /* Match color to an existing slot in this cell, or allocate an empty slot */
    if (c64_color == BG_COL) {
        bit_pair = 0;
    } else if (c01 == c64_color) {
        bit_pair = 1;
    } else if (c10 == c64_color) {
        bit_pair = 2;
    } else if (c11 == c64_color) {
        bit_pair = 3;
    } else if (c01 == 0) {
        SCREEN_RAM[cell_idx] = (c64_color << 4) | c10;
        bit_pair = 1;
    } else if (c10 == 0) {
        SCREEN_RAM[cell_idx] = (c01 << 4) | c64_color;
        bit_pair = 2;
    } else if (c11 == 0) {
        COLOR_RAM[cell_idx] = c64_color;
        bit_pair = 3;
    } else {
        /* Attribute clash: cell already has 3 non-background colors; overwrite slot 11 */
        COLOR_RAM[cell_idx] = c64_color;
        bit_pair = 3;
    }

    /* Calculate exact byte in Bitmap RAM: (row * 320) + (col * 8) + (y & 7) */
    bmp_offset = (row_cell * 320) + ((uint16_t)col_cell << 3) + (y & 7);
    sub_x = x & 3; /* Pixel position within the byte (0..3) */

    /* Clear old 2-bit pixel and OR in the new 2-bit color index */
    BITMAP_RAM[bmp_offset] = (BITMAP_RAM[bmp_offset] & PIXEL_MASK[sub_x]) | (bit_pair << PIXEL_SHIFT[sub_x]);
}

void exit_multicolor_bitmap(void) {
  CIA2_PRA   = (CIA2_PRA & 0xFC) | 0x03; /* Restore VIC-II to Bank 0 ($0000-$3FFF) */
  VIC_CTRL1  &= ~0x20;
  VIC_CTRL2  &= ~0x10;
  VIC_MEMPTR = 0x15;
  BG_COL     = 6;
  BORDER_COL = 14;
}

