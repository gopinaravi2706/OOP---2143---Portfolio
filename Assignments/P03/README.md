# P03: Image Tool, Filter Pipeline

## What it does
This program applies a series of image filters to an image. Users can combine filters such as grayscale, brighten, blur, flip, rotate, and invert, and the filters are processed in the order specified by the user.

## How it works
The program uses object-oriented programming concepts such as inheritance and polymorphism. Each filter is implemented as a separate class derived from the abstract Filter base class, and a pipeline applies the selected filters sequentially to the image.

## How to build and run
```bash
cmake -S . -B build
cmake --build build
./build/imgtool images/Hulda.png out.png -g
```

## Example commands
```bash
./build/imgtool images/Hulda.png o1.png -b=50 -i          # brighten, then invert
./build/imgtool images/Hulda.png o2.png -i -b=50          # invert, then brighten
./build/imgtool images/Hulda.png o3.png -r 90 -g          # rotate, then grayscale
./build/imgtool images/Hulda.png o4.png -h -v -i          # flip both ways, then negative
./build/imgtool images/Hulda.png o5.png -r 90 -g -b=-30 -i --open
```

## What I learned
This project helped me understand inheritance, abstract classes, virtual functions, and runtime polymorphism. I also learned how to use std::unique_ptr for memory management and implement the Strategy and Factory design patterns.