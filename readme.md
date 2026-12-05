# Turtle Graphics

A turtle graphics language that allows users to create programs to move, turn,
and draw with a virtual turtle on a canvas. This project also explores SOLID
principles and Gang of Four design patterns.

## Build and test

GoogleTest is downloaded by CMake during configuration.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Run the interpreter

Build and run the Turtle Graphics CLI with an input file. By default, the SVG
is written to the `assets` folder beside the input file. For files in `tests/`,
that is `tests/assets/`:

Using the CLI11 framework argument parsing is addded. To run and build the program see examples below

```sh
cmake --build build --target turtle_interpreter
./build/turtle_interpreter tests/STAR
./build/turtle_interpreter tests/SPIRAL --distance
./build/turtle_interpreter tests/WHEEL --step
./build/turtle_interpreter tests/POLYGON --output POLYGON.svg
```

You can optionally provide an explicit SVG output path:

```sh
./build/turtle_interpreter tests/STAR output.svg
```

## Generate the class diagram
Install PlantUML and make its `plantuml` command available on `PATH`, then
configure the project and build the diagram target:

A script is provided in the scripts folder to generate the turtle.png corresponding to the turtle.puml.

```sh
./scripts/run.sh
```

The SVG is generated at `build/diagrams/turtle.svg` from `turtle.puml`.
PlantUML is optional, so the C++ build and tests remain available without it.

Exploration of SOLID principles, and Design Patterns from Gang of Four. 

## Class Diagram 
![Turtle Graphics UML](turtle.png)

## Examples
![Star](tests/assets/STAR.svg)
```text
N = 5
STAR N
REPEAT N [
    FORWARD 1
    TURN 720/N
]
```

![POLYGON](tests/assets/POLYGON.svg)
```text
N = 5
POLYGON N
REPEAT N [
    FORWARD 1
    TURN 360/N 
]
```
![Spiral](tests/assets/SPIRAL.svg)
```text
N = 50, A = 72, S = 0.90
SPIRAL N, A, S
REPEAT N [
    FORWARD 1
    TURN A
    RESIZE S
]
```

![Wheel](tests/assets/WHEEL.svg)
```text
N = 15
REPEAT N [
    FORWARD 1
    TURN 102
    FORWARD 0.41582338
    TURN 102
    FORWARD 1
    TURN 180
]
```

![Rossette](tests/assets/ROSSETTE.svg)
```
N = 20
R = 1
REPEAT N [
    FORWARD R
    TURN 90+180/N
    K = 1
    REPEAT 9 [
        L = 2*R*SIN(180*K/N)
        FORWARD L
        TURN 180
        FORWARD L
        TURN 180+180/N
        K = K+1
    ]
    FORWARD R
    TURN 180+360/N
]
```

## Resources 
https://www.cs.wustl.edu/~taoju/research/TurtlesforCADRevised.pdf