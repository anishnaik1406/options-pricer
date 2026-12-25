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

### Commands
```
cmake -S . -B build -G Ninja
cmake --build build
.\build\pricer.exe
```
### What each step does
1. **Configure** (`cmake -S . -B build -G Ninja`): Cmake reads the CMakeLists.txt file and system environment(available compilers,libraries and headers). 
2. **Compile** (`cmake --build build`): Cmake invokes Ninja which compiles each .cpp file with changes independently.
3. **Link** (same command): Once all the .cpp files are compiled, Ninja invokes the linker to gather all object files.
