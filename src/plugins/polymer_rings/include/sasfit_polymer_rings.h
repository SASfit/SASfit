/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_POLYMER_RINGS_H
#define SASFIT_PLUGIN_POLYMER_RINGS_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_polymer_rings.h
 * Public available functions and descriptions of the polymer_rings plugin.
 */

/**
 * \def sasfit_polymer_rings_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_polymer_rings_EXPORTS)
	#ifdef sasfit_polymer_rings_DLLEXP
	#undef sasfit_polymer_rings_DLLEXP
	#endif
	#define sasfit_polymer_rings_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_polymer_rings_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_polymer_rings_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_ringpolymerCasassa ################ */
/** 
 * \defgroup ff_ringpolymerCasassa RingPolymerCasassa
 * \ingroup ff_polymer_rings
 *
 * \brief Gaussian ring polymer (Casassa 1965): I = I0 sqrt(2)/u D(u/sqrt(2)), u = q Rg, D Dawson function
 *
 * Flexible ring of N segments with Gaussian statistics (theta solvent): two points a contour fraction x apart
 * have <r^2> = N b^2 x(1-x), Rg^2 = N b^2/12. The form factor is
 * I(q) = I0 P_1r(u) = sqrt(2)/u D(u/sqrt(2)),  u = q Rg  (D: Dawson function),
 * I = I0 (1 - q^2 Rg^2/3) at small q and I -> I0/(q Rg)^2 at large q: the Kratky plateau q^2 Rg^2 I/I0 -> 1 is
 * half that of a linear chain (2), the q^-2 tail the same as for a chain of the same N. No _f or _v function.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg of the ring</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_ringpolymerCasassa
 *
 * \sa sasfit_polymer_rings.h, ff_polymer_rings
 */
sasfit_polymer_rings_DLLEXP scalar sasfit_ff_ringpolymerCasassa(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ringpolymerCasassa
 *
 * \sa sasfit_polymer_rings.h, ff_polymer_rings
 */
sasfit_polymer_rings_DLLEXP scalar sasfit_ff_ringpolymerCasassa_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ringpolymerCasassa
 *
 * \sa sasfit_polymer_rings.h, ff_polymer_rings
 */
sasfit_polymer_rings_DLLEXP scalar sasfit_ff_ringpolymerCasassa_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_ringpolymerCasassa ################ */

/* ################ start ff_ringpolymerBZ ################ */
/** 
 * \defgroup ff_ringpolymerBZ RingPolymerBZ
 * \ingroup ff_polymer_rings
 *
 * \brief Ring polymer with excluded volume, Bloomfield-Zimm model of the segment distances
 *
 * Ring with excluded volume, epsilon = 2 nu - 1: with the mean square distance r^2(x) of two points a contour
 * fraction x apart, P(q) = 2 int_0^1 (1-x) exp(-q^2 r^2(x)/6) dx = 2 int_0^(1/2) exp(-mu s(x)) dx,
 * r^2(x) ~ s(x) = (x(1-x))^(1+eps)/((1-x)^(1+eps) + x^(1+eps)) (the two arcs between the points act as two
 * parallel paths; Bloomfield & Zimm 1966, Bensafi et al. 2000), mu = q^2 Rg^2/(6 K),
 * K = int_0^1 (1-x) s(x) dx (numerically). nu = 1/2 is the Casassa ring. The integral is cut where
 * mu s(x) > 90 (large q Rg). Since 2026-12-13 the scratch values are kept in a local copy of the parameters
 * (reentrant). No _f or _v function.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg of the ring</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu = (1+epsilon)/2</td>
 *       <td>Flory exponent nu = (1+epsilon)/2 (1/2 theta, 0.588 good solvent)</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_ringpolymerBZ
 *
 * \sa sasfit_polymer_rings.h, ff_polymer_rings
 */
sasfit_polymer_rings_DLLEXP scalar sasfit_ff_ringpolymerBZ(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ringpolymerBZ
 *
 * \sa sasfit_polymer_rings.h, ff_polymer_rings
 */
sasfit_polymer_rings_DLLEXP scalar sasfit_ff_ringpolymerBZ_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ringpolymerBZ
 *
 * \sa sasfit_polymer_rings.h, ff_polymer_rings
 */
sasfit_polymer_rings_DLLEXP scalar sasfit_ff_ringpolymerBZ_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_ringpolymerBZ ################ */

/* ################ start ff_ringpolymerBMB ################ */
/** 
 * \defgroup ff_ringpolymerBMB RingPolymerBMB
 * \ingroup ff_polymer_rings
 *
 * \brief Ring polymer with excluded volume, r^2(x) ~ (x(1-x))^(2 nu) (Bensafi, Maschke & Benmouna 2000)
 *
 * Ring with excluded volume, epsilon = 2 nu - 1: with the mean square distance r^2(x) of two points a contour
 * fraction x apart, P(q) = 2 int_0^1 (1-x) exp(-q^2 r^2(x)/6) dx = 2 int_0^(1/2) exp(-mu s(x)) dx,
 * r^2(x) ~ (x(1-x))^(1+eps) (semi-empirical, Bensafi et al. 2000), mu = q^2 Rg^2/(6 K),
 * K = B(2+eps, 3+eps) = Gamma(2+eps) Gamma(3+eps)/Gamma(5+2 eps). nu = 1/2 is the Casassa ring; at large q
 * I ~ q^(-1/nu). Identical to the FloryLoop sub-unit of pySEBpolymers. The integral is cut where mu s(x) > 45.
 * Since 2026-12-13 the scratch values are kept in a local copy of the parameters (reentrant). No _f or _v function.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg of the ring</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu = (1+epsilon)/2</td>
 *       <td>Flory exponent nu = (1+epsilon)/2 (1/2 theta, 0.588 good solvent)</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_ringpolymerBMB
 *
 * \sa sasfit_polymer_rings.h, ff_polymer_rings
 */
sasfit_polymer_rings_DLLEXP scalar sasfit_ff_ringpolymerBMB(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ringpolymerBMB
 *
 * \sa sasfit_polymer_rings.h, ff_polymer_rings
 */
sasfit_polymer_rings_DLLEXP scalar sasfit_ff_ringpolymerBMB_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ringpolymerBMB
 *
 * \sa sasfit_polymer_rings.h, ff_polymer_rings
 */
sasfit_polymer_rings_DLLEXP scalar sasfit_ff_ringpolymerBMB_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_ringpolymerBMB ################ */

/* ################ start ff_mmemberedtwistedring ################ */
/** 
 * \defgroup ff_mmemberedtwistedring mMemberedTwistedRing
 * \ingroup ff_polymer_rings
 *
 * \brief Ring twisted into a chain of m Gaussian loops (Burchard, Michel & Trappe 1996)
 *
 * A ring twisted m-1 times forms a linear sequence of m loops, each joined to the next at two opposite points.
 * With the Casassa form factor P_1r of one loop (P_1r(u) = sqrt(2)/u D(u/sqrt(2)),  u = q Rg  (D: Dawson function),
 * Rg = Rg,1r of one loop) and the factor exp(-q^2 Rg^2/2) for the distance of two opposite points of a loop:
 * P_m = P_1r/m + 2/m^2 P_1r^2 sum_{j=1}^{m-1} (m-j) exp(-q^2 Rg^2 (j-1)/2).
 * Non-integer m: linear interpolation between floor(m) and floor(m)+1. No _f or _v function.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg,1r</td>
 *       <td>radius of gyration Rg,1r of one loop</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b m</td>
 *       <td>number m of loops (m >= 1)</td>
 *       <td>(default=3)</td>
 *       <td>[1;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_mmemberedtwistedring
 *
 * \sa sasfit_polymer_rings.h, ff_polymer_rings
 */
sasfit_polymer_rings_DLLEXP scalar sasfit_ff_mmemberedtwistedring(scalar q, sasfit_param * p);

/**
 * \ingroup ff_mmemberedtwistedring
 *
 * \sa sasfit_polymer_rings.h, ff_polymer_rings
 */
sasfit_polymer_rings_DLLEXP scalar sasfit_ff_mmemberedtwistedring_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_mmemberedtwistedring
 *
 * \sa sasfit_polymer_rings.h, ff_polymer_rings
 */
sasfit_polymer_rings_DLLEXP scalar sasfit_ff_mmemberedtwistedring_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_mmemberedtwistedring ################ */

/* ################ start ff_daisylikering ################ */
/** 
 * \defgroup ff_daisylikering DaisyLikeRing
 * \ingroup ff_polymer_rings
 *
 * \brief m Gaussian rings joined at one common point (daisy-like structure, Burchard, Michel & Trappe 1996)
 *
 * m Casassa rings (petals) joined at one point: P_m = [P_1r + (m-1) P_1r^2]/m, P_1r(u) = sqrt(2)/u D(u/sqrt(2)),  u = q Rg  (D: Dawson function),
 * Rg = Rg,1r of one ring (for a ring the amplitude about any of its points equals P_1r). Identical to a star of
 * m GaussianLoop sub-units in pySEBpolymers. Non-integer m: linear interpolation between floor(m) and floor(m)+1.
 * No _f or _v function.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg,1r</td>
 *       <td>radius of gyration Rg,1r of one ring</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b m</td>
 *       <td>number m of rings (m >= 1)</td>
 *       <td>(default=3)</td>
 *       <td>[1;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_daisylikering
 *
 * \sa sasfit_polymer_rings.h, ff_polymer_rings
 */
sasfit_polymer_rings_DLLEXP scalar sasfit_ff_daisylikering(scalar q, sasfit_param * p);

/**
 * \ingroup ff_daisylikering
 *
 * \sa sasfit_polymer_rings.h, ff_polymer_rings
 */
sasfit_polymer_rings_DLLEXP scalar sasfit_ff_daisylikering_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_daisylikering
 *
 * \sa sasfit_polymer_rings.h, ff_polymer_rings
 */
sasfit_polymer_rings_DLLEXP scalar sasfit_ff_daisylikering_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_daisylikering ################ */


#endif // this file

