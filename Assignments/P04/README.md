# P04: Image Tool, Part 3 (Templates, Color, and Kernels)

## Build

```bash
cmake -S . -B build
cmake --build build
./build/imgtool --test
```

## Example commands

```bash
./build/imgtool images/Hulda.png out.png --sharpen
./build/imgtool images/my_82_jeep.png out.jpg --sharpen --emboss
./build/imgtool images/Hulda.png out.png --edge -i
./build/imgtool images/Hulda.png out.png -b 20 --preset sketch -r 90
./build/imgtool images/kenzie_dax_ou_game.jpg out.jpg --preset relief
```

Kernel flags: `-l`/`--blur`, `-n`/`--gaussian`, `-s`/`--sharpen`, `-e`/`--edge`, `-m`/`--emboss`.

## My preset: `relief`

grayscale -> gaussian -> emboss -> sharpen. Grayscale removes color, the
Gaussian blur softens noise, emboss gives a raised look, and sharpen brings
the edges back.

## Design notes

- Kernel filters reuse the nearest edge pixel at the image border.
- Extra credit: `Color::fromHSL`, `Matrix<T>::map`, and a 5x5 Gaussian
  (`Kernel::gaussianBlur5`), each with tests.

## Output of `--test`

```text
PASS Matrix rows
PASS Matrix cols
PASS Matrix at
PASS Matrix output
PASS Matrix row too big
PASS Matrix negative index
PASS Matrix wrong value count
PASS empty Matrix
PASS empty Matrix rows
PASS empty Matrix at
PASS Matrix<double> forEach
PASS Matrix<Color> fill
PASS Matrix copy is equal
PASS Matrix copy is independent
PASS Matrix shape matters
PASS Matrix map changes type
PASS Color clamps both ends
PASS Color gray
PASS Color fromHex
PASS Color fromHex without #
PASS fromHex too short
PASS fromHex bad digit
PASS Color [0]
PASS Color [1]
PASS Color [2]
PASS Color [3]
PASS Color [-1]
PASS Color luminance
PASS white luminance
PASS Color + Color clamps
PASS Color - Color clamps
PASS Color + int
PASS Color + negative int
PASS Color * 0.5
PASS double * Color
PASS Color * negative
PASS Color ==
PASS Color !=
PASS Color output
PASS HSL red
PASS HSL green
PASS HSL gray
PASS identity sum
PASS boxBlur sum
PASS gaussianBlur sum
PASS sharpen sum
PASS edgeDetect sum
PASS emboss sum
PASS Kernel not square
PASS Kernel even size
PASS Kernel too small
PASS Kernel output
PASS 5x5 size
PASS 5x5 sum
PASS 5x5 center
PASS 5x5 corner
PASS flipH
PASS flipV
PASS rotate 90
PASS rotate 180
PASS rotate 270
PASS rotate 90 changes shape
PASS invert
PASS grayscale
PASS sharpen on flat is unchanged
PASS edgeDetect on flat is black
PASS blur spreads a dot
PASS sharpen center
PASS nested name
PASS nested apply
PASS sketch name
PASS soft name
PASS relief name
PASS unknown preset
ALL PASS: 74 passed, 0 failed
```
