//=============================================================================
//
//	file : RealPolyZeroDef.h, project : RealPolyZero.vcproj, map : Polynom_v4.sln
//
//	Reinulf Zimmer , Meckenheim , 13 October 2003 -> version #1
//                                05 March   2026 -> version #2
//                                12 June    2026 -> version #3
//                                12 July    2026 -> version #4
//
//	function :
//  Finds the zeros of a real polynomial given in vector ZeroR, ZeroI.
//  This C++ function uses calculations of type float128 for scaling,
//  bounds and error calculations. All calculations for the iterations
//  are done using type float128.
//  Version #4 : Platformtoolset LLVM (clang-cl), C++23 standard, /std:c++23
//
//=============================================================================

#ifndef REAL_POLY_ZERO_DEF_H
#define REAL_POLY_ZERO_DEF_H

#ifdef __cplusplus23
	#error "C++23 features are not supported by this codebase. Please use C++20
	#include <stdfloat> // std lib's + stl components
#endif

#include <complex>
#include <valarray>
using namespace std;

// processor feature macros :
#define AVX2_NOT_ENABLED
#define AVX512_NOT_ENABLED

// compiler feature macros :
#define DEBUG_MODE

// type definitions :
typedef signed char           int8;
typedef signed short int      int16;
typedef signed int            int32;
typedef signed long int       int64;
typedef signed long long int  int128;

typedef unsigned char           uint8;
typedef unsigned short int      uint16;
typedef unsigned int            uint32;
typedef unsigned long int       uint64;
typedef unsigned long long int  uint128;

typedef float        float32;
typedef double       float64;
typedef long double  float128;

typedef complex<float32>   complex32;
typedef complex<float64>   complex64;
typedef complex<float128>  complex128;

typedef valarray<uint8>    valarrayu8;
typedef valarray<uint16>   valarrayu16;
typedef valarray<uint32>   valarrayu32;
typedef valarray<uint64>   valarrayu64;
typedef valarray<uint128>  valarrayu128;

typedef valarray<float32>   valarrayf32;
typedef valarray<float64>   valarrayf64;
typedef valarray<float128>  valarrayf128;

typedef valarray<complex<float32>>   valarrayc32;
typedef valarray<complex<float64>>   valarrayc64;
typedef valarray<complex<float128>>  valarrayc128;

#endif // REAL_POLY_ZERO_DEF_H
