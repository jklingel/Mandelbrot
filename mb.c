// mb.c - Compute Mandelbrot numbers for the Commodore 64 / MOS 6502
// Written in ANSI C for cc65 compiler
// by Jan Klingel, 11/2026, v0.4

// Moving the bitmap under the BASIC ROM at $A000 (with __HIMEM__
// set to $8000) gives roughly 30 KB of uninterrupted RAM for the
// program. Otherwise the memset for the BITMAP_RAM will overwrite
// the machine code of mb.prg and the system will crash.

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "float.h"
#include "plot_mc_pixel.h"

#define ROW 160 /* Max y axis */
#define COL 200 /* Max x axis */
#define MAG 4   /* Magnitute */
#define MAX_ITER 10 /* Iterations */

/* Complex number structure */
struct complex {
  int32_t real; /* x-axis */
  int32_t imag; /* y-axis */
};

// Function prototypes
void complex_add(struct complex *a, struct complex *b);
void complex_mul(struct complex *a, struct complex *b);
int32_t complex_mag_sq(struct complex *z);
unsigned int mandelbrot(struct complex *c);

// Note that cc65 only allows struct to be handed over to
// functions by pointer, not by value!

/* Add two complex numbers */
void complex_add(struct complex *a, struct complex *b) {
  a->real = fixed_add(a->real, b->real);
  a->imag = fixed_add(a->imag, b->imag);
}

/* Multiply two complex numbers */
/*
void complex_mul(struct complex *a, struct complex *b) {
  int32_t ztemp = fixed_mul(a->imag, b->imag);
  a->real = fixed_mul(a->real, b->real);
  a->real = fixed_sub(a->real, ztemp);

  ztemp = fixed_mul(a->imag, b->real);
  a->imag = fixed_mul(a->real, b->imag);
  a->imag = fixed_add(a->imag, ztemp);
}
*/

void complex_mul(struct complex *a, struct complex *b) {
  int32_t new_real = fixed_sub(fixed_mul(a->real, b->real), fixed_mul(a->imag, b->imag));
  a->imag = fixed_add(fixed_mul(a->real, b->imag), fixed_mul(a->imag, b->real));
  a->real = new_real;
}

/* Compute magnitude squared */
int32_t complex_mag_sq(struct complex *z) {
  int32_t ztemp = fixed_mul(z->imag, z->imag);
  int32_t zret  = fixed_mul(z->real, z->real);
  zret = fixed_add(zret, ztemp);
  return(zret);
}

/* Mandelbrot iteration for one pixel */
unsigned int mandelbrot(struct complex *c) {
  struct complex z;
  unsigned int iter = 0;
  z.real = 0;
  z.imag = 0;

  while ((complex_mag_sq(&z) < MAG*65536) && (iter < MAX_ITER)) {
    complex_mul(&z, &z);
    complex_add(&z, c);
    iter++;
  }
  printf("%d ", iter);
  return(iter);
}

int main(void) {
  struct complex c;
  int32_t x_min = to_fixed_int("-2.0");
  int32_t x_max = to_fixed_int("1.0");
  int32_t y_min = to_fixed_int("-1.5");
  int32_t y_max = to_fixed_int("1.5");
  unsigned int col = COL - 1;
  unsigned int row = ROW - 1;
  int32_t x_maxminusmin = fixed_sub(x_max,x_min);
  int32_t y_maxminusmin = fixed_sub(y_max,y_min);

  // A greater span results in a more narrow shape, a smaller x_min
  // in a shape moving to the right, a larger x_max in a shape moving
  // to the left

  unsigned int x,y,iter;

#ifdef __C64__
  // Switch the C64 into multicolor bitmap mode
  init_multicolor_bitmap();
#endif

  for (y = 0; y < ROW; y++) {
    for (x = 0; x < COL; x++) {
      c.real = fixed_mul(x_maxminusmin, (int32_t) x*65536);
      c.real = fixed_div(c.real,(int32_t) (col)*65536);
      c.real = fixed_add(c.real,(int32_t) x_min);
      c.imag = fixed_mul(y_maxminusmin, (int32_t) y*65536);
      c.imag = fixed_div(c.imag,(int32_t) (row)*65536);
      c.imag = fixed_add(c.imag,(int32_t) y_min);
      iter = mandelbrot(&c);
      plot_mc_pixel(x,y,iter);
    }
  }

#ifdef __C64__
  /* Loop until key pressed */
  while(1) {
    /* 64 = 'No key pressed' */
    /* 0xC5 = keyboard matrix reg */
    if(*((char*) 0xC5) != 64)
      break;
  }
#else
  while(1) {}
#endif

#ifdef __C64__
  // Leave multicolor bitmap mode and go back to text mode
  exit_multicolor_bitmap();
#endif
  return(0);
}
