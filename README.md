# options-pricer
A C++17 option pricer that compares the Black-Scholes closed-form solution with Monte Carlo simulation.

## Overview

## Models

### Black-Scholes

### Monte Carlo

## Results

## Variance Reduction

## Greeks

## Build & Run

Requires a C++17 compiler, CMake 3.16+ and Ninja.
Tested with g++ 16.1.0 (MSYS2 UCRT64) on Windows.

### Commands
```
cmake -S . -B build -G Ninja
cmake --build build
.\build\pricer.exe
```
### What each step does
1. **Configure** (`cmake -S . -B build -G Ninja`): CMake reads the CMakeLists.txt file and system environment(available compilers,libraries and headers). It writes the build files into build/, only need to run it again after moving the folder or changing settings
2. **Compile** (`cmake --build build`): CMake invokes Ninja which compiles each .cpp file with changes independently.
3. **Link** (same command): Once all the .cpp files are compiled, Ninja invokes the linker to gather all object files. It links the object files into pricer.exe

## Notes
1. Antithetic speed comparison table
Method	Build	Time (median)	Std error
Plain	Release (-O3)	85.3 ms	0.0147
Antithetic	Release (-O3)	49.2 ms	0.0104
Plain	Debug	180.5 ms	0.0147
Antithetic	Debug	102.8 ms	0.0104
Antithetic is about 1.7× faster.Overall, antithetic is about 3.5× more efficient. Efficiency means accuracy per second, measured as 1 / (SE² × time).The Release build is about 2.1× faster than Debug