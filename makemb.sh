#!/bin/bash
echo Compiling and linking mb.c...
cl65 -c plot_mc_pixel.c
cl65 -c float.c
cl65 -O -D __HIMEM__=\$8000 -o mb.prg float.o plot_mc_pixel.o --cpu 6502 -t c64 mb.c
echo Done
