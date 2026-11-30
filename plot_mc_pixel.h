// plot_mc_pixel.h - Header file for the plot_mc_pixel.o library

// Jan Klingel, 11/2026, version 0.2

// Function declarations
void init_multicolor_bitmap(void);
void plot_mc_pixel(uint8_t x, uint8_t y, uint8_t val);
void exit_multicolor_bitmap(void);

// C64 Memory Map & VIC-II Registers
#define VIC_CTRL1   (*(volatile uint8_t*)0xD011)
#define VIC_CTRL2   (*(volatile uint8_t*)0xD016)
#define VIC_MEMPTR  (*(volatile uint8_t*)0xD018)
#define BORDER_COL  (*(volatile uint8_t*)0xD020)
#define BG_COL      (*(volatile uint8_t*)0xD021)

// CIA2 Port A controls which 16KB bank the VIC-II sees
#define CIA2_PRA    (*(volatile uint8_t*)0xDD00)

// Bank 2 ($8000-$BFFF): Screen at $8400, Bitmap at $A000
#define SCREEN_RAM  ((uint8_t*)0x8400)
#define BITMAP_RAM  ((uint8_t*)0xA000)
#define COLOR_RAM   ((uint8_t*)0xD800)
