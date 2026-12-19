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

```
cmake -S . -B build -G Ninja
cmake --build build
./build/pricer
```