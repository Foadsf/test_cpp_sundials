cmake_minimum_required(VERSION 3.20)
project(test_sundials LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)

# --- Conda Environment Detection ---
if(DEFINED ENV{CONDA_PREFIX})
    set(CONDA_PREFIX "$ENV{CONDA_PREFIX}")
    # Normalize paths to forward slashes
    string(REPLACE "\\" "/" CONDA_PREFIX "${CONDA_PREFIX}")
else()
    message(FATAL_ERROR "CONDA_PREFIX not set. Please run build.cmd to set up the environment.")
endif()

message(STATUS "Using Conda environment at: ${CONDA_PREFIX}")

# --- Find Sundials (Windows Conda Structure) ---
# Conda on Windows puts headers in %CONDA_PREFIX%/Library/include
find_path(SUNDIALS_INCLUDE_DIR
    NAMES cvode/cvode.h
    PATHS
        "${CONDA_PREFIX}/Library/include"
        "${CONDA_PREFIX}/include"
    NO_DEFAULT_PATH
)

find_library(SUNDIALS_CVODE_LIB
    NAMES sundials_cvode
    PATHS
        "${CONDA_PREFIX}/Library/lib"
        "${CONDA_PREFIX}/lib"
    NO_DEFAULT_PATH
)

find_library(SUNDIALS_NVEC_LIB
    NAMES sundials_nvecserial
    PATHS
        "${CONDA_PREFIX}/Library/lib"
        "${CONDA_PREFIX}/lib"
    NO_DEFAULT_PATH
)

# Sundials 7 often includes a core library
find_library(SUNDIALS_CORE_LIB
    NAMES sundials_core
    PATHS
        "${CONDA_PREFIX}/Library/lib"
        "${CONDA_PREFIX}/lib"
    NO_DEFAULT_PATH
)

if(NOT SUNDIALS_INCLUDE_DIR OR NOT SUNDIALS_CVODE_LIB)
    message(FATAL_ERROR "Sundials libraries not found. Checked ${CONDA_PREFIX}/Library/lib")
endif()

message(STATUS "Found Sundials Include: ${SUNDIALS_INCLUDE_DIR}")
message(STATUS "Found CVODE Lib: ${SUNDIALS_CVODE_LIB}")

# --- Build Executable ---
add_executable(test_sundials main.cpp)

target_include_directories(test_sundials PRIVATE ${SUNDIALS_INCLUDE_DIR})

set(SUNDIALS_LIBS ${SUNDIALS_CVODE_LIB} ${SUNDIALS_NVEC_LIB})
if(SUNDIALS_CORE_LIB)
    list(APPEND SUNDIALS_LIBS ${SUNDIALS_CORE_LIB})
endif()

target_link_libraries(test_sundials PRIVATE ${SUNDIALS_LIBS})

# --- Post-Build: Copy DLLs ---
# Copy sundials DLLs from Conda/Library/bin to the exe folder so it runs
file(GLOB SUNDIALS_DLLS 
    "${CONDA_PREFIX}/Library/bin/sundials*.dll"
    "${CONDA_PREFIX}/bin/sundials*.dll"
)

if(SUNDIALS_DLLS)
    add_custom_command(TARGET test_sundials POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${SUNDIALS_DLLS}
            $<TARGET_FILE_DIR:test_sundials>
        COMMENT "Copying Sundials DLLs to output directory..."
    )
else()
    message(WARNING "Could not find Sundials DLLs to copy. Application might fail to start.")
endif()