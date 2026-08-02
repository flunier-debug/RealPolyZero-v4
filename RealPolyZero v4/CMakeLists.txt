#==============================================================================
# CMakeLists.txt für RealPolyZero
#==============================================================================
# Projekt: RealPolyZero - ACM Algorithm 493
# Autor:   Reinulf Zimmer, Meckenheim
# Version: 4.0 (Juli 2026)
#==============================================================================

cmake_minimum_required(VERSION 3.20)

project(RealPolyZero
	VERSION 4.0.0
	DESCRIPTION "ACM Algorithm 493: Zeros of a Real Polynomial (Jenkins-Traub)"
	LANGUAGES CXX
)

#==============================================================================
# C++ Standard
#==============================================================================
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#==============================================================================
# Compiler-spezifische Einstellungen
#==============================================================================

if(MSVC OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
	# Microsoft Visual C++ oder LLVM/Clang
	message(STATUS "Compiler: MSVC/LLVM - Using 64-bit long double (float128)")

	add_compile_options(
		/W4                 # Warning Level 4
		/std:c++latest      # C++23 Standard
		/EHsc               # Exception Handling
		/permissive-        # Standards conformance mode
	)

	# Optimierungen für Release
	add_compile_options($<$<CONFIG:Release>:/O2>)
	add_compile_options($<$<CONFIG:Release>:/Oi>)

elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
	# GCC - Mit __float128 Unterstützung
	message(STATUS "Compiler: GCC - Using 128-bit quadruple precision (__float128)")

	add_compile_options(
		-Wall
		-Wextra
		-pedantic
		-std=c++23
		-march=native
	)

	# Optimierungen für Release
	add_compile_options($<$<CONFIG:Release>:-O3>)
	add_compile_options($<$<CONFIG:Release>:-ffast-math>)

	# QuadMath Bibliothek für __float128 linken
	link_libraries(quadmath)

endif()

#==============================================================================
# Include Directories
#==============================================================================
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

#==============================================================================
# Source Files
#==============================================================================

# Header Files
set(HEADER_FILES
	RealPolyZero.h
	RealPolyZeroDef.h
	pch.h
)

# Source Files - Library
set(SOURCE_FILES
	RealPolyZero.cpp
	pch.cpp
)

# Source Files - Test Program
set(TEST_SOURCE_FILES
	RealPolyZeroTest.cpp
)

#==============================================================================
# Build Targets
#==============================================================================

# Static Library
add_library(RealPolyZero_lib STATIC
	${HEADER_FILES}
	${SOURCE_FILES}
)

# Set library output name
set_target_properties(RealPolyZero_lib PROPERTIES
	OUTPUT_NAME "RealPolyZero"
	VERSION ${PROJECT_VERSION}
	SOVERSION ${PROJECT_VERSION_MAJOR}
)

# Precompiled Headers (optional, Performance-Boost)
if(MSVC)
	target_precompile_headers(RealPolyZero_lib PRIVATE pch.h)
endif()

# Test Executable
add_executable(RealPolyZeroTest
	${TEST_SOURCE_FILES}
)

# Link Test Executable mit Library
target_link_libraries(RealPolyZeroTest
	PRIVATE RealPolyZero_lib
)

#==============================================================================
# Installation (optional)
#==============================================================================

install(TARGETS RealPolyZero_lib RealPolyZeroTest
	LIBRARY DESTINATION lib
	ARCHIVE DESTINATION lib
	RUNTIME DESTINATION bin
)

install(FILES ${HEADER_FILES}
	DESTINATION include/RealPolyZero
)

#==============================================================================
# Compiler Information
#==============================================================================

message(STATUS "=======================================================")
message(STATUS "RealPolyZero Build Configuration")
message(STATUS "=======================================================")
message(STATUS "Project:         ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "C++ Standard:    C++${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler:        ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "Build Type:      ${CMAKE_BUILD_TYPE}")
message(STATUS "System:          ${CMAKE_SYSTEM_NAME} ${CMAKE_SYSTEM_PROCESSOR}")
message(STATUS "")

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
	message(STATUS "float128:        __float128 (113-bit mantissa, ~34 decimal digits)")
	message(STATUS "Performance:     Slow (10-100x, software emulation)")
	message(STATUS "Quadmath:        Required (link with -lquadmath)")
else()
	message(STATUS "float128:        long double (53-bit mantissa, ~15-16 decimal digits)")
	message(STATUS "Performance:     Fast (native hardware support)")
	message(STATUS "Warning:         NOT true 128-bit precision!")
endif()

message(STATUS "=======================================================")

#==============================================================================
# Build Instructions
#==============================================================================

# Windows (MSVC/LLVM):
# --------------------
# mkdir build && cd build
# cmake .. -G "Visual Studio 17 2022" -A x64
# cmake --build . --config Release
# .\Release\RealPolyZeroTest.exe

# Linux (GCC):
# ------------
# mkdir build && cd build
# cmake .. -DCMAKE_BUILD_TYPE=Release
# make -j$(nproc)
# ./RealPolyZeroTest

# Hinweise:
# ---------
# - MSVC/LLVM: float128 = long double = 64-bit (schnell, begrenzte Genauigkeit)
# - GCC:       float128 = __float128  = 128-bit (langsam, hohe Genauigkeit)
# - Für GCC: libquadmath-dev muss installiert sein (sudo apt install libquadmath0)
