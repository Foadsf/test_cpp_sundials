# Minimal Sundials C++ Example (Conda + CMake)

This project demonstrates the simplest possible way to use the **Sundials** library (specifically CVODE) in C++ on Windows, managed by **Conda**.

## Prerequisites

1. **Miniconda** or Anaconda installed.
2. **Visual Studio C++ Build Tools** installed.

## How to Run

Simply run the included batch script. It handles everything (environment creation, configuration, compilation, and execution).

```cmd
build.cmd
```

## What the script does

1.  Checks for a Conda environment named `sundials-test`.
2.  Creates it if missing (installing `sundials` and `cmake` from `conda-forge`).
3.  Activates the environment.
4.  Initializes the Visual Studio MSVC compiler.
5.  Builds the project using CMake.
6.  Copies necessary DLLs (like `sundials_cvode.dll`) to the output folder.
7.  Runs the ODE solver.

## The Code

The `main.cpp` solves a trivial Ordinary Differential Equation:
$$\frac{dy}{dt} = -0.5y, \quad y(0) = 1$$

It uses:

- **CVODE**: The ODE integrator.
- **NVector_Serial**: The serial vector implementation.
- **SunMatrix_Dense**: Dense matrix for the linear solver.
