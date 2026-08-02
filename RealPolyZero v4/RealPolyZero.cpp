//=============================================================================
//
//	file : RealPolyZero.cpp, project : RealPolyZero.vcproj, map : Polynom_v4.sln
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

#include <cfloat> // std lib's + stl components
#include <cmath>

#include <iostream>
#include <vector>
using namespace std;

#include "RealPolyZero.h" // user declarations

static const float128 ARE = LDBL_EPSILON; // limit of       additive operations
static const float128 MRE = LDBL_EPSILON; // limit of multiplicative operations

struct CB // common context block passed to all helper functions
{
    // local vectors
    vector<float128> P; // poly, copy of all coefficients, P = Poly
    vector<float128> QP; // poly, absolute value, Pt = |P|
    vector<float128> K; // poly, derivative, K = P'/N
    vector<float128> QK; // poly, iterative value, f(K)

    // local scalar variables
    float128 U, V; // poly coefficient used by quadratic deflation
    float128 A, B, C, D; // remainder Rem_A, Rem_B, determined in quadsd()
    float128 A1, A3, A7; // coefficient , determined in calcsc()
    float128 E, F, G, H; // coefficient , determined in calcsc()

    CB() // constructor
    {
        P.reserve(64); // local vectors
        QP.reserve(64);
        K.reserve(64);
        QK.reserve(64);

        U = 0.0L; V = 0.0L; // local scalar variables
        A = 0.0L; B = 0.0L; C = 0.0L; D = 0.0L;
        A1 = 0.0L; A3 = 0.0L; A7 = 0.0L;
        E = 0.0L; F = 0.0L; G = 0.0L; H = 0.0L;
    }

    ~CB() = default; // destructor
};

// function prototypes : definition in file > RealPolyZero.cpp <
static void fxshfr(
    CB& cb, // common context block
    const uint32 Degree, // degree of polynomial Poly
    const uint32 L2, // limit of fixed shift steps
    const uint32 Deg, // degree of unsolved polynomial
    uint32& NumZero, // number of poly zeros found
    float128& SZreal,  //      real part
    float128& SZimag,  // imaginary part
    float128& LZreal,  //      real part
    float128& LZimag); // imaginary part

static void quadit(
    CB& cb, // common context block
    const float128 UU, // coefficients of starting quadratic
    const float128 VV, // coefficients of starting quadratic
    const uint32 Deg, // degree of unsolved polynomial
    uint32& NumZero, // number of poly zeros found
    float128& SZreal, //      real part
    float128& SZimag, // imaginary part
    float128& LZreal, //      real part
    float128& LZimag); // imaginary part

static void realit(
    CB& cb, // common context block
    float128& SSS, // iteration start value
    const uint32 Deg, // degree of unsolved polynomial
    uint32& NumZero, // number of poly zeros found
    float128& SZreal, //      real part
    float128& SZimag, // imaginary part
    float128& LZreal, //      real part
    float128& LZimag, // imaginary part
    bool& IFlag); // flag to indicate a pair of zeros near real axis

static void calcsc(
    CB& cb, // common context block
    const uint32 Deg, // degree of unsolved polynomial
    uint32& Type); // integer variable set indicating how the
                   // calc are normalized to avoid overflow

static void nextk(
    CB& cb, // common context block
    const uint32 Deg, // degree of unsolved polynomial
    const uint32 Type); // integer variable set indicating how the
                        // calc are normalized to avoid overflow

static void newest(
    CB& cb, // common context block
    const uint32 Deg, // degree of unsolved polynomial
    const uint32 Type, // integer variable set indicating how the
                       // calc are normalized to avoid overflow
    float128& UU,  // 1.coef of the starting quadratic
    float128& VV); // 2.coef of the starting quadratic

static void quadsd(
    const uint32 Degree_P, // degree of polynomial Poly_P
    const float128 Quad_U, // coefficient of the starting quadratic
    const float128 Quad_V, // coefficient of the starting quadratic
    const vector<float128>& Poly_P, // polynomial P
          vector<float128>& Poly_Q, // polynomial Q
    float128& Rem_A,  // remainder A of polynomial division
    float128& Rem_B); // remainder B of polynomial division

static void quad(
    const float128 Coef0, // coefficient 0 of quadratic polynomial
    const float128 Coef1, // coefficient 1 of quadratic polynomial
    const float128 Coef2, // coefficient 2 of quadratic polynomial
    float128& SZreal,  //      real part
    float128& SZimag,  // imaginary part
    float128& LZreal,  //      real part
    float128& LZimag); // imaginary part

//===========================================================================//
bool RealPolyZero(
    const vector<float128>& Poly, // poly coefs in order of decreasing powers
    uint32& Degree, // degree of poly
    vector<float128>& ZeroR, //      real part of poly zeros
    vector<float128>& ZeroI) // imaginary part of poly zeros
//===========================================================================//
{
    const float128 π = 3.14159265358979323846264338327950288L; // pi
    const float128 CosR = cosl(86.0L/180.0L * π); // shift rotation by 94°
    const float128 SinR = sinl(86.0L/180.0L * π); // shift rotation by 94°

    // create common context block on stack memory for all helper functions
    CB cb; // this object is thread-safe and can be used in parallel threads

    // check for degenerated cases :
    // algorithm fails if the highest polynomial coefficient is zero
    if (Poly[0] == 0.0L)
    {
        Degree = 0; // error : Poly[0] is zero

        wcerr << L"!!! highest polynomial coefficient Poly[0] is zero !!!\n";
        return false;
    }

    // algorithm fails if the polynomial degree is zero
    if (Degree == 0)
    {
        wcerr << L"!!! polynomial degree equals zero !!!\n";
        return false;
    }

    uint32 Deg = Degree; // degree of unsolved polynomial

    // remove the zeros at the origin if any
    while (Deg > 0 && Poly[Deg] == 0.0L)
    {
        uint32 i = Degree - Deg; // i zeros are found at the origin
        ZeroR[i] = 0.0L; // zero at the origin ,      real part
        ZeroI[i] = 0.0L; // zero at the origin , imaginary part
        Deg--;           // decrement degree of unsolved polynomial
    }

    // check if all coefficients are zero
    if (Deg == 0 && Poly[0] == 0.0L)
    {
        Degree = 0; // error : all coefficients are zero
        wcerr << L"!!! all polynomial coefficients are zero !!!\n";
        return false;
    }
    Degree = Deg; // update degree of unsolved polynomial

    // copy all polynonial coefficients P = Poly
    cb.P.resize(Degree + 1);
    for (uint32 i = 0; i <= Deg; i++) { cb.P[i] = Poly[i]; }

    cb.QP.resize(Degree + 1); // poly, absolute value, Pt = |P|
    cb.K. resize(Degree + 1); // poly, derivative, K = P'/N
    cb.QK.resize(Degree + 1); // poly, iterative value, f(K)

    // resolution of calculations near zero
    const float128 Lo = LDBL_MIN / LDBL_EPSILON;

    uint32 NumZeros = 0; // number of poly zeros found

    // start the algorithm using the remainder polynomial degree N
RESTART: while (true) // main loop for one zero or a pair of zeros --------------
    {
    if(Deg == 0) { return true; } // all zeros at the origin
    else if(Deg == 1) // one real zero
    {
        ZeroR[Degree-1] = - cb.P[1] / cb.P[0];
        ZeroI[Degree-1] = 0.0L;
        return true;
    }
    else if(Deg == 2) // two real or two conjugate complex zeros
    {
        quad(cb.P[0], cb.P[1], cb.P[2], ZeroR[Degree - 2], ZeroI[Degree - 2],
                                        ZeroR[Degree - 1], ZeroI[Degree - 1]);
        return true;
    }
    else ; // remainder polynomial degree > 2

    // find largest and smallest moduli of coefficients
    float128 Max = LDBL_MIN;
    float128 Min = LDBL_MAX;
    for (uint32 i = 0; i <= Deg; i++) // search Min = min{|P|}, Max = max{|P|}
    {
        float128 X = fabsl(cb.P[i]);
        if(X > Max)              { Max = X; }
        if(X != 0.0L && X < Min) { Min = X; }
    }

    // Scale if there are large or very small coefficients
    // computes a scale factor to multiply the
    // coefficients of the polynomial. The scaling is done
    // to avoid overflow and to avoid undetected underflow
    // interfering with the convergence criterion.
    // The factor is a power of the FLT_RADIX.

    float128 Scale = Lo / Min; // Lo/Min, scaling factor
    if (Scale == 0.0L) { Scale = LDBL_MIN; } // protect against underflow

    if((Scale <= 1.0L && Max >= 10.0L) || (Scale > 1.0L && LDBL_MAX/Scale >= Max))
    {
        int L = int(logl(Scale) / logl(float128(FLT_RADIX)) + 0.5);

        // compute exponential factor FLT_RADIX^L using integer L
        // Factor is a scaling factor to avoid over- or underflow
        float128 Factor = 1.0L; // init value, FLT_RADIX^L = 1.0 if L = 0
        for (int i = 0; i < abs(L); i++) { Factor *= float128(FLT_RADIX); } 
        if(L < 0) { Factor = 1.0L / Factor; }
 
        if(Factor != 1.0L) // scale polynomial P by Factor
        for (uint32 i = 0; i <= Deg; i++) { cb.P[i] *= Factor; }
    }

    // compute lower bound on moduli or zeros
    vector<float128> Pt(Degree + 1);
    for (uint32 i = 0; i < Deg; i++)
    { Pt[i] = fabsl(cb.P[i]); } // compute absolute value, Pt = |P|

    Pt[Deg] = - fabsl(cb.P[Deg]);

    // compute upper estimate of bound
    float128 X = expl((logl(-Pt[Deg]) - logl(Pt[0])) / Deg);

    float128 XM; // differential, used for Newton iteration
    if(Pt[Deg-1] != 0.0L) // if newton step at the origin is better
    {
        XM = - Pt[Deg] / Pt[Deg-1];
        if(XM < X) { X = XM; }
    }

    // chop the interval [0,X] until FF <= 0
    XM = X; // initialize XM
    float128 FF = Pt[0];
    while(FF > 0.0L)
    {
        X = XM; // previous XM
        XM = 0.1 * XM; // divide XM by factor 10
        FF = Pt[0];
        for (uint32 i = 1; i <= Deg; i++)
        { FF = FF * XM + Pt[i]; }
    }

    // do Newton iteration until X converges to two decimal places
    float128 DeltaX = X; // delta X, error bound for Newton iteration
    while (fabsl(DeltaX / X) > 0.005L)
    {
        float128 DF = Pt[0];
        FF = DF;
        for (uint32 i = 1; i < Deg; i++)
        {
            FF = FF * X + Pt[i];
            DF = DF * X + FF;
        }
        FF = FF * X + Pt[Deg];
        DeltaX = FF / DF;
        X = X - DeltaX;
    }
    float128 Bound = X;

    // compute the derivative as the initial K polynomial and
    // do 5 steps with no shift
    cb.K[0] = cb.P[0]; // first coefficient of derivative, K = P'/N
    for (uint32 i = 1; i < Deg; i++) // compute derivative, K = P'/N
    { cb.K[i] = cb.P[i] * (Deg-i) / Deg; }

    bool ZeroK = cb.K[Deg-1] == 0.0L; // initial value for logical control variable
    for (uint32 jj = 0; jj < 5; jj++)
    {
        if( !ZeroK ) // use scaled form of recurrence if
                     // value of K at 0.0L is nonzero
        {
            // scale factor for K[] polynomial
            float128 T = cb.P[Deg] / cb.K[Deg-1];

            for (uint32 i = Deg-1; i > 0; i--)
            {
                cb.K[i] = cb.P[i] - T * cb.K[i-1];
            }
            cb.K[0] = cb.P[0];
            ZeroK = fabsl(cb.K[Deg-1]) <= fabsl(cb.P[Deg-1]) * 10.0L * LDBL_EPSILON;
        }
        else // use unscaled form of recurrence
        {
            for (uint32 i = Deg-1; i > 0; i--)
            {
                cb.K[i] = cb.K[i-1];
            }
            cb.K[0] = 0.0L;
            ZeroK = (cb.K[Deg-1] == 0.0L);
        }
    }

    // save K restarts with new shifts
    vector<float128> Temp(Degree + 1);
    for (uint32 i = 0; i < Deg; i++) { Temp[i] = cb.K[i]; }

    // loop to select the quadratic corresponding to each new shift
    float128 XX = +sqrtl(0.5L); // sin(135/180 * Pi) = shift rotation by 135°
    float128 YY = -XX;          // cos(135/180 * Pi) = shift rotation by 135°
    float128 SZreal = 0, SZimag = 0; // real + imag part of one zero   
    float128 LZreal = 0, LZimag = 0; // real + imag part of the other zero of the quadratic

    for (uint32 Cnt = 1; Cnt <= 20; Cnt++)
    {
        // quadratic corresponds to a double shift to a
        // non-real point and its complex conjugate. The point
        // has modulus Bound and amplitude rotated by 94 degrees
        // from the previous shift
        float128 XX_temp = CosR * XX - SinR * YY;
                 YY      = SinR * XX + CosR * YY;
        XX = XX_temp;
        float128 Sreal = Bound * XX;
        cb.U = - 2.0L * Sreal;
        cb.V = Bound;

        // second stage calculation, fixed quadratic
        fxshfr(cb, Degree, 20*Cnt, Deg, NumZeros, SZreal, SZimag, LZreal, LZimag);

        // the second stage jumps directly to one of the third
        // stage iterations and returns here if successful.
        // Deflate the polynomial , store the zero or zeros and
        // return to the main algorithm.
        if(NumZeros > 0)
        {
            const uint32 j = Degree - Deg;
            ZeroR[j] = SZreal;
            ZeroI[j] = SZimag;

            if(NumZeros > 1)
            {
                ZeroR[j+1] = LZreal;
                ZeroI[j+1] = LZimag;
            }
            Deg = Deg - NumZeros;

            for (uint32 i = 0; i <= Deg; i++) { cb.P[i] = cb.QP[i]; }
                
            goto RESTART; // restart algorithm
        }

        // if the iteration is unsuccessful after 20 shifts
        // if the iteration is unsuccessful another quadratic
        // is chosen after restoring K
        for (uint32 i = 0; i < Deg; i++) { cb.K[i] = Temp[i]; }
    }
    break; // exit of main loop

    } // end of main loop for one zero or a pair of zeros ---------------------

    // if the iteration is unsuccessful after 20 shifts
    // return with failure there is no convergence
    Degree = Degree - Deg;

    return false;
}

//===========================================================================//
// Computes up to L2 fixed shift K-polynomials , testing for convergence
// in the linear or quadratic case. Initiates one of the variable shift
// iterations and returns with the number of zeros found.
//===========================================================================//
static void fxshfr(
    CB& cb, // common common context block
    const uint32 Degree, // degree of polynomial Poly
    const uint32 L2, // limit of fixed shift steps
    const uint32 Deg, // degree of unsolved polynomial
    uint32& NumZero, // number of zeros found
    float128& SZreal, //      real part
    float128& SZimag, // imaginary part
    float128& LZreal, //      real part
    float128& LZimag) // imaginary part
{
    float128 BetaS = 0.25L; // iteration variable: sequence 0.25**I, I>0
    float128 BetaV = 0.25L; // iteration variable: sequence 0.25**I, I>0

    // evaluate polynomial by synthetic division
    quadsd(Deg, cb.U, cb.V, cb.P, cb.QP, cb.A, cb.B);

    uint32 Type = 0; // integer variable here indicating how the
                     // calc are normalized to avoid overflow
    float128 UI; // 1.coef of the starting quadratic
    float128 VI; // 2.coef of the starting quadratic

    calcsc(cb, Deg, Type); // calculate scalar values to avoid overflow in recurrence
    nextk (cb, Deg, Type); // calculate next K polynomial and new U and V
    calcsc(cb, Deg, Type); // calculate scalar values to avoid overflow in recurrence
    newest(cb, Deg, Type, UI, VI);
    float128 VV = VI; // estimate V
    
    float128 SS; // estimate S
    if (cb.K[Deg-1] == 0.0L) { SS = 0.0L; }
    else                     { SS = -cb.P[Deg] / cb.K[Deg-1]; }

    NumZero = 0; // reset number of poly zeros found
    float128 OVV = VV; // previous estimate of V
    float128 OSS = SS; // previous estimate of S
    float128 TS, TV;   // relative measures of convergence of S and V sequences
    float128 TSS, TVV; // relative measures of convergence of S and V sequences
    float128 OTS = 1.0L, OTV = 1.0L; // previous relative measures of
                                     // convergence of S and V sequences
    float128 SVU, SVV; // coefs of the quadratic used for the next iteration if
                       // convergence test is passed and iteration is unsuccessful 

    for (uint32 j = 1; j < L2; j++) // main loop ------------------------------
    {
        // calculate next K polynomial and estimate V
        nextk (cb, Deg, Type);
        calcsc(cb, Deg, Type);
        newest(cb, Deg, Type, UI, VI);
        VV = VI;
        
        if (cb.K[Deg-1] == 0.0L) { SS = 0.0L; } // estimate S
        else                     { SS = -cb.P[Deg] / cb.K[Deg-1]; }

        if(Type == 3)
        {
            OVV = VV;
            OSS = SS;
            OTV = OTS = 1.0L;
            continue; // use next iteration cycle
        }

        // compute relative measures of convergence of S and V sequences
        if(VV == 0.0L) { TV = 1.0L; }
        else           { TV = fabsl((VV - OVV) / VV); }

        if(SS == 0.0L) { TS = 1.0L; }
        else           { TS = fabsl((SS - OSS) / SS); }

        // if decreasing, multiply two most recent convergence measures
        if(TV >= OTV) { TVV = 1.0L; }
        else          { TVV = TV * OTV; }

        if(TS >= OTS) { TSS = 1.0L; }
        else          { TSS = TS * OTS; }

        // compare with convergence criteria
        bool SPass = (TSS < BetaS); // logic control, TSS < BetaS
        bool VPass = (TVV < BetaV); // logic control, TVV < BetaV
        if( !SPass && !VPass )
        {
            OVV = VV;
            OSS = SS;
            OTV = TV;
            OTS = TS;
            continue; // use next iteration cycle
        }

        // At least one sequence has passed the convergence test.
        // Store variables before iterating.
        SVU = cb.U;
        SVV = cb.V;
        float128 S = SS; // estimate S, used for linear iteration and as coef of
                         // the quadratic for the next iteration if convergence
                         // test is passed and iteration is unsuccessful

        vector<float128> SVK(Degree + 1); // poly, temporary storage of K
        for (uint32 i = 0; i < Deg; i++) { SVK[i] = cb.K[i]; }

        // choose iteration according to the fastest converging sequence
        bool STry = false; // logic control, decrease convergence criterion
        bool VTry = false; // logic control, try linear iteration
        if (!SPass || (VPass && (TSS >= TVV)))
        {
ITERATE:    quadit(cb, UI, VI, Deg, NumZero, SZreal, SZimag, LZreal, LZimag);
            if(NumZero > 0) { break; } // exit of main loop

            // Quadratic iteration has failed
            // Flag that it has been tried and
            // decrease the convergence criterion.
            VTry = true;
            BetaV *= 0.25;
            // Try linear iteration if it has not been tried
            // and the S sequence is converging
            if( !SPass || STry )
            {
                // restore variables
                cb.U = SVU;
                cb.V = SVV;
                for (uint32 i = 0; i < Deg; i++) { cb.K[i] = SVK[i]; }
                    
                // try quadratic iteration if it has not
                // been tried and V sequence is converging
                if (VPass && !VTry) goto ITERATE;

                // recompute QP and scalar values to continue the second stage
                quadsd(Deg, cb.U, cb.V, cb.P, cb.QP, cb.A, cb.B);
                calcsc(cb, Deg, Type);
                OVV = VV;
                OSS = SS;
                OTV = TV;
                OTS = TS;
                continue; // use next iteration cycle
            }
            else for (uint32 i = 0; i < Deg; i++) { cb.K[i] = SVK[i]; }
        }

        bool IFlag; // flag to indicate a pair of zeros near real axis
        realit(cb, S, Deg, NumZero, SZreal, SZimag, LZreal, LZimag, IFlag);
        if(NumZero > 0) { break; } // exit of main loop

        // Linear iteration has failed. Flag that it has been
        // tried and decrease the convergence criterion
        STry = true;
        BetaS = BetaS * 0.25;

        // if linear iteration signals an almost
        // double real zero attempt quadratic iteration
        if( IFlag )
        {
            UI = -(S + S);
            VI = S * S;
            goto ITERATE;
        }

        // restore variables
        cb.U = SVU;
        cb.V = SVV;
        for (uint32 i = 0; i < Deg; i++) { cb.K[i] = SVK[i]; }

        // try quadratic iteration if it has not
        // been tried and V sequence is converging
        if (VPass && !VTry) goto ITERATE;

        // recompute QP and scalar values to continue the second stage
        quadsd(Deg, cb.U, cb.V, cb.P, cb.QP, cb.A, cb.B);
        calcsc(cb, Deg, Type);
        OVV = VV;
        OSS = SS;
        OTV = TV;
        OTS = TS;
    } // end of main loop -----------------------------------------------------
}

//===========================================================================//
// Variable-shift K-polynomial iteration for a quadratic factor converges
// only if the zeros are equimodular or nearly so
//===========================================================================//
static void quadit(
    CB& cb, // common context block
    const float128 UU, // 1.coef of starting quadratic
    const float128 VV, // 2.coef of starting quadratic
    const uint32 Deg, // degree of unsolved polynomial
    uint32& NumZero, // number of poly zeros found
    float128& SZreal, //      real part
    float128& SZimag, // imaginary part
    float128& LZreal, //      real part
    float128& LZimag) // imaginary part
{
    float128 UI; // 1.coef of the starting quadratic
    float128 VI; // 2.coef of the starting quadratic

    cb.U = UU; // save starting quadratic coef
    cb.V = VV;
    quad(1.0L, cb.U, cb.V, SZreal, SZimag, LZreal, LZimag);
    // return if roots of the quadratic are real and not
    // close to multiple or nearly equal and of opposite sign
    if(fabsl(fabsl(SZreal) - fabsl(LZreal)) > 0.01L * fabsl(LZreal)) { return; }
        
    // evaluate polynomial by quadratic synthetic division
    quadsd(Deg, cb.U, cb.V, cb.P, cb.QP, cb.A, cb.B);
    float128 MP = fabsl(cb.A - SZreal * cb.B) + fabsl(SZimag * cb.B);
    // compute a rigorous bound on the rounding error in evaluating P
    float128 ZM = sqrtl(fabsl(cb.V)); // bound on moduli of zeros of K

    float128 EE = 2.0L * fabsl(cb.QP[0]);; // error bound for convergence test
    for (uint32 i = 1; i < Deg; i++)
    { EE = EE * ZM + fabsl(cb.QP[i]); }

    EE = EE * ZM + fabsl(cb.A - SZreal * cb.B);
    EE = (5.0L * MRE + 4.0L * ARE) * EE
       - (5.0L * MRE + 2.0L * ARE) * (fabsl(cb.A - SZreal * cb.B)
       + fabsl(cb.B) * ZM) + 2.0L * ARE * fabsl(SZreal * cb.B);
    // iteration has converged sufficiently if the
    // polynomial value is less than 20 times this bound
    NumZero = 0; // reset number of poly zeros found
    if(MP <= 20.0L * EE)	{ NumZero = 2; return; }

    uint32 Type = 0; // integer variable set indicating how the
                     // calc are normalized to avoid overflow
    bool Tried = false; // logic control
    float128 RelStep; // relative step size of iteration
    float128 MPold; // saves old MP value

    for (uint32 j = 0; j < 20; j++) // first main loop ------------------------
    {
        // calculate next K polynomial and new U and V
        calcsc(cb, Deg, Type);
        nextk (cb, Deg, Type);
        calcsc(cb, Deg,Type);
        newest(cb, Deg, Type, UI, VI);
        // if VI is zero the iteration is not converging
        if (VI == 0.0L) break; // exit of main loop
        RelStep = fabsl((VI - cb.V) / VI);
        cb.U = UI;
        cb.V = VI;
        quad(1.0L, cb.U, cb.V, SZreal, SZimag, LZreal, LZimag);
        // return if roots of the quadratic are real and not
        // close to multiple or nearly equal and of opposite sign
        if(fabsl(fabsl(SZreal) - fabsl(LZreal)) > 0.01L * fabsl(LZreal))
        { break; } // exit of main loop
        
        // evaluate polynomial by quadratic synthetic division
        quadsd(Deg, cb.U, cb.V, cb.P, cb.QP, cb.A, cb.B);
        MPold = MP; // save old bound MP
        MP = fabsl(cb.A - SZreal * cb.B) + fabsl(SZimag * cb.B);
        // compute a rigorous bound on the rounding error in evaluating P
        ZM = sqrtl(fabsl(cb.V));

        EE = 2.0L * fabsl(cb.QP[0]);
        for (uint32 i = 1; i < Deg; i++)
        { EE = EE * ZM + fabsl(cb.QP[i]); }

        EE = EE * ZM + fabsl(cb.A - SZreal * cb.B);
        EE = (5.0L * MRE + 4.0L * ARE) * EE
           - (5.0L * MRE + 2.0L * ARE) * (fabsl(cb.A - SZreal * cb.B) + fabsl(cb.B) * ZM)
           +  2.0L * ARE * fabsl(SZreal * cb.B);

        // iteration has converged sufficiently if the
        // polynomial value is less than 20 times this bound
        if(MP <= 20.0L * EE) { NumZero = 2; break; } // exit of main loop

        // A cluster appears to be stalling the convergence.
        // Five fixed shift steps are taken with U, V close cluster
        if(RelStep <= 0.01L && MP >= MPold)
        {
            if (RelStep < LDBL_EPSILON) { RelStep = LDBL_EPSILON; }
            RelStep = sqrtl(RelStep);
            cb.U -= cb.U * RelStep;
            cb.V += cb.V * RelStep;
            quadsd(Deg, cb.U, cb.V, cb.P, cb.QP, cb.A, cb.B);
            for (uint32 i = 0; i < 5; i++)
            {
                calcsc(cb, Deg, Type);
                nextk (cb, Deg, Type);
            }
            Tried = true;
            break; // exit main loop, use second loop
        }
    } // end of first main loop -----------------------------------------------
    if ( !Tried ) { return; } // exit if second loop is not needed

    for (uint32 j = 0; j < 20; j++) // second main loop -----------------------
    {
        // calculate next K polynomial and new U and V
        calcsc(cb, Deg, Type);
        nextk (cb, Deg, Type);
        calcsc(cb, Deg, Type);
        newest(cb, Deg, Type, UI, VI);

        // if VI is zero the iteration is not converging
        if (VI == 0.0L) { break; } // exit of main loop

        RelStep = fabsl((VI - cb.V) / VI);
        cb.U = UI; // update U, V
        cb.V = VI;
        quad(1.0L, cb.U, cb.V, SZreal, SZimag, LZreal, LZimag);

        // return if roots of the quadratic are real and not
        // close to multiple or nearly equal and of opposite sign
        if(fabsl(fabsl(SZreal) - fabsl(LZreal)) > 0.01L * fabsl(LZreal))
        { break; } // exit of main loop

        // evaluate polynomial by quadratic synthetic division
        quadsd(Deg, cb.U, cb.V, cb.P, cb.QP, cb.A, cb.B);
        MPold = MP; // save old bound MP
        MP = fabsl(cb.A - SZreal * cb.B) + fabsl(SZimag * cb.B);

        // compute a rigorous bound on the rounding error in evaluating P
        ZM = sqrtl(fabsl(cb.V));
        EE = 2.0L * fabsl(cb.QP[0]);
        for (uint32 i = 1; i < Deg; i++) { EE = EE * ZM + fabsl(cb.QP[i]); }

        EE = EE * ZM + fabsl(cb.A - SZreal * cb.B);
        EE = (5.0L * MRE + 4.0L * ARE) * EE
           - (5.0L * MRE + 2.0L * ARE) * (fabsl(cb.A - SZreal * cb.B) + fabsl(cb.B) * ZM)
           +  2.0L * ARE * fabsl(SZreal * cb.B);

        // iteration has converged sufficiently if the
        // polynomial value is less than 20 times this bound
        if (MP <= 20.0L * EE)
        { NumZero = 2; break; } // if (RelStep <= 0.01 && MP >= MPold)
    } // end of second main loop ----------------------------------------------
}

//===========================================================================//
static void realit(
    CB& cb, // common context block
    float128& SSS, // iteration start value
    const uint32 Deg, // degree of unsolved polynomial
    uint32& NumZero, // number of poly zeros found
    float128& SZreal, //      real part
    float128& SZimag, // imaginary part
    float128& LZreal, //      real part
    float128& LZimag, // imaginary part
    bool& IFlag) // flag to indicate a pair of zeros near real axis
//===========================================================================//
{
    NumZero = 0; // reset number of poly zeros found
    IFlag = false; // flag to indicate a pair of zeros near real axis

    float128 S = SSS; // use local S by SSS iteration start value
    float128 PV = cb.P[0]; // save first coef of P in PV

    cb.QP[0] = PV; // QP is used for synthetic division
    for (uint32 i = 1; i <= Deg; i++)
    { cb.QP[i] = PV = PV * S + cb.P[i]; }

    float128 MP = fabsl(PV); // modulus of polynomial value at S

    // compute a rigorous bound on the error in evaluating P
    float128 EE = (MRE/(ARE + MRE)) * fabsl(cb.QP[0]);
    for (uint32 i = 1; i <= Deg; i++)
    { EE = EE * fabsl(S) + fabsl(cb.QP[i]); }

    // iteration has converged sufficiently if the
    // polynomial value is less than 20 times this bound
    if(MP <= 20.0L * ((ARE+MRE)*EE - MRE*MP))
    {
        NumZero = 1;
        SZreal = S;
        SZimag = 0.0L;
        return;
    }

    float128 KV = 0.0L; // value of K at S
    float128 MPold = 0.0L; // saves old MP value

    for (uint32 j = 0; j < 10; j++) // main loop ------------------------------
    {
        // compute T, the next polynomial, and the new iterate
        cb.QK[0] = KV = cb.K[0];
        for (uint32 i = 1; i < Deg; i++)
        { cb.QK[i] = KV = KV * S + cb.K[i]; }

        if (fabsl(KV) > fabsl(cb.K[Deg-1]) * 10.0L * LDBL_EPSILON)
        // use the scaled form of the recurrence
        // if the value of K at S is nonzero
        {
            cb.K[0] = cb.QP[0];
            for (uint32 i = 1; i < Deg; i++)
            { cb.K[i] = cb.QP[i] - PV / KV * cb.QK[i-1]; }
        }
        else // use scaled form
        {
            cb.K[0] = 0.0L;
            for (uint32 i = 1; i < Deg; i++)
            { cb.K[i] = cb.QK[i-1]; }
        }

        KV = cb.K[0];
        for (uint32 i = 1; i < Deg; i++)
        { KV = KV * S + cb.K[i]; }

        float128 T = 0.0L; // scale factor for K[] polynomial
        if(fabsl(KV) <= fabsl(cb.K[Deg-1]) * 10.0L * LDBL_EPSILON)
             { T = 0.0L; }
        else { T = -PV / KV; S += T; }

        MPold = MP; // save old bound MP
        cb.QP[0] = PV = cb.P[0]; // evaluate P at S
        for (uint32 i = 1; i <= Deg; i++)
        { cb.QP[i] = PV = PV * S + cb.P[i]; }

        MP = fabsl(PV);

        // compute a rigorous bound on the error in evaluating P
        EE = (MRE/(ARE + MRE)) * fabsl(cb.QP[0]);
        for (uint32 i = 1; i <= Deg; i++)
        { EE = EE * fabsl(S) + fabsl(cb.QP[i]); }

        // iteration has converged sufficiently if the
        // polynomial value is less than 20 times this bound
        if (MP <= 20.0L * ((ARE+MRE)*EE - MRE*MP))
        {
            NumZero = 1;
            SZreal = S;
            SZimag = 0.0L;
            break; // exit of main loop
        }

        if (fabsl(T) <= 0.001L * fabsl(S-T) && MP > MPold)
        // cluster of zeros near the real axis has been encountered
        // return with IFLAG set to initiate a quadratic iteration
        // return if polynomial value has increased significantly
        {
            // if iteration is unsuccessful after 10 iterations return
            // with failure and SSS set to the last iterate S
            IFlag = true;
            SSS = S;
            break; // exit of main loop
        }
    } // end of main loop -----------------------------------------------------
}

//===========================================================================//
// This routine calculates scalar quantities used to compute the next
// K polynomials and new estimates of the quadratic coefficients.
//===========================================================================//
static void calcsc(
    CB& cb, // common context block
    const uint32 Deg, // degree of unsolved polynomial
    uint32& Type) // integer variable set indicating how the
                  // calc are normalized to avoid overflow
{
    // synthetic division of K by the quadratic 1,U,V
    quadsd(Deg-1, cb.U, cb.V, cb.K, cb.QK, cb.C, cb.D);

    if(fabsl(cb.C) > fabsl(cb.K[Deg-1]) * 100.0L * LDBL_EPSILON ||
       fabsl(cb.D) > fabsl(cb.K[Deg-2]) * 100.0L * LDBL_EPSILON )
    {
        if(fabsl(cb.C) > fabsl(cb.D))
        { // Type = 1 indicates that all formulas are divided by C
            Type = 1;
            cb.E = cb.A / cb.C;
            cb.F = cb.D / cb.C;
            cb.G = cb.U * cb.E;
            cb.H = cb.V * cb.B;
            cb.A3 = cb.A * cb.E + (cb.H / cb.C + cb.G) * cb.B;
            cb.A1 = cb.B - cb.A * (cb.D / cb.C);
            cb.A7 = cb.A + cb.G * cb.D + cb.H * cb.F;
        }
        else
        { // Type = 2 indicates that all formulas are divided by D
            Type = 2;
            cb.E = cb.A / cb.D;
            cb.F = cb.C / cb.D;
            cb.G = cb.U * cb.B;
            cb.H = cb.V * cb.B;
            cb.A3 = (cb.A + cb.G) * cb.E + cb.H * (cb.B / cb.D);
            cb.A1 = cb.B * cb.F - cb.A;
            cb.A7 = (cb.F + cb.U) * cb.A + cb.H;
        }
    }
    else // Type = 3 indicates the quadratic is almost a factor of K
    { Type = 3; }
}

//===========================================================================//
// Computes the next K polynomials using scalars computed in calsc.
//===========================================================================//
static void nextk(
    CB& cb, // common context block
    const uint32 Deg, // degree of unsolved polynomial
    const uint32 Type) // integer variable set indicating how the
                       // calc are normalized to avoid overflow
{
    switch (Type)
    {
    case 1: // use scaled form of the recurrence
        // if A1 is nearly zero then use
        // a special form of the recurrence
        if (fabsl(cb.A1) <= fabsl(cb.B) * 10.0L * LDBL_EPSILON)
        {
            cb.K[0] = 0.0L;
            cb.K[1] = -cb.A7 * cb.QP[0];

            for (uint32 i = 2; i < Deg; i++)
            { cb.K[i] = cb.A3 * cb.QK[i - 2] - cb.A7 * cb.QP[i - 1]; }
        }
        else
        {
            cb.A7 = cb.A7 / cb.A1;
            cb.A3 = cb.A3 / cb.A1;
            cb.K[0] = cb.QP[0];
            cb.K[1] = cb.QP[1] - cb.A7 * cb.QP[0];

            for (uint32 i = 2; i < Deg; i++)
            { cb.K[i] = cb.A3 * cb.QK[i - 2] - cb.A7 * cb.QP[i - 1] + cb.QP[i]; }
        }
        break;
    case 2: // use scaled form of the recurrence
        // if A1 is nearly zero then use
        // a special form of the recurrence
        if (fabsl(cb.A1) <= fabsl(cb.A) * 10.0L * LDBL_EPSILON)
        {
            cb.K[0] = 0.0L;
            cb.K[1] = -cb.A7 * cb.QP[0];

            for (uint32 i = 2; i < Deg; i++)
            { cb.K[i] = cb.A3 * cb.QK[i - 2] - cb.A7 * cb.QP[i - 1]; }
        }
        else // use scaled form of the recurrence
        {
            cb.A7 = cb.A7 / cb.A1;
            cb.A3 = cb.A3 / cb.A1;
            cb.K[0] = cb.QP[0];
            cb.K[1] = cb.QP[1] - cb.A7 * cb.QP[0];

            for (uint32 i = 2; i < Deg; i++)
            { cb.K[i] = cb.A3 * cb.QK[i - 2] - cb.A7 * cb.QP[i - 1] + cb.QP[i]; }
        }
        break;
    case 3: // use unscaled form of the recurrence
        cb.K[0] = cb.K[1] = 0.0L;

        for (uint32 i = 2; i < Deg; i++)
        { cb.K[i] = cb.QK[i - 2]; }
        break;
    default: break;
    }
}

//===========================================================================//
// Compute new estimates of the quadratic coefficients using
// the scalars computed in calcsc.
//===========================================================================//
static void newest(
    CB& cb, // common context block
    const uint32 Deg, // degree of unsolved polynomial
    const uint32 Type, // integer variable set indicating how the
                       // calc are normalized to avoid overflow
    float128& UU, // 1.coef of the starting quadratic
    float128& VV) // 2.coef of the starting quadratic
{
    switch ( Type )
    {
    case 1: { // evaluate new quadratic coefficients}
        const float128 A4 = cb.A + cb.U * cb.B + cb.H * cb.F;
        const float128 A5 = cb.C + (cb.U + cb.V*cb.F) * cb.D;
        const float128 B1 = - cb.K[Deg-1] / cb.P[Deg];
        const float128 B2 = - (cb.K[Deg-2] + B1*cb.P[Deg-1]) / cb.P[Deg];
        const float128 C1 = cb.V * B2 * cb.A1;
        const float128 C2 = B1 * cb.A7;
        const float128 C3 = B1 * B1 * cb.A3;
        const float128 C4 = C1 - C2 - C3;
      
        const float128 Temp = A5 + B1 * A4 - C4;
        if (Temp == 0.0L)
        {
            UU = 0.0L;
            VV = 0.0L;
        }
        else
        {
            UU = cb.U - (cb.U * (C3+C2) + cb.V * (B1*cb.A1+B2*cb.A7)) / Temp;
            VV = cb.V * (1.0L + C4 / Temp);
        }}
        break;
    case 2: { // evaluate new quadratic coefficients
        const float128 A4 = (cb.A + cb.G) * cb.F + cb.H;
        const float128 A5 = (cb.F + cb.U) * cb.C + cb.V * cb.D;
        const float128 B1 = - cb.K[Deg-1] / cb.P[Deg];
        const float128 B2 = - (cb.K[Deg-2] + B1*cb.P[Deg-1]) / cb.P[Deg];
        const float128 C1 = cb.V * B2 * cb.A1;
        const float128 C2 = B1 * cb.A7;
        const float128 C3 = B1 * B1 * cb.A3;
        const float128 C4 = C1 - C2 - C3;

        const float128 Temp = A5 + B1 * A4 - C4;
        if (Temp == 0.0L)
        {
            UU = 0.0L;
            VV = 0.0L;
        }
        else
        {
            UU = cb.U - (cb.U * (C3+C2) + cb.V * (B1*cb.A1+B2*cb.A7)) / Temp;
            VV = cb.V * (1.0L + C4 / Temp);
        }}
        break;
    case 3: // if (Type == 3) the quadratic is zeroed
        UU = 0.0L;
        VV = 0.0L;
        break;
    default: break;
    }
}

//===========================================================================//
// Divides Poly_P by the quadratic (Z**2 + Quad_U*Z + Quad_V) placing
// the quotient in Poly_Q and the remainder in Rem_A, Rem_B.
// Degree of polynomial Poly_P = Degree_P
// Degree of polynomial Poly_Q = Degree_P - 2
// Poly_P / (Z**2 + Quad_U*Z + Quad_V) =
// Poly_Q + (Rem_B*Z + (Rem_A+Quad_U*Rem_B)) / (Z**2 + Quad_U*Z + Quad_V)
// Deflation is similar to Horner's scheme but the divisor is a quadratic
// polynomial. The array Poly_Q has the remainder Rem_A, Rem_B on its
// last places Poly_Q[Degree_P-1] = Rem_B
//             POLY_Q[Degree_P  ] = Rem_A
//===========================================================================//
static void quadsd(
    const uint32 Degree_P, // degree of polynomial Poly_P
    const float128 Quad_U, // coefficient of the starting quadratic
    const float128 Quad_V, // coefficient of the starting quadratic
    const vector<float128>& Poly_P, // polynomial P
          vector<float128>& Poly_Q, // polynomial Q
    float128& Rem_A, // remainder A of polynomial division
    float128& Rem_B) // remainder B of polynomial division
{
    Rem_B = Poly_Q[0] = Poly_P[0];
    Rem_A = Poly_Q[1] = Poly_P[1] - Quad_U * Rem_B;

    for (uint32 i = 2; i <= Degree_P; i++)
    {
        Poly_Q[i] = Poly_P[i] - Quad_U*Rem_A - Quad_V * Rem_B;
        Rem_B = Rem_A;
        Rem_A = Poly_Q[i];
    }
}

//===========================================================================//
// Calculate the zeros of the quadratic (Coef0*Z**2 + Coef1*Z + Coef2).
// S,L = -Coef1/2.0/Coef0 +- sqrt((-Coef1/2.0/Coef0)**2 - Coef2/Coef0)
// S,L = -Cf1      /Coef0 +- sqrt((-Cf1      /Coef0)**2 - Coef2/Coef0)
// S,L = (-Cf1 +- sqrt(Cf1**2 - Coef0*Coef2)) / Coef0
// S,L = (-Cf1 +- |Cf1| * sqrt(1.0 - (Coef0/Cf1) * (Coef2/Cf1)) / Coef0
// if(Coef2 >= 0) then
// S,L = (-Cf1 +- sqrt(+Coef2) * sqrt(Cf1**2/(+Coef2) - Coef0) / Coef0
// if(Coef2 <  0) then
// S,L = (-Cf1 +- sqrt(-Coef2) * sqrt(Cf1**2/(-Coef2) + Coef0) / Coef0
// The quadratic formula, modified to avoid overflow, is used to find
// the larger zero if the zeros are real or both zeros are complex.
// The smaller real zero is found directly from the product of the
// zeros S*L = Coef2/Coef0 by the rule of Vieta.
//===========================================================================//
static void quad(
    const float128 Coef0, // coefficient 0 of quadratic polynomial
    const float128 Coef1, // coefficient 1 of quadratic polynomial
    const float128 Coef2, // coefficient 2 of quadratic polynomial
    float128& SZreal, //      real part
    float128& SZimag, // imaginary part
    float128& LZreal, //      real part
    float128& LZimag) // imaginary part
{
    if (Coef0 == 0.0L) // one real zero
    {
        if (Coef1 == 0.0L)
             { SZreal = 0.0L; }
        else { SZreal = - Coef2 / Coef1; }

        LZreal = 0.0L;
        SZimag = 0.0L;
        LZimag = 0.0L;
        return;
    }

    if (Coef2 == 0.0L) // one real zero
    {
        SZreal = 0.0L;
        LZreal = - Coef1 / Coef0;
        SZimag = 0.0L;
        LZimag = 0.0L;
        return;
    }

    // compute discriminant avoiding overflow
    float128 Disc; // discriminant of the quadratic equation
    float128 Disc_sqrt; // square of discriminant Disc with sign
    float128 Cf1 = Coef1 / 2.0L;

    if (fabsl(Cf1) >= fabsl(Coef2)) // |Cf1/Coef2| >= 1.0
    {
        Disc_sqrt = 1.0L - (Coef0 / Cf1) * (Coef2 / Cf1);
        Disc = fabsl(Cf1) * sqrtl(fabsl(Disc_sqrt));
    }
    else
    {
        if (Coef2 >= 0.0L)
        {
            Disc_sqrt = Cf1 * (Cf1 / fabsl(Coef2)) - Coef0;
            Disc = sqrtl(Coef2) * sqrtl(fabsl(Disc_sqrt));
        }
        else
        {
            Disc_sqrt = Cf1 * (Cf1 / fabsl(Coef2)) + Coef0;
            Disc = sqrtl(-Coef2) * sqrtl(fabsl(Disc_sqrt));
        }
    }

    if (Disc_sqrt >= 0.0L) // two real zeros
    {
        if(Cf1 >= 0.0L) // use larger zero
             { LZreal = (-Cf1 - Disc) / Coef0; }
        else { LZreal = (-Cf1 + Disc) / Coef0; }

        if(LZreal == 0.0L) // use rule of Vieta
             { SZreal = 0.0L; }
        else { SZreal = (Coef2 / LZreal) / Coef0; }

        SZimag = 0.0L;
        LZimag = 0.0L;
    }
    else // two conjugate complex zeros
    {
        SZreal = LZreal = - Cf1 / Coef0;
        SZimag = fabsl(Disc / Coef0);
        LZimag = - SZimag;
    }
}
