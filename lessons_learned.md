# Lessons Learned: Sundials v7+ with Conda on Windows

This document captures the specific technical challenges encountered and resolved while creating a minimal C++ example for Sundials (CVODE) on Windows using Conda.

## 1. Sundials v7.0+ API Breaking Changes

**Issue:** Code examples found online (pre-2024) failed to compile.
**Root Cause:** Sundials v7.0 removed legacy type aliases and introduced mandatory context management.
**Solution:**

- **Types:** Replaced `realtype` with `sunrealtype` and `indextype` with `sunindextype`.

- **Context:** Added `sundials/sundials_context.h`. You must now create a `SUNContext` object (`SUNContext_Create`) and pass it to all constructors (`N_VNew_Serial`, `CVodeCreate`, etc.).

## 2. Conda Directory Structure on Windows

**Issue:** CMake could not find `cvode.h` or `sundials_cvode.lib` even though the environment was active.
**Root Cause:** On Linux/macOS, Conda installs headers to `$PREFIX/include`. On Windows, it often uses `$PREFIX/Library/include` and `$PREFIX/Library/lib`.
**Solution:** Updated `CMakeLists.txt` to explicitly search the `Library/` subdirectories:

```cmake
find_path(SUNDIALS_INCLUDE_DIR PATHS "${CONDA_PREFIX}/Library/include" ...)
```

## 3\. The "Call Conda" Trap in Batch Scripts

**Issue:** The `build.cmd` script would exit immediately after running `conda create`.
**Root Cause:** On Windows, `conda` is a batch file. Calling a batch file from another batch file without the `call` command transfers control and never returns.
**Solution:** Always prefix conda commands with `call` inside scripts:

```cmd
call conda create -n ...
call conda activate ...
```
