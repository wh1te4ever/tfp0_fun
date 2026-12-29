#!/bin/zsh

rm mbufKernelRW;

xcrun -sdk macosx clang\
    -arch arm64 \
    -Weverything main.c kextrw.c offsets.c kutils.c translation.c\
    -w -O0 \
    -o mbufKernelRW -framework \
    IOKit -framework \
    IOSurface -framework \
    Foundation -framework \
    CoreFoundation -lcompression -O0

ldid -S./ents.plist ./mbufKernelRW;