# Mandelbrot
Mandelbrot in C on the C64, using the cc65 compiler. This is more a proof-of-concept and a good exercise for rainy days than production code, as the software on the Commodore 64 is quite slow.

The code can be tested on the X86 platform using GCC as a compiler, before the executable (mb.prg) gets transferred over to the Commodore 64. To compile there, use

$ gcc -c float.c<p>
$ gcc -c plot_mc_pixel.c<p>
$ gcc float.o plot_mc_pixel.o mb.c -o mb<p>
$ ./mb

For more details, see https://janklingel.de/2026/12/01/mandelbrot-in-c-on-the-c64/

For an explanation on how the float library for the cc65 compiler works, see https://janklingel.de/2026/11/22/a-simple-c-float-library-for-cc65/
