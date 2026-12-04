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
./build/imgtool images/Hulda.png out.png -e -i
./build/imgtool images/Hulda.png out.png -b 20 --preset sketch -r 90
./build/imgtool images/kenzie_dax_ou_game.jpg out.jpg --preset relief
```

Presets also work with `-p`. Kernel flags: `-l`/`--blur`, `-n`/`--gaussian`, `-s`/`--sharpen`, `-e`/`--edgeDetect`, `-m`/`--emboss`.

## My preset: `relief`

grayscale -> gaussian -> emboss -> sharpen. The grayscale step removed all color from the image. Gaussian blur smoothed the image and reduced small details, while emboss created a raised texture effect. The sharpen filter then made the outlines and important features stand out more clearly.

## Design notes

- Kernel filters keep the border pixels unchanged to avoid accessing pixels outside the image.
- Extra credit features include Color::fromHSL, `Matrix<T>::map`, and a 5x5 Gaussian kernel implementation, each tested separately.

## Output of `--test`

```text
PASS Matrix rows
PASS Matrix cols
PASS Matrix at(1, 2)
PASS Matrix at(2, 0) throws
PASS Matrix wrong value count throws
PASS Matrix forEach doubles
PASS Color clamps in constructor
PASS Color + int clamps
PASS Color * 0.5
PASS Color fromHex
PASS Color fromHex bad input throws
PASS Color operator[] green
PASS sharpen sums to 1 (within 0.000000)
PASS edgeDetect sums to 0 (within 0.000000)
PASS 2x2 kernel throws
PASS nested pipeline name
PASS nested pipeline applies in order
PASS Matrix last element
PASS Matrix output
PASS Matrix row too big
PASS Matrix negative index
PASS Matrix wrong value count
PASS empty Matrix
PASS empty Matrix rows
PASS empty Matrix at
PASS Matrix<double> forEach (within 0.000000)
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
PASS identity sum (within 0.000000)
PASS boxBlur sum (within 0.000000)
PASS gaussianBlur sum (within 0.000000)
PASS sharpen sum (within 0.000000)
PASS edgeDetect sum (within 0.000000)
PASS emboss sum (within 0.000000)
PASS Kernel not square
PASS Kernel even size
PASS Kernel too small
PASS Kernel output
PASS 5x5 size
PASS 5x5 sum (within 0.000000)
PASS 5x5 center
PASS 5x5 border unchanged
PASS flipH
PASS flipV
PASS rotate 90
PASS rotate 180
PASS rotate 270
PASS rotate 90 changes shape
PASS invert
PASS grayscale
PASS sharpen on flat is unchanged
PASS edgeDetect flat center is black
PASS blur averages the center
PASS sharpen center
PASS nested name
PASS nested apply
PASS sketch name
PASS soft name
PASS relief name
PASS unknown preset
ALL PASS: 89 passed, 0 failed
```
