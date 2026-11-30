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

To run the turtle graphics interpreter with a command file (e.g. `sample.txt`):

```sh
build/Debug/turtle_interpreter sample.txt
```
On Linux/macOS:
```sh
./build/turtle_interpreter sample.txt
```

## Generate the class diagram

Install PlantUML and make its `plantuml` command available on `PATH`, then
configure the project and build the diagram target:

```sh
cmake -S . -B build
cmake --build build --target class_diagram
```

The SVG is generated at `build/diagrams/turtle.svg` from `turtle.puml`.
PlantUML is optional, so the C++ build and tests remain available without it.

Exploration of SOLID principles, and Design Patterns from Gang of Four. 

## Class Diagram 
![Turtle Graphics UML](turtle.png)

## Examples
![Star](tests/STAR.svg)
```text
N = 5
STAR N
REPEAT N [
    FORWARD 1
    TURN 720/N
]
```

![POLYGON](tests/POLYGON.svg)
```text
N = 5
POLYGON N
REPEAT N [
    FORWARD 1
    TURN 360/N 
]
```
![Spiral](tests/SPIRAL.svg)
```text
N = 50, A = 72, S = 0.90
SPIRAL N, A, S
REPEAT N [
    FORWARD 1
    TURN A
    RESIZE S
]
```

![Wheel](tests/WHEEL.svg)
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

![Rossette](tests/ROSSETTE.svg)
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
