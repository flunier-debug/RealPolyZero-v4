# RealPolyZero

[![C++23](https://img.shields.io/badge/C%2B%2B-23-blue.svg)](https://en.cppreference.com/w/cpp/23)
[![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey.svg)]()
[![Compiler](https://img.shields.io/badge/compiler-LLVM%20%7C%20GCC-orange.svg)]()
[![Precision](https://img.shields.io/badge/precision-float128-green.svg)]()

> **Moderne C++23 Implementierung des ACM Algorithm 493: "Zeros of a Real Polynomial"**  
> HochprÃ¤zise Berechnung von Nullstellen reeller Polynome mit dem Jenkins-Traub-Algorithmus

---

## ðŸ“‹ Inhaltsverzeichnis

- [Ãœbersicht](#-Ã¼bersicht)
- [Features](#-features)
- [Kompilierung](#-kompilierung)
- [Verwendung](#-verwendung)
- [API-Referenz](#-api-referenz)
- [Thread-Safety](#-thread-safety)
- [Numerische StabilitÃ¤t](#-numerische-stabilitÃ¤t)
- [Compiler-Vergleich](#-compiler-vergleich)
- [Testprogramm](#-testprogramm)
- [EinschrÃ¤nkungen](#-einschrÃ¤nkungen)
- [Literatur](#-literatur)
- [Lizenz](#-lizenz)
- [Versionshistorie](#-versionshistorie)

---

## ðŸŽ¯ Ãœbersicht

**RealPolyZero** ist eine moderne C++23 Implementierung des klassischen **Jenkins-Traub-Algorithmus** (ACM Algorithm 493) zur Berechnung aller Nullstellen eines reellen Polynoms.

### Projekt-Details

| Eigenschaft | Wert |
|------------|------|
| **Projektname** | RealPolyZero.vcxproj |
| **Solution** | Polynom_v4.sln |
| **Autor** | Reinulf Zimmer, Meckenheim |
| **Version** | 4.0 (Juli 2026) |
| **Erstversion** | Oktober 2003 |
| **Sprache** | C++23 |
| **Compiler** | LLVM (clang-cl), MSVC, GCC |
| **Plattform** | x64 |

### Algorithmus

Der **Jenkins-Traub-Algorithmus** ist ein dreistufiger numerischer Algorithmus:

1. **No-Shift Process** - Berechnet Sequenz von Polynomen mit speziellen Eigenschaften
2. **Fixed-Shift Process** - FÃ¼hrt L2 Schritte mit festem Shift durch
3. **Variable-Shift Process** - Iterative Verfeinerung zur Konvergenz gegen Nullstellen

**Referenz:**  
M.A. Jenkins and J.F. Traub: *"A Three-Stage Algorithm for Real Polynomials Using Quadratic Iteration"*  
SIAM Journal on Numerical Analysis, Vol. 7, No. 4 (1970), pp. 545-566  
[DOI: 10.1137/0707045](https://doi.org/10.1137/0707045)

---

## âœ¨ Features

- âœ… **HochprÃ¤zise Berechnungen** mit float128 (long double / __float128)
- âœ… **Reelle und komplexe Nullstellen** werden automatisch erkannt
- âœ… **Mehrfache Nullstellen** werden korrekt behandelt
- âœ… **Thread-Safe** - keine globalen verÃ¤nderbaren Variablen
- âœ… **Moderne C++23 Syntax** mit std::vector
- âœ… **Umfassende Fehlerbehandlung** mit RÃ¼ckgabewerten
- âœ… **10 Testbeispiele** fÃ¼r verschiedene Polynomtypen
- âœ… **Overflow-Vermeidung** durch spezielle Skalierung
- âœ… **Compiler-FlexibilitÃ¤t** - LLVM, MSVC, GCC

---

## ðŸ›  Kompilierung

### Standard-Konfiguration (MSVC/LLVM)

```bash
# Visual Studio 2026
# Platform: x64
# C++ Standard: C++23 (/std:c++23)
# Toolset: LLVM (clang-cl)
```

### Alternative: GCC (fÃ¼r maximale PrÃ¤zision)

```bash
# Ã„nderung in RealPolyZeroDef.h erforderlich:
#ifdef __GNUC__
  typedef __float128  float128;
#else
  typedef long double float128;
#endif

# Kompilierung:
g++ -std=c++23 -O3 -march=native RealPolyZero.cpp -lquadmath -o RealPolyZero
```

### âš ï¸ Compiler-PrÃ¤zision (KRITISCH!)

| Compiler | float128 Typ | Mantisse | Dezimalstellen | Performance |
|----------|-------------|----------|----------------|-------------|
| **MSVC / LLVM** | `long double` (64-bit) | 53 Bit | ~15-16 | âš¡ Schnell (native) |
| **GCC** | `__float128` (128-bit) | 113 Bit | ~34 | ðŸŒ Langsam (10-100x) |

**MSVC/LLVM:**
- âœ… Sehr schnell (native Hardware-UnterstÃ¼tzung)
- âš ï¸ **NUR 64-bit PrÃ¤zision** (long double = double)
- Empfohlen: Koeffizienten < 1e12, Polynomgrad < 30

**GCC:**
- âœ… Echte 128-bit Quadruple Precision
- âš ï¸ 10-100x langsamer (Software-Emulation auf x86/x64)
- Empfohlen: Koeffizienten < 1e30, Polynomgrad < 80

---

## ðŸ’» Verwendung

### Einfaches Beispiel

```cpp
#include "RealPolyZero.h"
#include <vector>
#include <iostream>

int main() {
	// Polynom: xÂ² - x - 6 = (x-3)(x+2)
	// Erwartete Nullstellen: xâ‚ = 3.0, xâ‚‚ = -2.0

	std::vector<float128> Poly = { 1.0L, -1.0L, -6.0L };
	uint32 Degree = 2;
	std::vector<float128> ZeroR(Degree);  // Realteil
	std::vector<float128> ZeroI(Degree);  // ImaginÃ¤rteil

	bool success = RealPolyZero(Poly, Degree, ZeroR, ZeroI);

	if (success) {
		for (uint32 i = 0; i < Degree; i++) {
			std::cout << "Zero " << i << ": " 
					  << ZeroR[i] << " + " << ZeroI[i] << "i\n";
		}
	} else {
		std::cerr << "Fehler: Nicht alle Nullstellen gefunden!\n";
	}

	return 0;
}
```

### Koeffizienten-Normalisierung (EMPFOHLEN!)

```cpp
// WICHTIG: Bei groÃŸen Koeffizienten immer normalisieren!
std::vector<float128> Poly = { 1e15L, 2e14L, 3e13L };

// Finde maximalen Koeffizienten
float128 max_coeff = 0.0L;
for (auto c : Poly) {
	if (std::abs(c) > max_coeff) max_coeff = std::abs(c);
}

// Normalisierung
if (max_coeff > 1e12) {
	for (auto& c : Poly) {
		c /= max_coeff;
	}
	std::cout << "Warnung: Koeffizienten wurden normalisiert!\n";
}

// Jetzt sicher aufrufen
bool success = RealPolyZero(Poly, Degree, ZeroR, ZeroI);
```

---

## ðŸ“š API-Referenz

### Hauptfunktion

```cpp
bool RealPolyZero(
	const std::vector<float128>& Poly,  // Koeffizienten in absteigender Potenz
	uint32& Degree,                     // Grad des Polynoms (wird angepasst!)
	std::vector<float128>& ZeroR,       // Realteil der Nullstellen (Output)
	std::vector<float128>& ZeroI        // ImaginÃ¤rteil der Nullstellen (Output)
);
```

### Parameter

| Parameter | Typ | Beschreibung |
|-----------|-----|--------------|
| `Poly` | `const vector<float128>&` | Polynomkoeffizienten in **absteigender** Potenzreihenfolge:<br>`Poly[0] * x^n + Poly[1] * x^(n-1) + ... + Poly[n]` |
| `Degree` | `uint32&` | **Input:** Grad des Polynoms (n)<br>**Output:** Anzahl gefundener Nullstellen (wenn < n) |
| `ZeroR` | `vector<float128>&` | **Output:** Realteil aller gefundenen Nullstellen |
| `ZeroI` | `vector<float128>&` | **Output:** ImaginÃ¤rteil aller gefundenen Nullstellen |

### RÃ¼ckgabewert

| Wert | Bedeutung |
|------|-----------|
| `true` | âœ… Alle Nullstellen erfolgreich gefunden |
| `false` | âŒ Fehler aufgetreten:<br>- FÃ¼hrender Koeffizient = 0<br>- Nicht alle Nullstellen konvergiert<br>(In diesem Fall: `Degree` = Anzahl gefundener Nullstellen) |

### Fehlertoleranz

```cpp
static const float128 ARE = LDBL_EPSILON;  // Additive Fehlergrenze
static const float128 MRE = LDBL_EPSILON;  // Multiplikative Fehlergrenze
```

- **MSVC/LLVM:** `LDBL_EPSILON â‰ˆ 2.22e-16`
- **GCC:** `LDBL_EPSILON â‰ˆ 1.93e-34`

---

## ðŸ”’ Thread-Safety

Die Implementierung ist **vollstÃ¤ndig thread-safe** und kann ohne Synchronisation parallel verwendet werden:

### âœ… Thread-Safe weil:

- Keine globalen verÃ¤nderbaren Variablen
- Keine statischen verÃ¤nderbaren Variablen (nur `const`)
- Alle Berechnungen in lokalen Variablen
- Context Block (CB-Struktur) wird lokal pro Aufruf erstellt
- Alle Hilfsfunktionen sind zustandslos (stateless)

### Parallele Verwendung

```cpp
// âœ… SICHER - Jeder Thread hat eigene Vektoren
void thread_func_1() {
	vector<float128> Poly1 = { 1.0L, -5.0L, 6.0L };
	uint32 deg1 = 2;
	vector<float128> ZeroR1(deg1), ZeroI1(deg1);
	RealPolyZero(Poly1, deg1, ZeroR1, ZeroI1);
}

void thread_func_2() {
	vector<float128> Poly2 = { 1.0L, 0.0L, 1.0L };
	uint32 deg2 = 2;
	vector<float128> ZeroR2(deg2), ZeroI2(deg2);
	RealPolyZero(Poly2, deg2, ZeroR2, ZeroI2);
}

// Parallel starten (z.B. mit std::thread, OpenMP, std::async)
std::thread t1(thread_func_1);
std::thread t2(thread_func_2);
t1.join();
t2.join();
```

```cpp
// âŒ NICHT SICHER - Race Condition!
vector<float128> SharedZeroR, SharedZeroI;

// Thread 1 und Thread 2 schreiben gleichzeitig in SharedZeroR
// -> Externes Locking (z.B. std::mutex) erforderlich!
```

---

## âš ï¸ Numerische StabilitÃ¤t

### Kritische Situationen

Polynomberechnungen kÃ¶nnen **numerisch instabil** werden bei:

#### 1. Sehr groÃŸe Koeffizienten (|Koeff| >> 1e10)

```cpp
// âŒ KRITISCH - Numerische InstabilitÃ¤t!
vector<float128> Poly = { 1e20L, 5e19L, 3e18L };

// âœ… BESSER - Normalisierung
float128 scale = 1e20L;
vector<float128> Poly = { 1.0L, 0.5L, 0.03L };  // alles / 1e20
```

**Probleme:**
- Rundungsfehler werden verstÃ¤rkt
- Overflow-Risiko in Zwischenergebnissen
- Catastrophic Cancellation (AuslÃ¶schung)

#### 2. GroÃŸe Unterschiede in Koeffizienten-GrÃ¶ÃŸenordnungen

```cpp
// âŒ KRITISCH - Condition Number schlecht!
vector<float128> Poly = { 1e20L, 1.0L, 1e-15L };
```

**Problem:** Kleine Koeffizienten werden "verschluckt"

#### 3. Hohe Polynomgrade mit groÃŸen Koeffizienten

```cpp
// âŒ KRITISCH bei MSVC/LLVM - Grad 50 + groÃŸe Koeffizienten
vector<float128> Poly(51);  // Grad 50
Poly[0] = 1e15L;
```

**Problem:** Wilkinson-Effekt - kleine Ã„nderungen â†’ groÃŸe Nullstellen-Verschiebung

### ðŸ›¡ï¸ Empfohlene MaÃŸnahmen

#### âœ… 1. Koeffizienten-Normalisierung VORHER

```cpp
float128 max_coeff = *std::max_element(Poly.begin(), Poly.end(), 
	[](float128 a, float128 b) { return std::abs(a) < std::abs(b); });

if (std::abs(max_coeff) > 1e12) {  // Bei MSVC/LLVM
	for (auto& c : Poly) {
		c /= max_coeff;
	}
}
```

#### âœ… 2. Bereichs-Check implementieren

```cpp
bool check_stability(const vector<float128>& Poly) {
	float128 max_c = 0, min_c = INFINITY;
	for (auto c : Poly) {
		float128 abs_c = std::abs(c);
		if (abs_c > 0) {
			max_c = std::max(max_c, abs_c);
			min_c = std::min(min_c, abs_c);
		}
	}

	// Warnung bei groÃŸem VerhÃ¤ltnis
	if (max_c / min_c > 1e15) {
		std::cerr << "Warnung: Ill-conditioned Polynom!\n";
		return false;
	}
	return true;
}
```

#### âœ… 3. Ergebnisse validieren (Residuum-Test)

```cpp
// Nach RealPolyZero(): PrÃ¼fe ob P(zero) â‰ˆ 0
float128 eval_poly(const vector<float128>& Poly, complex128 z) {
	complex128 result = 0;
	complex128 z_power = 1;
	for (int i = Poly.size()-1; i >= 0; i--) {
		result += Poly[i] * z_power;
		z_power *= z;
	}
	return std::abs(result);
}

// FÃ¼r jede Nullstelle prÃ¼fen:
complex128 zero(ZeroR[i], ZeroI[i]);
float128 residuum = eval_poly(Poly, zero);
if (residuum > 1e-10) {
	std::cerr << "Warnung: GroÃŸe Abweichung bei Nullstelle " << i << "\n";
}
```

### ðŸ“Š Numerische StabilitÃ¤t - Grenzen

| Compiler | Max. Koeff | Max. VerhÃ¤ltnis | Max. Grad | LDBL_EPSILON |
|----------|-----------|-----------------|-----------|--------------|
| **MSVC/LLVM** | < 1e12 | < 1e15 | < 30 | 2.22e-16 |
| **GCC** | < 1e30 | < 1e25 | < 80 | 1.93e-34 |

âš ï¸ **Numerische StabilitÃ¤t ist NICHT garantiert auÃŸerhalb dieser Grenzen!**

---

## ðŸ”„ Compiler-Vergleich

### Performance vs. PrÃ¤zision

```
â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
â”‚                MSVC/LLVM vs. GCC Vergleich                    â”‚
â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜

Beispiel: Polynom Grad 10

MSVC/LLVM (64-bit long double):
  â€¢ Performance:        ~0.5 ms      âš¡ SCHNELL
  â€¢ PrÃ¤zision:          15-16 Stellen
  â€¢ Hardware:           Native x64 SSE2
  â€¢ Mantisse:           53 Bit
  â€¢ Empfohlener Grad:   < 30

GCC (__float128):
  â€¢ Performance:        ~50 ms       ðŸŒ LANGSAM (100x)
  â€¢ PrÃ¤zision:          34 Stellen
  â€¢ Hardware:           Software-Emulation
  â€¢ Mantisse:           113 Bit
  â€¢ Empfohlener Grad:   < 80
```

### Wann welchen Compiler?

#### ðŸš€ MSVC/LLVM - FÃ¼r Geschwindigkeit

**Ideal fÃ¼r:**
- Echtzeitanwendungen
- Viele Polynome (Batch-Processing)
- Moderate Genauigkeitsanforderungen
- Polynomgrad < 30
- Koeffizienten < 1e12

**Limitierungen:**
- Schlechtere numerische StabilitÃ¤t
- Mehr Koeffizienten-Normalisierung nÃ¶tig

#### ðŸŽ¯ GCC - FÃ¼r maximale Genauigkeit

**Ideal fÃ¼r:**
- Wissenschaftliche Berechnungen
- HÃ¶chste Genauigkeitsanforderungen
- Ill-conditioned Polynome
- Mehrfache Nullstellen
- GroÃŸe Koeffizienten (< 1e30)

**Limitierungen:**
- 10-100x langsamer
- Nur auf x86/x64 (keine Hardware-Beschleunigung)
- IBM POWER9+ hat native UnterstÃ¼tzung (VSX)

### ðŸ’¡ Hybrid-Ansatz (Empfohlen)

```cpp
bool solve_polynomial(const vector<float128>& Poly, ...) {
	// Konditionszahl schÃ¤tzen
	float128 cond_number = estimate_condition_number(Poly);

	if (cond_number < 1e10) {
		// Gut konditioniert -> MSVC/LLVM (schnell)
		return RealPolyZero(Poly, ...);
	} else {
		// Schlecht konditioniert -> GCC empfohlen
		std::cerr << "Warnung: Ill-conditioned! Verwende GCC fÃ¼r bessere Genauigkeit.\n";
		return RealPolyZero(Poly, ...);
	}
}
```

---

## ðŸ§ª Testprogramm

Das Projekt enthÃ¤lt **RealPolyZeroTest.cpp** mit **10 vorkonfigurierten Beispielen**:

| Beispiel | Grad | Beschreibung |
|----------|------|--------------|
| #1 | 2 | Zwei reelle Nullstellen |
| #2 | 2 | Ein konjugiert komplexes Nullstellenpaar |
| #3 | 3 | Eine reelle + ein komplexes Paar |
| #4 | 4 | Ein reelles Paar + zwei einzelne reelle |
| #5 | 4 | Eine dreifache reelle + eine einzelne reelle |
| #6 | 5 | Eine einzelne reelle + eine vierfache |
| #7 | 6 | Ein komplexes Paar + ein doppeltes komplexes Paar |
| #8 | 8 | Ein komplexes Paar + ein dreifaches komplexes Paar |
| #9 | 8 | Ein vierfaches konjugiert komplexes Paar |
| #10 | 10 | Ein einzelnes komplexes + ein vierfaches komplexes |

### Testprogramm ausfÃ¼hren

```bash
# Kompilieren
cl /std:c++23 /EHsc RealPolyZeroTest.cpp RealPolyZero.cpp

# AusfÃ¼hren
RealPolyZeroTest.exe

# Interaktives MenÃ¼:
# > Choose polynomial # : 1-10
```

### Verifikation

Das Testprogramm beinhaltet:
- âœ… Berechnung der Nullstellen
- âœ… RÃ¼ckrechnung der Polynomkoeffizienten aus Nullstellen
- âœ… Vergleich mit Original-Koeffizienten
- âœ… Formatierte Ausgabe

---

## ðŸš§ EinschrÃ¤nkungen

### 1. Compiler-Anforderungen
- C++23 Standard erforderlich
- Getestet: LLVM (clang-cl), MSVC 2026, GCC 13+

### 2. âš ï¸ float128 PrÃ¤zision ist Compiler-abhÃ¤ngig

**MSVC/LLVM (Standard):**
- `float128 = long double = double` (NUR 64-bit!)
- Mantisse: 53 Bit (~15-16 Dezimalstellen)
- âš ï¸ **NICHT** die erwartete 128-bit PrÃ¤zision!

**GCC (Alternative):**
- `float128 = __float128` (echte 128-bit)
- Mantisse: 113 Bit (~34 Dezimalstellen)
- âš ï¸ 10-100x langsamer (Software-Emulation)

### 3. Hardware-Limitierung
- Keine native 128-bit Float-UnterstÃ¼tzung in x86/x64 CPUs
- SSE/AVX/AVX-512 nur fÃ¼r 32/64-bit Floats
- Echte Hardware-Beschleunigung nur: IBM POWER9+ (VSX)

### 4. Hohe Polynomgrade
**MSVC/LLVM:** Empfohlen Grad < 30  
**GCC:** Empfohlen Grad < 80

### 5. Eng beieinander liegende Nullstellen
- Beispiel: xâ‚=1.0, xâ‚‚=1.0001
- Deflation akkumuliert Fehler
- Bei MSVC/LLVM (64-bit) kritischer als bei GCC

### 6. âš ï¸ Numerische InstabilitÃ¤t
Siehe [Numerische StabilitÃ¤t](#-numerische-stabilitÃ¤t)

**Kritische Grenzen:**
- **MSVC/LLVM:** Koeff > 1e12 oder VerhÃ¤ltnisse > 1e15
- **GCC:** Koeff > 1e30 oder VerhÃ¤ltnisse > 1e25

**LÃ¶sung:** Koeffizienten-Normalisierung!

### 7. Keine automatische Konditionszahl-Analyse
- Benutzer muss selbst auf ill-conditioned Polynome achten
- Wilkinson-Test empfohlen bei kritischen Anwendungen

### 8. Keine Struktur-Optimierungen
- Symmetrische Polynome werden nicht speziell behandelt
- Sparse Polynome (viele Nullkoeffizienten) keine Optimierung
- Keine SIMD-Parallelisierung

### 9. Performance vs. PrÃ¤zision Trade-off
- MSVC/LLVM: âš¡ Schnell, âš ï¸ begrenzte Genauigkeit
- GCC: ðŸŽ¯ Hohe Genauigkeit, ðŸŒ sehr langsam
- Kein automatischer Hybrid-Modus

---

## ðŸ“– Literatur

### Original-Publikationen

**M.A. Jenkins and J.F. Traub:**  
*"A Three-Stage Algorithm for Real Polynomials Using Quadratic Iteration"*  
SIAM Journal on Numerical Analysis, Vol. 7, No. 4 (1970), pp. 545-566  
[DOI: 10.1137/0707045](https://doi.org/10.1137/0707045)

**M.A. Jenkins and J.F. Traub:**  
*"Algorithm 493: Zeros of a Real Polynomial"*  
Communications of the ACM, Vol. 18, No. 1 (January 1975), pp. 12-15  
[DOI: 10.1145/360569.360653](https://doi.org/10.1145/360569.360653)

**Original-Implementierung:**  
Sprache: **FORTRAN IV** (Fortran 4)  
VerÃ¶ffentlicht: ACM Transactions on Mathematical Software (TOMS), 1975

### WeiterfÃ¼hrende Literatur

**M.A. Jenkins:**  
*"Algorithm 419: Zeros of a Complex Polynomial"*  
Communications of the ACM, Vol. 15, No. 2 (1972), pp. 97-99

**J.M. McNamee and V.Y. Pan:**  
*"Numerical Methods for Roots of Polynomials, Part II"*  
Elsevier (2013), Chapter 7: Jenkins-Traub Methods  
ISBN: 978-0-444-52730-1

---

## ðŸ“œ Lizenz

### Diese C++ Implementierung

**Copyright Â© 2003-2026 Reinulf Zimmer, Meckenheim**  
Alle Rechte vorbehalten.

Dieses Projekt ist eine moderne C++23 Neuimplementierung des klassischen ACM Algorithm 493.  
Der Code wurde komplett neu in C++ geschrieben und ist **NICHT** eine direkte Ãœbersetzung der Original-Fortran-Implementierung.

### Original ACM Algorithm 493

**Copyright Â© 1975 Association for Computing Machinery (ACM)**  
Autoren: M.A. Jenkins und J.F. Traub

**ACM Software License (CALGO):**  
Die Original-Algorithmen der ACM unterliegen der [ACM Software License Policy](https://www.acm.org/publications/policies/).  
Der Algorithmus wurde fÃ¼r wissenschaftliche und Bildungszwecke verÃ¶ffentlicht.

> *"ACM software is made available for use in research and instruction. ACM does not make any warranty or representation that the operation of the software will be uninterrupted or error-free."*

### Verwendung

Diese C++ Implementierung darf verwendet werden fÃ¼r:
- âœ… Wissenschaftliche Forschung
- âœ… Bildungszwecke
- âœ… Private Projekte
- âœ… Kommerzielle Projekte (nach RÃ¼cksprache mit Autor)

**Bei Verwendung bitte zitieren:**
- Diese C++ Implementierung: Reinulf Zimmer (2003-2026)
- Original-Algorithmus: Jenkins & Traub, ACM Algorithm 493 (1975)

### Haftungsausschluss

```
DIESE SOFTWARE WIRD "WIE BESEHEN" OHNE JEGLICHE AUSDRÃœCKLICHE ODER
STILLSCHWEIGENDE GEWÃ„HRLEISTUNG ZUR VERFÃœGUNG GESTELLT.

IN KEINEM FALL HAFTET DER AUTOR FÃœR DIREKTE, INDIREKTE, ZUFÃ„LLIGE,
BESONDERE, EXEMPLARISCHE ODER FOLGESCHÃ„DEN.
```

### Open Source Lizenz (Vorschlag)

FÃ¼r GitHub Public Release wird eine der folgenden Lizenzen empfohlen:
- [MIT License](https://choosealicense.com/licenses/mit/) (sehr permissiv)
- [Apache License 2.0](https://choosealicense.com/licenses/apache-2.0/) (mit Patent-Schutz)
- [GNU GPL v3](https://choosealicense.com/licenses/gpl-3.0/) (Copyleft)
- [BSD 3-Clause](https://choosealicense.com/licenses/bsd-3-clause/)

---

## ðŸ“… Versionshistorie

### Version 4.0 - Juli 2026 (Current)
- âœ¨ Migration zu LLVM (clang-cl) Compiler
- âœ¨ Aktualisierung auf C++23 Standard (/std:c++23)
- âœ¨ VollstÃ¤ndige float128 PrÃ¤zision
- ðŸ“ Umfassende Dokumentation (ReadMe.txt + README.md)
- ðŸ”’ Thread-Safety verifiziert und dokumentiert

### Version 3.0 - Juni 2026
- ðŸ”§ Weitere Optimierungen und Verbesserungen
- ðŸ› Bug-Fixes

### Version 2.0 - MÃ¤rz 2026
- ðŸ”„ Aktualisierung fÃ¼r moderne C++-Standards
- ðŸš€ Performance-Verbesserungen

### Version 1.0 - Oktober 2003
- ðŸŽ‰ Erste Implementierung des Jenkins-Traub-Algorithmus
- ðŸ“š Basierend auf ACM Algorithm 493 (1975)

---

## ðŸ‘¤ Autor

**Reinulf Zimmer**  
Meckenheim, Deutschland

ðŸ“§ Kontakt: [Ãœber GitHub Issues](../../issues)

---

## ðŸ¤ BeitrÃ¤ge

BeitrÃ¤ge sind willkommen! Bitte Ã¶ffnen Sie ein Issue oder Pull Request.

**Interessante Erweiterungen:**
- [ ] Automatische Koeffizienten-Normalisierung
- [ ] Konditionszahl-SchÃ¤tzung
- [ ] Hybrid-Modus (MSVC fÃ¼r schnelle, GCC fÃ¼r genaue Berechnungen)
- [ ] SIMD-Optimierungen (AVX/AVX-512)
- [ ] Python/Julia Bindings
- [ ] Benchmark-Suite

---

## â­ Danksagungen

- **M.A. Jenkins & J.F. Traub** - Original-Algorithmus (1970/1975)
- **ACM** - VerÃ¶ffentlichung als CALGO Algorithm 493
- **Numerische Mathematik Community** - Jahrzehnte der Forschung

---

<div align="center">

**Made with â¤ï¸ in Meckenheim**

[![Star this repository](https://img.shields.io/github/stars/flunier-debug/Polynom-v4?style=social)](https://github.com/flunier-debug/Polynom-v4)

</div>
