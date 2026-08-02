//=============================================================================
//
//	file : RealPolyZeroTest.cpp, project : RealPolyZero.vcproj, map : Polynom_v4.sln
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

#include "pch.h" // Microsoft lib's

#include <cmath> // std lib's + stl components
#include <cwchar>

#include <complex>
#include <initializer_list>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

#include "RealPolyZero.h" // user declarations

enum class NumberField { Real, Complex }; // flag for real or complex zeros

// function prototypes : definition in file > RealPolyZeroTest.cpp <
static void CheckPoly(
    const vector<complex128>& Zero, // combined real + imag part of zeros
    const size_t Deg, // degree of polynomial
    vector<complex128>& Polyc); // coefs in order of decreasing powers

static void DisplayVector(
    const NumberField, // flag for real or complex zeros
    const wstring Header, // displayed header string
    const size_t IndexStart,  // start index of displayed coefs
    size_t IndexStop, //  stop index of displayed coefs
    const vector<complex128>& Vec); // display vector of complex zeros

//===========================================================================//
int main(void)
//===========================================================================//
{
    // call of RealPolyZero function ------------------------------------------
    wcout << L">>> TestProgram for RealPolyZero function : <<<\n";

    while (true) // -----------------------------------------------------------
    {
    const uint32 ExampleMax = 10; // flag for max example
    uint32 Example = 0; // flag of example #1 to ExampleMax

    wcout << L"\nChoose polynomial # :\n"
          << L"Example #1  => degree  2\n"
          << L"Example #2  => degree  2\n"
          << L"Example #3  => degree  3\n"
          << L"Example #4  => degree  4\n"
          << L"Example #5  => degree  4\n"
          << L"Example #6  => degree  5\n"
          << L"Example #7  => degree  6\n"
          << L"Example #8  => degree  8\n"
          << L"Example #9  => degree  8\n"
          << L"Example #10 => degree 10\n"
          << L"choose Example = ";
    wcin >> Example; wcout << endl;

    // exit if no correct example number is chosen   
    if (Example <= 0 || Example > ExampleMax) { exit(false); }

    // poly coefs in order of decreasing powers
    vector<float128> Poly; // polynomial, real coefficients 
    uint32 Deg = 0; // degree of poly
    initializer_list<float128> PolyList; // poly coefs

    // load poly coefs and fill vector Poly with initializer list
    switch (Example)
    {
    case 1: // 2 single real poles
        Deg = 2; Poly.resize(Deg + 1);
        PolyList = { 1.0L, -1.0L, -6.0L };
        Poly = PolyList;
        break;
    case 2: // 1 conjugate complex pole pair
        Deg = 2; Poly.resize(Deg + 1);
        PolyList = { 1.0L, 0.0L, 1.0L };
        Poly = PolyList;
        break;
    case 3: // 1 real pole + 1 complex pole pair
        Deg = 3; Poly.resize(Deg + 1);
        PolyList = { 1.0L, 1.0L, -1.0L, -1.0L };
        Poly = PolyList;
        break;
    case 4: // 1 real pole pair + 2 single real poles
        Deg = 4; Poly.resize(Deg + 1);
        PolyList = { 1.0L, 9.0L, 27.0L, 31.0L, 12.0L };
        Poly = PolyList;
        break;
    case 5: // 1 real triple pole + 1 single real pole
        Deg = 4; Poly.resize(Deg + 1);
        PolyList = { 1.0L, 10.0L, 33.0L, 40.0L, 16.0L };
        Poly = PolyList;
        break;
    case 6: // 1 real single pole, 1 quadruple pole
        Deg = 5; Poly.resize(Deg + 1);
        PolyList = { 1.0L, 8.0L, 22.0L, 28.0L, 17.0L, 4.0L };
        Poly = PolyList;
        break;
    case 7: // 1 complex single pole pair, 1 complex double pole pair
        Deg = 6; Poly.resize(Deg + 1);
        PolyList = { 1.0L, 0.0L, 57.0L, 0.0L, 1056.0L, 0.0L, 6400.0L };
        Poly = PolyList;
        break;
    case 8: // 1 complex single pole pair, 1 complex triple pole pair
        Deg = 8; Poly.resize(Deg + 1);
        PolyList = { 1.0L,    18.0L,    208.0L,   1566.0L,
                  9150.0L, 39150.0L, 130000.0L, 281250.0L, 390625.0L };
        Poly = PolyList;
        break;
    case 9: // 1 complex fourfold pole pair
        Deg = 8; Poly.resize(Deg + 1);
        PolyList = { 1.0L, 0.0L,    144.0L, 0.0L,
                  7776.0L, 0.0L, 186624.0L, 0.0L, 1679616.0L };
        Poly = PolyList;
        break;
    case 10: // 1 complex single pole, 1 complex fourfold pole
        Deg = 10; Poly.resize(Deg + 1);
        PolyList = { 1.0L,        -8.0L,       260.0L,    -1152.0L,
                 24480.0L,    -62208.0L,   1088640.0L, -1492992.0L,
              23328000.0L, -13436928.0L, 194835456.0L };
        Poly = PolyList;
        break;
    default: break;
    }

    // polynomial coefficients in order of decreasing powers 
    vector<complex128> Polyc(Deg + 1);
    for (uint32 i = 0; i <= Deg; i++)
    { Polyc[i] = complex128(Poly[i], 0.0L); }

    wstring Message = wstring(L"Poly[") + to_wstring(Deg+1) + L"] = ";
    DisplayVector(NumberField::Real, Message, 0, Deg, Polyc);

    // call of RealPolyZero function
    vector<float128> ZeroR(Deg); //      real part of poly zeros
    vector<float128> ZeroI(Deg); // imaginary part of poly zeros

    bool Status = RealPolyZero(Poly, Deg, ZeroR, ZeroI);
    if ( Status )
    { wcout << L"function status is SUCCESS\n\n"; }
    else
    { wcout << L"function status is FAILURE\n\n"; }

    const size_t NumZero = Deg; // number of poly zeros found
    vector<complex128> Zero(NumZero); // combine real + imag part of zeros
    for (uint32 i = 0; i < NumZero; i++)
    { Zero[i] = complex128(ZeroR[i], ZeroI[i]); }

    Message = L">> " + to_wstring(NumZero) + L" Zeros of Polynomial #" +
              to_wstring(Example) + L" are found\n";
    DisplayVector(NumberField::Complex, Message, 0, NumZero-1, Zero);
    wcout << endl;

    // recalculate the poly coefs from the founded poly zeros
    CheckPoly(Zero, NumZero, Polyc);

    wcout << L"Recalculated poly coefs from founded zeros\n";   
    Message = wstring(L"Poly[") + to_wstring(NumZero+1) + L"] = ";
    DisplayVector(NumberField::Real, Message, 0, NumZero, Polyc);

    } // return to interactive dialog -----------------------------------------
} // end of main function

//===========================================================================//
// recalculate the poly coefs from the founded poly zeros and 
// compare them with the original poly coefs
//===========================================================================//
static void CheckPoly(
    const vector<complex128>& Zero, // combined real + imag part of zeros
    const size_t NumZero, // number of poly zeros found
    vector<complex128>& Polyc) // coefs in order of decreasing powers
{
    const size_t Deg = NumZero + 1; // degree of polyc is size of coefs vector
    vector<complex128> M(Deg); // vector for recalculated poly coefs

    if ( NumZero == 0 ) { return; } // no zeros found, nothing to do
    else if ( NumZero == 1 ) // one zero found, polyc = X - Zero[0]
    {
        M[0] = 1.0L; // leading coef of polyc
        M[1] = -Zero[0]; // last coef of polyc
        Polyc = M; // copy recalculated poly coefs to output vector
        return;
    }

    // two or more zeros found, polyc = (X - Zero[0]) * (X - Zero[1])
    M[Deg - 3] = 1.0L; // multiply first poly zero with the second zero
    M[Deg - 2] = - Zero[0];

    M[Deg - 2] -= 1.0L * Zero[1];
    M[Deg - 1] += Zero[0] * Zero[1];

    for (size_t r = 2; r < NumZero; r++) // loop of other poly zeros
    {
        M[0] = M[1];
        for (size_t i = 1; i < Deg - 1; i++) // loop of poly coefs
        {
            M[i] = M[i + 1] - M[i] * Zero[r];
        }
        M[Deg - 1] = -M[Deg - 1] * Zero[r];
    }
    Polyc = M; // copy recalculated poly coefs to output vector
}

//===========================================================================//
// display of vector elements from index IndexStart to IndexStop
//===========================================================================//
static void DisplayVector(
    const NumberField NumField, // flag for real or complex zeros
    const wstring Header, // displayed header string
    const size_t IndexStart, // start index of displayed coefs
    size_t IndexStop,  //  stop index of displayed coefs
    const vector<complex128>& Vec) // display vector of complex zeros
{
    wcout << Header; // display header string

    if (IndexStart > IndexStop) { return; } // nothing to display
    else if (IndexStop >= Vec.size())
    { IndexStop = Vec.size() - 1; } // adjust to valid range

    switch ( NumField )
    {
    case NumberField::Real: // display real numbers
        wcout.precision(1); wcout << fixed;
        for (size_t i = IndexStart; i < IndexStop; i++)
        {
            if(i != 0  &&  i%6 == 0)
            { wcout << Vec[i].real() << L"\n"; }
            else
            { wcout << Vec[i].real() << L", "; }
        }
        wcout << Vec[IndexStop].real() << endl;
        break;
    case NumberField::Complex: // display complex numbers
        wcout.precision(2); wcout << fixed;
        for (size_t i = IndexStart; i < IndexStop; i++)
        {
            if(i != 0  &&  i%6 == 0)
            { wcout << Vec[i] << L"\n"; }
            else
            { wcout << Vec[i] << L", "; }
        }
        wcout << Vec[IndexStop] << endl;
        break;
    default: break;
    }
}
