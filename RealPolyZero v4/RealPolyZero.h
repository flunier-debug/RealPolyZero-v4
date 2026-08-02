//=============================================================================
//
//	file : RealPolyZero.h, project : RealPolyZero.vcproj, map : Polynom_v4.sln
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

//===========================================================================//
// Algorithm 493 of the ACM : "Zeros of a Real Polynomial"                   //
// M.A.Jenkins and J.F.Traub, 1975/01/10, CACM 18, 1, 12-15                  //
// ------------------------------------------------------------------------- //
// bool RealPolyZero(                                                        //
//     const vector<float128>& Poly, // coefs in order of decreasing powers  //
//     uint32& Deg, // degree of polynomial                                  //
//     vector<float128>& ZeroR, //      real part of poly zeros              //
//     vector<float128>& ZeroI) // imaginary part of poly zeros              //
//                                                                           //
// Finds the zeros of a real polynomial given in vector ZeroR, ZeroI.        //
// This C++ function uses calculations of type float128 for scaling,         //
// bounds and error calculations. All calculations for the iterations        //
// are done using type float128.                                             //
// Return value of RealPolyZero function : true  -> EXIT_SUCCESS,            //
//                                         false -> EXIT_FAILURE             //
//    output boolean parameter is true if the leading coefficient is zero    //
//    or if RealPolyZero has found fewer than degree zeros;                  //
//    in the latter case degree is reset to the number of zeros found.       //
//                                                                           //
//===========================================================================//

// recursive inclusion of header files :
#ifndef REAL_POLY_ZERO_H
#define REAL_POLY_ZERO_H

#include <vector> // std lib's + stl components

#ifndef REAL_POLY_ZERO_DEF_H
#include "RealPolyZeroDef.h" // user definitions
#endif

// function prototypes : definition in file > RealPolyZero.cpp <
bool RealPolyZero(
    const vector<float128>& Poly, // poly coefs in order of decreasing powers
    uint32& Degree, // degree of polynomial
    vector<float128>& ZeroR,  //      real part of poly zeros
    vector<float128>& ZeroI); // imaginary part of poly zeros

#endif // REAL_POLY_ZERO_H

