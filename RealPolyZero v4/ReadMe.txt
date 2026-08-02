=============================================================================
						RealPolyZero Project
=============================================================================

Projektname    : RealPolyZero.vcxproj
Solution       : Polynom_v4.sln
Autor          : Reinulf Zimmer, Meckenheim, NRW, Deutschland
Version        : #1 (13. Oktober 2003)
				 #2 (05. März 2026)
				 #3 (12. Juni 2026)
				 #4 (12. Juli 2026)

=============================================================================
BESCHREIBUNG
=============================================================================

Dieses Projekt implementiert den ACM Algorithm 493: "Zeros of a Real 
Polynomial" von M.A. Jenkins und J.F. Traub (CACM 18, 1, 12-15, 1975).

Die Bibliothek berechnet die Nullstellen eines reellen Polynoms mit hoher 
Präzision unter Verwendung von float128 (long double) Arithmetik für alle 
Berechnungen einschließlich Skalierung, Fehlerschätzung und Iterationen.

=============================================================================
HAUPTFUNKTION
=============================================================================

bool RealPolyZero(
	const vector<float128>& Poly,     // Koeffizienten in absteigender Potenz
	uint32& Degree,                   // Grad des Polynoms
	vector<float128>& ZeroR,          // Realteil der Nullstellen
	vector<float128>& ZeroI);         // Imaginärteil der Nullstellen

Rückgabewert:
  - true  -> EXIT_SUCCESS (alle Nullstellen gefunden)
  - false -> EXIT_FAILURE (führender Koeffizient ist Null oder nicht alle
						   Nullstellen gefunden; in diesem Fall wird 
						   Degree auf die Anzahl gefundener Nullstellen
						   zurückgesetzt)

=============================================================================
DATEIEN IM PROJEKT
=============================================================================

Header-Dateien (.h):
--------------------
1. pch.h
   - Vorkompilierter Header für Microsoft-Bibliotheken
   - Verbessert die Build-Performance

2. RealPolyZero.h
   - Hauptheader mit Funktionsprototyp der RealPolyZero-Funktion
   - Deklariert die öffentliche Schnittstelle der Bibliothek
   - Enthält Dokumentation zum ACM Algorithm 493

3. RealPolyZeroDef.h
   - Typ-Definitionen und Konfigurationsmakros
   - Definiert Integer-Typen: int8, int16, int32, int64, int128
   - Definiert Unsigned-Typen: uint8, uint16, uint32, uint64, uint128
   - Definiert Float-Typen: float32, float64, float128
   - Definiert Complex-Typen: complex32, complex64, complex128
   - Definiert Valarray-Typen für verschiedene Datentypen
   - Prozessor-Feature-Makros: AVX2_NOT_ENABLED, AVX512_NOT_ENABLED
   - Compiler-Feature-Makros: DEBUG_MODE

Quellcode-Dateien (.cpp):
--------------------------
1. pch.cpp
   - Implementierungsdatei für vorkompilierten Header
   - Erforderlich für die Verwendung von vorkompilierten Headern

2. RealPolyZero.cpp (1159 Zeilen)
   - Hauptimplementierung des Jenkins-Traub-Algorithmus
   - Interne Hilfsfunktionen:

	 a) fxshfr() - Fixed Shift Routine
		Berechnet L2 fixed shift steps zur Konvergenz

	 b) quadit() - Quadratic Iteration
		Iterative Verfeinerung für quadratische Faktoren

	 c) realit() - Real Iteration
		Iterative Verfeinerung für reelle Nullstellen

	 d) calcsc() - Calculate Scalars
		Berechnet Skalare zur Vermeidung von Overflow

	 e) nextk() - Next K Polynomial
		Berechnet das nächste K-Polynom im Iterationsprozess

	 f) newest() - Newest Quadratic Coefficients
		Aktualisiert die Koeffizienten U und V des quadratischen Terms

	 g) quadsd() - Quadratic Synthetic Division
		Synthetische Division durch ein quadratisches Polynom
		Berechnet Polynom_Q = Polynom_P / (Z² + U*Z + V)

	 h) quad() - Quadratic Formula
		Berechnet die Nullstellen einer quadratischen Gleichung
		Verwendet modifizierte quadratische Formel zur Overflow-Vermeidung

   - Statische Konstanten:
	 ARE = LDBL_EPSILON  (Limit für additive Operationen)
	 MRE = LDBL_EPSILON  (Limit für multiplikative Operationen)

   - Kontext-Struktur (CB):
	 Vektoren: P, QP, K, QK
	 Skalare: U, V, A, B, C, D, A1, A3, A7, E, F, G, H

3. RealPolyZeroTest.cpp (285 Zeilen)
   - Testprogramm mit 10 vorkonfigurierten Beispielen
   - Beispiele decken ab:
	 * Beispiel #1:  Grad 2 - zwei reelle Nullstellen
	 * Beispiel #2:  Grad 2 - ein konjugiert komplexes Nullstellenpaar
	 * Beispiel #3:  Grad 3 - eine reelle + ein komplexes Paar
	 * Beispiel #4:  Grad 4 - ein reelles Paar + zwei einzelne reelle
	 * Beispiel #5:  Grad 4 - eine dreifache reelle + eine einzelne reelle
	 * Beispiel #6:  Grad 5 - eine einzelne reelle + eine vierfache
	 * Beispiel #7:  Grad 6 - ein komplexes Paar + ein doppeltes komplexes Paar
	 * Beispiel #8:  Grad 8 - ein komplexes Paar + ein dreifaches komplexes Paar
	 * Beispiel #9:  Grad 8 - ein vierfaches konjugiert komplexes Paar
	 * Beispiel #10: Grad 10 - ein einzelnes komplexes + ein vierfaches komplexes

   - Hilfsfunktionen:
	 a) CheckPoly() - Rekonstruiert Polynom aus gefundenen Nullstellen
					  zur Verifikation der Ergebnisse

	 b) DisplayVector() - Formatierte Ausgabe von Vektoren
						  Unterstützt reelle und komplexe Zahlen

=============================================================================
KOMPILIERUNG
=============================================================================

Standard-Konfiguration (aktuell):
----------------------------------
Compiler       : LLVM (clang-cl)
C++-Standard   : C++23 (/std:c++23)
Plattform      : x64
Präzision      : float128 = long double (⚠ NUR 64-bit bei MSVC/LLVM!)

Hinweis: Der Code ist für C++23 mit dem LLVM-Compiler optimiert.

⚠ WICHTIG - float128 Präzision ist COMPILER-ABHÄNGIG:

  MSVC / LLVM (clang-cl) - Standard in diesem Projekt:
  -----------------------------------------------------
  - typedef long double  float128
  - Präzision: 64-bit (double Precision)
  - Mantisse: 53 Bit (~15-16 Dezimalstellen)
  - LDBL_EPSILON = 2.22e-16
  - Performance: ⚡ SCHNELL (native Hardware-Unterstützung)
  - Numerische Stabilität: ⚠ LIMITIERT
  - Empfohlene Limits: Koeff < 1e12, Grad < 30

  Alternative: GCC (GNU Compiler Collection):
  -------------------------------------------
  - typedef __float128  float128
  - Präzision: 128-bit (Quadruple Precision)
  - Mantisse: 113 Bit (~34 Dezimalstellen)
  - LDBL_EPSILON = 1.93e-34
  - Performance: 🐌 LANGSAM (10-100x, Software-Emulation)
  - Numerische Stabilität: ✓ EXZELLENT
  - Mögliche Limits: Koeff < 1e30, Grad < 80

  Kompilierung mit GCC (für maximale Präzision):

    Änderung in RealPolyZeroDef.h erforderlich:

    #ifdef __GNUC__
      typedef __float128  float128;
    #else
      typedef long double float128;
    #endif

    GCC Compiler-Flags:
    g++ -std=c++23 -O3 -march=native RealPolyZero.cpp -lquadmath

    Hinweis: -lquadmath linkt die GCC Quadmath-Bibliothek

  C++23 std::float128_t (optional, meist nicht verfügbar):
  ---------------------------------------------------------
  - Standardisiert in C++23, aber optional
  - MSVC 2026: ✗ NICHT verfügbar
  - GCC 13+:   ✓ Verfügbar (wenn Hardware unterstützt)
  - Clang 16+: ✓ Teilweise verfügbar
  - Dieser Code nutzt es NICHT (Kompatibilitätsgründe)

=============================================================================
VERWENDUNG
=============================================================================

Beispiel:

	#include "RealPolyZero.h"
	#include <vector>

	// Polynom: x² - x - 6 = (x-3)(x+2)
	// Erwartete Nullstellen: x₁ = 3.0, x₂ = -2.0

	vector<float128> Poly = { 1.0L, -1.0L, -6.0L };
	uint32 Degree = 2;
	vector<float128> ZeroR(Degree);
	vector<float128> ZeroI(Degree);

	bool success = RealPolyZero(Poly, Degree, ZeroR, ZeroI);

	if (success) {
		// Nullstellen in ZeroR (Realteil) und ZeroI (Imaginärteil)
		for (uint32 i = 0; i < Degree; i++) {
			cout << "Zero " << i << ": " 
				 << ZeroR[i] << " + " << ZeroI[i] << "i\n";
		}
	}

=============================================================================
ALGORITHMUS-DETAILS
=============================================================================

Der Jenkins-Traub-Algorithmus ist ein dreistufiger Algorithmus:

Stufe 1: No-Shift Process
  - Berechnet eine Sequenz von Polynomen mit speziellen Eigenschaften
  - Vermeidet Overflow durch sorgfältige Normalisierung

Stufe 2: Fixed-Shift Process
  - Führt L2 Schritte mit festem Shift durch
  - Erzeugt ein Polynom, das für die Variable-Shift-Phase geeignet ist

Stufe 3: Variable-Shift Process
  - Iterative Verfeinerung zur Konvergenz gegen Nullstellen
  - Unterstützt sowohl reelle als auch komplexe Nullstellen
  - Quadratische Deflation für gefundene Nullstellen

Besonderheiten der Implementierung:
  - Alle Berechnungen nutzen float128 für maximale Präzision
  - Spezielle Overflow-Vermeidung bei der quadratischen Formel
  - Synthetische Division durch quadratische Polynome
  - Automatische Behandlung mehrfacher Nullstellen

=============================================================================
TESTPROGRAMM
=============================================================================

Das Testprogramm (RealPolyZeroTest.cpp) bietet ein interaktives Menü:

1. Wählen Sie ein Beispiel (1-10)
2. Das Programm berechnet die Nullstellen
3. Ausgabe der gefundenen Nullstellen
4. Verifikation durch Rückrechnung der Polynomkoeffizienten

Testbeispiele umfassen:
  - Reelle Nullstellen (einfach und mehrfach)
  - Konjugiert komplexe Nullstellenpaare
  - Gemischte reelle und komplexe Nullstellen
  - Mehrfache komplexe Nullstellen

=============================================================================
GENAUIGKEIT UND FEHLERBEHANDLUNG
=============================================================================

Fehlertoleranz:
  - ARE = LDBL_EPSILON (ca. 1.08e-19 für 80-bit long double)
  - MRE = LDBL_EPSILON (ca. 1.08e-19 für 80-bit long double)

Fehlerbehandlung:
  - Rückgabe false bei führendem Koeffizient = 0
  - Rückgabe false wenn nicht alle Nullstellen gefunden
  - Parameter Degree wird auf Anzahl gefundener Nullstellen gesetzt

⚠ WARNUNG - NUMERISCHE INSTABILITÄT:

  Polynomberechnungen können numerisch INSTABIL werden bei:

  1. SEHR GROSSE KOEFFIZIENTEN (|Koeff| >> 1e10):
     - Rundungsfehler werden verstärkt
     - Overflow-Risiko in Zwischenergebnissen
     - Auslöschung (Catastrophic Cancellation) möglich

  2. GROSSE UNTERSCHIEDE in Koeffizienten-Größenordnungen:
     - Beispiel: Poly = {1e20, 1.0, 1e-15, ...}
     - Kleine Koeffizienten werden "verschluckt"
     - Condition Number verschlechtert sich dramatisch

  3. HOHE POLYNOMGRADE (Grad > 50) mit großen Koeffizienten:
     - Akkumulation von Rundungsfehlern
     - Wilkinson-Effekt: kleine Änderungen -> große Nullstellen-Verschiebung

  EMPFOHLENE MASSNAHMEN:

  ► Koeffizienten-Normalisierung VORHER:
    - Skaliere Polynom: teile alle Koeffizienten durch max(|Koeff|)
    - Beispiel: Poly = {1e15, 2e14, 3e13} -> {10.0, 2.0, 0.3}

  ► Bereichs-Check implementieren:
    float128 max_coeff = max(abs(Poly[i]));
    if (max_coeff > 1e12) { /* Warnung oder Skalierung */ }

  ► Nach der Berechnung: Ergebnisse validieren
    - Setze Nullstellen zurück in Polynom ein
    - Prüfe Residuum: |P(zero)| sollte << 1e-10 sein

  ► Konditionszahl berücksichtigen:
    - Ill-conditioned Polynome: Grad > 20 UND große Koeffizienten
    - Erwäge alternative Methoden (Eigenwert-Methode, Companion Matrix)

  Numerische Stabilität ist NICHT garantiert für:
  - Koeffizienten > 1e15
  - Koeffizienten-Verhältnisse > 1e20
  - Polynomgrad > 100 mit schlecht konditionierten Koeffizienten

⚠ COMPILER-ABHÄNGIGE PRÄZISION (KRITISCH!):

  LLVM (clang-cl) + Microsoft Visual C++ Compiler:
  ------------------------------------------------
  typedef long double  float128;  // FALSCH: nur 64-bit!

  ⚠ Problem: long double == double (beide 64-bit IEEE 754)
    - Mantisse: 53 Bit (~15-16 Dezimalstellen Präzision)
    - Exponent: 11 Bit (Bereich: ±10^308)
    - KEINE echte 128-bit Präzision!
    - LDBL_EPSILON ≈ 2.22e-16 (nicht 1.08e-19!)

  ⚠ Konsequenz für numerische Stabilität:
    - Deutlich SCHLECHTERE Genauigkeit als erwartet
    - Rundungsfehler akkumulieren schneller
    - Kritische Grenze schon bei Koeffizienten > 1e12 (statt 1e15)
    - Maximaler sicherer Polynomgrad: ~30 (statt 50)

  C++23 Standard (optional):
  --------------------------
  std::float128_t  // Optional, meist NICHT verfügbar in MSVC/LLVM

  ⚠ Diese Implementierung nutzt NICHT std::float128_t!
    - Grund: Keine Unterstützung in MSVC 2026
    - Typedef float128 = long double (64-bit)


  GCC (GNU Compiler Collection) - BESSERE ALTERNATIVE:
  -----------------------------------------------------
  typedef __float128  float128;  // Echte 128-bit Quadruple Precision!

  ✓ Vorteile mit GCC:
    - Mantisse: 113 Bit (~34 Dezimalstellen Präzision)
    - Exponent: 15 Bit (Bereich: ±10^4932)
    - DEUTLICH bessere numerische Stabilität
    - Sichere Koeffizienten bis 1e30
    - Höhere Polynomgrade möglich (Grad < 80)
    - Geringere Fehlerakkumulation bei Iterationen

  ✗ Nachteile mit GCC:
    - ⚠ DEUTLICH LANGSAMER (Faktor 10-100x)
    - Grund: x86/x64 Hardware hat KEINE nativen 128-bit Float-Instruktionen
    - Alle Operationen werden in Software emuliert
    - SSE/AVX helfen NICHT (nur für 32/64-bit Floats)
    - Keine SIMD-Parallelisierung möglich

  Performance-Vergleich (typisch für Grad-10-Polynom):

    MSVC/LLVM (64-bit long double):  ~0.5 ms  ⚡ SCHNELL
    GCC (__float128 emuliert):       ~50 ms   🐌 LANGSAM (100x)

  EMPFEHLUNG - Compiler-Wahl:

    ► Für GESCHWINDIGKEIT + moderate Genauigkeit:
      -> LLVM/MSVC mit 64-bit long double
      -> Aber: Koeffizienten < 1e12, Grad < 30
      -> Unbedingt Koeffizienten-Normalisierung!

    ► Für MAXIMALE GENAUIGKEIT + numerische Stabilität:
      -> GCC mit __float128 (Quadruple Precision)
      -> Aber: 10-100x langsamer
      -> Sinnvoll bei kritischen wissenschaftlichen Berechnungen
      -> Hardware-Beschleunigung: Nur auf IBM POWER9+ (VSX)

    ► Kompromiss - HYBRID-Ansatz:
      -> MSVC für "normale" Polynome (schnell)
      -> GCC für ill-conditioned Polynome (genau)
      -> Automatische Auswahl basierend auf Konditionszahl

=============================================================================
THREAD-SAFETY
=============================================================================

Die Implementierung ist THREAD-SAFE und kann sicher in multi-threaded 
Umgebungen verwendet werden:

✓ THREAD-SAFE weil:
  - Keine globalen veränderbaren Variablen vorhanden
  - Keine statischen veränderbaren Variablen (nur const-Konstanten)
  - Alle Berechnungen erfolgen in lokalen Variablen
  - Die CB-Struktur (Context Block) wird lokal pro Aufruf erstellt
  - Alle Hilfsfunktionen sind zustandslos (stateless)
  - Keine shared mutable state zwischen Funktionsaufrufen

Verwendung in Multi-Threading:

  Sicher (jeder Thread hat eigene Vektoren):

    // Thread 1
    vector<float128> Poly1 = { ... };
    vector<float128> ZeroR1, ZeroI1;
    RealPolyZero(Poly1, deg1, ZeroR1, ZeroI1);

    // Thread 2 (parallel)
    vector<float128> Poly2 = { ... };
    vector<float128> ZeroR2, ZeroI2;
    RealPolyZero(Poly2, deg2, ZeroR2, ZeroI2);

  NICHT sicher (shared Vektoren ohne Synchronisation):

    vector<float128> SharedZeroR, SharedZeroI;

    // Thread 1 und Thread 2 greifen gleichzeitig auf SharedZeroR zu
    // -> Race Condition! Externe Synchronisation erforderlich

Empfehlung für parallele Verarbeitung:
  - Jeder Thread sollte eigene vector-Instanzen verwenden
  - Keine Synchronisationsmechanismen (Mutex, Lock) erforderlich
  - Ideal für parallele Berechnung mehrerer Polynome
  - OpenMP, std::thread, std::async können sicher verwendet werden

=============================================================================
BEKANNTE EINSCHRÄNKUNGEN
=============================================================================

1. Compiler-Anforderungen:
   - C++23 Standard erforderlich
   - Getestet mit LLVM (clang-cl) und MSVC
   - Alternativ: GCC für höhere Präzision

2. ⚠ KRITISCH - float128 Präzision ist COMPILER-ABHÄNGIG:

   MSVC / LLVM (Standard-Konfiguration):
   - float128 = long double = double (NUR 64-bit!)
   - Mantisse: 53 Bit (~15-16 Dezimalstellen)
   - ⚠ NICHT die erwartete 128-bit Präzision!
   - Sichere Limits: Koeff < 1e12, Grad < 30

   GCC (für maximale Präzision):
   - float128 = __float128 (echte 128-bit)
   - Mantisse: 113 Bit (~34 Dezimalstellen)
   - ⚠ ABER: 10-100x langsamer (Software-Emulation)
   - Erweiterte Limits: Koeff < 1e30, Grad < 80

   Siehe Abschnitt "KOMPILIERUNG" für Details!

3. Hardware-Limitierung (x86/x64):
   - Keine native 128-bit Float-Unterstützung in x86/x64 CPUs
   - SSE/AVX/AVX-512 unterstützen nur 32/64-bit Floats
   - GCC __float128: komplett in Software emuliert (langsam)
   - Echte Hardware-Unterstützung nur auf: IBM POWER9+ (VSX), ARM64 (teilweise)

4. Für sehr hohe Polynomgrade (>100) kann die Konvergenz langsam sein
   - Iterations-Anzahl steigt überproportional
   - MSVC/LLVM: Empfohlen Grad < 30 (wegen 64-bit Präzision)
   - GCC: Empfohlen Grad < 80 (mit 128-bit Präzision)

5. Eng beieinander liegende Nullstellen führen zu Genauigkeitsproblemen
   - Beispiel: Nullstellen bei x₁=1.0, x₂=1.0001
   - Deflation akkumuliert Fehler
   - Mehrfache Nullstellen sind besonders problematisch
   - Bei MSVC/LLVM (64-bit) noch kritischer als bei GCC (128-bit)

6. ⚠ NUMERISCHE INSTABILITÄT bei großen Koeffizienten:
   - Siehe Abschnitt "GENAUIGKEIT UND FEHLERBEHANDLUNG"
   - MSVC/LLVM: KRITISCH bei Koeff > 1e12 oder Verhältnissen > 1e15
   - GCC: KRITISCH bei Koeff > 1e30 oder Verhältnissen > 1e25
   - LÖSUNG: IMMER Koeffizienten-Normalisierung vor dem Aufruf!

7. Keine automatische Konditionszahl-Analyse
   - Benutzer muss selbst auf ill-conditioned Polynome achten
   - Empfehlung: Wilkinson-Test bei kritischen Anwendungen
   - Besonders wichtig bei MSVC/LLVM (geringere Präzision)

8. Keine spezielle Behandlung von Polynomen mit spezieller Struktur
   - Symmetrische Polynome könnten effizienter behandelt werden
   - Sparse Polynome (viele Null-Koeffizienten) nutzen keine Optimierung
   - Keine Ausnutzung von SIMD-Parallelisierung (AVX/AVX-512)

9. Performance vs. Präzision Trade-off:
   - MSVC/LLVM: ⚡ Schnell, aber ⚠ begrenzte Genauigkeit
   - GCC: 🎯 Hohe Genauigkeit, aber 🐌 sehr langsam
   - Kein automatischer Hybrid-Modus implementiert

=============================================================================
LITERATUR
=============================================================================

Original-Publikationen:
------------------------

M.A. Jenkins and J.F. Traub:
"A Three-Stage Algorithm for Real Polynomials Using Quadratic Iteration"
SIAM Journal on Numerical Analysis, Vol. 7, No. 4 (1970), pp. 545-566
DOI: 10.1137/0707045

M.A. Jenkins and J.F. Traub:
"Algorithm 493: Zeros of a Real Polynomial"
Communications of the ACM, Vol. 18, No. 1 (January 1975), pp. 12-15
DOI: 10.1145/360569.360653

Original-Implementierung:
--------------------------
Sprache: FORTRAN IV (Fortran 4)
Veröffentlicht: ACM Transactions on Mathematical Software (TOMS)
Jahr: 1975

Weiterführende Literatur:
-------------------------

M.A. Jenkins:
"Algorithm 419: Zeros of a Complex Polynomial"
Communications of the ACM, Vol. 15, No. 2 (1972), pp. 97-99

J.M. McNamee and V.Y. Pan:
"Numerical Methods for Roots of Polynomials, Part II"
Elsevier (2013), Chapter 7: Jenkins-Traub Methods
ISBN: 978-0-444-52730-1

=============================================================================
LIZENZ UND COPYRIGHT
=============================================================================

Diese C++ Implementierung:
---------------------------
Copyright © 2003-2026 Reinulf Zimmer, Meckenheim, NRW, Deutschland
Alle Rechte vorbehalten.

Dieses Projekt ist eine moderne C++23 Neuimplementierung des klassischen
ACM Algorithm 493. Der Code wurde komplett neu in C++ geschrieben und ist
NICHT eine direkte Übersetzung der Original-Fortran-Implementierung.

Original ACM Algorithm 493:
----------------------------
Copyright © 1975 Association for Computing Machinery (ACM)
Autoren: M.A. Jenkins und J.F. Traub

ACM Software License (Collected Algorithms from ACM - CALGO):
--------------------------------------------------------------
Die Original-Algorithmen der ACM (CALGO) unterliegen der ACM Software
License Policy. Der Algorithmus wurde für wissenschaftliche und 
Bildungszwecke veröffentlicht.

ACM Policy Statement (https://www.acm.org/publications/policies/):
"ACM software is made available for use in research and instruction.
ACM does not make any warranty or representation that the operation of
the software will be uninterrupted or error-free."

Hinweise zur Verwendung:
-------------------------
Diese C++ Implementierung darf frei verwendet werden für:
  ✓ Wissenschaftliche Forschung
  ✓ Bildungszwecke
  ✓ Private und kommerzielle Projekte (nach Rücksprache mit Autor)

Bei Verwendung bitte zitieren:
  - Diese C++ Implementierung: Reinulf Zimmer (2003-2026)
  - Original-Algorithmus: Jenkins & Traub, ACM Algorithm 493 (1975)

HAFTUNGSAUSSCHLUSS:
-------------------
DIESE SOFTWARE WIRD "WIE BESEHEN" OHNE JEGLICHE AUSDRÜCKLICHE ODER
STILLSCHWEIGENDE GEWÄHRLEISTUNG ZUR VERFÜGUNG GESTELLT, EINSCHLIESSLICH,
ABER NICHT BESCHRÄNKT AUF DIE STILLSCHWEIGENDE GEWÄHRLEISTUNG DER
MARKTGÄNGIGKEIT UND EIGNUNG FÜR EINEN BESTIMMTEN ZWECK.

IN KEINEM FALL HAFTET DER AUTOR FÜR DIREKTE, INDIREKTE, ZUFÄLLIGE,
BESONDERE, EXEMPLARISCHE ODER FOLGESCHÄDEN (EINSCHLIESSLICH VERLUST VON
DATEN ODER GEWINNEN), DIE SICH AUS DER NUTZUNG ODER UNMÖGLICHKEIT DER
NUTZUNG DIESER SOFTWARE ERGEBEN.

Hinweis für GitHub Public Release:
-----------------------------------
Für die Veröffentlichung als Open Source wird empfohlen, eine der
folgenden Standard-Lizenzen hinzuzufügen:
  - MIT License (sehr permissiv)
  - Apache License 2.0 (mit Patent-Schutz)
  - GNU GPL v3 (Copyleft)
  - BSD 3-Clause License

Siehe: https://choosealicense.com/

=============================================================================
KONTAKT
=============================================================================

Autor:  Reinulf Zimmer
Ort:    53340 Meckenheim, NRW, Deutschland
E-Mail: flunier@t-online.de

=============================================================================
VERSIONS-HISTORIE
=============================================================================

Version #1 - 13. Oktober 2003
  - Erste Implementierung des Jenkins-Traub-Algorithmus

Version #2 - 05. März 2026
  - Aktualisierung für moderne C++-Standards

Version #3 - 12. Juni 2026
  - Weitere Optimierungen und Verbesserungen

Version #4 - 12. Juli 2026
  - Migration zu LLVM (clang-cl) Compiler
  - Aktualisierung auf C++23 Standard (/std:c++23)
  - Vollständige Nutzung von float128 Präzision

=============================================================================
