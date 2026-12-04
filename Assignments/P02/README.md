# P02: Image Tool, Args and Image

## What it does
This program loads and saves image files while processing command-line arguments entered by the user. It validates input, applies a grayscale filter when requested, and can open the resulting image in the system's default image viewer

## How to build and run
```bash
cmake -S . -B build
cmake --build build
./build/imgtool images/Hulda.jpg out.png -g
```
## Example commands
```bash
./build/imgtool images/Hulda.jpg out.png -g
./build/imgtool images/Hulda.png out.png -b 20 --grayscale --rotate=90
./build/imgtool images/Hulda.png out.bmp -g
./build/imgtool images/Hulda.png out.png -b twenty    # error: not a number
./build/imgtool images/nope.png out.png               # error: file not found
```

## What I learned
I learned how to read and validate command-line inputs, load and save images, and handle errors safely using exceptions. I also learned how std::unique_ptr can manage memory automatically and how object-oriented design helps keep code organized and reusable. This project also gave me experience working with third-party libraries and separating different responsibilities into their own classes and files