/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_POLYMER_SEMI_FLEXIBLE_H
#define SASFIT_PLUGIN_POLYMER_SEMI_FLEXIBLE_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_polymer_semi_flexible.h
 * Public available functions and descriptions of the polymer_semi_flexible plugin.
 */

/**
 * \def sasfit_polymer_semi_flexible_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_polymer_semi_flexible_EXPORTS)
	#ifdef sasfit_polymer_semi_flexible_DLLEXP
	#undef sasfit_polymer_semi_flexible_DLLEXP
	#endif
	#define sasfit_polymer_semi_flexible_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_polymer_semi_flexible_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_polymer_semi_flexible_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_worms_ps1_ ################ */
/**
 * \defgroup ff_worms_ps1_ Worms(PS1)
 * \ingroup ff_polymer_worm
 *
 * \brief Worm-like chain, Pedersen-Schurtenberger method 1 (crossover function fitted to simulations), with or without excluded volume
 *
 * Semiflexible (worm-like) chain of contour length L and Kuhn length lb, I(q) = I0 S(q), S(0) = 1,
 * in the parametrisation of Pedersen & Schurtenberger (Macromolecules 29 (1996) 7602) of Monte Carlo data.
 * Method 1: S = [(1-chi) S_chain + chi S_rod] * Gamma(q), chi(xi) = exp(-1/xi^5), Gamma a fitted polynomial in xi
 * (scaled q, depends on L/lb); S_chain is the Debye function (no EV) or S_EXV (with EV, Rg^2 = alpha^2 Rg0^2),
 * S_rod the thin rod. For q lb > 10 the rod-like tail pi/(qL) with a fitted q^-2 correction.
 * Since 2026-12-13 the wrapper evaluates the thin_objects function on a local copy of the parameters (the scratch
 * values in p[MAXPAR-13..MAXPAR-1] were written into the caller's parameters); errors are passed on.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b lb</td>
 *       <td>Kuhn length lb (= 2 x persistence length)</td>
 *       <td>(default=10)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>contour length L</td>
 *       <td>(default=200)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b exvol</td>
 *       <td>excluded volume: exvol < 1 without, exvol >= 1 with excluded volume</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_worms_ps1_
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_worms_ps1_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_worms_ps1_
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_worms_ps1__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_worms_ps1_
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_worms_ps1__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_worms_ps1_ ################ */

/* ################ start ff_worms_ps2_ ################ */
/**
 * \defgroup ff_worms_ps2_ Worms(PS2)
 * \ingroup ff_polymer_worm
 *
 * \brief Worm-like chain, Pedersen-Schurtenberger method 2 (no excluded volume)
 *
 * Semiflexible (worm-like) chain of contour length L and Kuhn length lb, I(q) = I0 S(q), S(0) = 1,
 * in the parametrisation of Pedersen & Schurtenberger (Macromolecules 29 (1996) 7602) of Monte Carlo data.
 * Method 2: S = S_SB(q) exp(-(q lb/q1)^p1) + S_loc(q) [1 - exp(-(q lb/q1)^p1)], S_loc = a1/(L lb q^2) + pi/(qL),
 * with S_SB the Sharp-Bloomfield function (L/lb > 2: a1 = 1, q1 = 5.53, p1 = 5.33) or the Debye function
 * (L/lb <= 2: a1 = 0.0625, q1 = 11.7 lb/L, p1 = 3.95). Best of the analytical worm models against Monte Carlo
 * (Poetschke et al. 2000).
 * Since 2026-12-13 the wrapper evaluates the thin_objects function on a local copy of the parameters (the scratch
 * values in p[MAXPAR-13..MAXPAR-1] were written into the caller's parameters); errors are passed on.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b lb</td>
 *       <td>Kuhn length lb (= 2 x persistence length)</td>
 *       <td>(default=10)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>contour length L</td>
 *       <td>(default=200)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_worms_ps2_
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_worms_ps2_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_worms_ps2_
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_worms_ps2__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_worms_ps2_
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_worms_ps2__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_worms_ps2_ ################ */

/* ################ start ff_worms_ps3_ ################ */
/**
 * \defgroup ff_worms_ps3_ Worms(PS3)
 * \ingroup ff_polymer_worm
 *
 * \brief Worm-like chain, Pedersen-Schurtenberger method 3 (exact low-q functions + fitted power-law tail), with or without excluded volume
 *
 * Semiflexible (worm-like) chain of contour length L and Kuhn length lb, I(q) = I0 S(q), S(0) = 1,
 * in the parametrisation of Pedersen & Schurtenberger (Macromolecules 29 (1996) 7602) of Monte Carlo data.
 * Method 3: for q lb below q0 the Sharp-Bloomfield (L > 4 lb, Rg^2 = L lb/6) or Debye function (no EV), or S_EXV
 * plus the b/L Sharp-Bloomfield term (with EV; L > 4 lb: Rg^2 = alpha^2 L lb/6, L <= 4 lb: alpha^2 Rg0^2 with the
 * Benoit-Doty Rg0; alpha^2 = [1+(n/3.12)^2+(n/8.67)^3]^(0.170/3), n = L/lb); above q0 a1 (q lb)^-p1 +
 * a2 (q lb)^-p2 + pi/(qL) with a1, a2 from the continuity of S and dS/dq at q0.
 * Until 2026-12-13 the EV branch for L > 4 lb used alpha^2 Rg0^2 (the Rg of method 1, Pedersen & Schurtenberger,
 * J. Polym. Sci. B 42 (2004) 3081): up to 22 % off around q lb ~ 3 for L ~ 5 lb. Remaining difference to
 * sasmodels (flexible_cylinder) < 2 %, from the exponent 0.170 (here) vs 0.176 (Chen et al. 2006) in alpha^2.
 * Since 2026-12-13 the wrapper evaluates the thin_objects function on a local copy of the parameters (the scratch
 * values in p[MAXPAR-13..MAXPAR-1] were written into the caller's parameters); errors are passed on.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b lb</td>
 *       <td>Kuhn length lb (= 2 x persistence length)</td>
 *       <td>(default=10)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>contour length L</td>
 *       <td>(default=200)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b exvol</td>
 *       <td>excluded volume: exvol < 1 without, exvol >= 1 with excluded volume</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_worms_ps3_
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_worms_ps3_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_worms_ps3_
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_worms_ps3__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_worms_ps3_
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_worms_ps3__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_worms_ps3_ ################ */

/* ################ start ff_kholodenko_worm ################ */
/**
 * \defgroup ff_kholodenko_worm Kholodenko worm
 * \ingroup ff_polymer_worm
 *
 * \brief Worm-like chain after Kholodenko (Dirac propagator), S = 2/X int_0^X (1-x/X) f(x) dx, X = 3L/lb
 *
 * Kholodenko (Macromolecules 26 (1993) 4179): with X = 3L/lb and E = sqrt(1-(q lb/3)^2) (or F = sqrt((q lb/3)^2-1)),
 * f(x) = sinh(E x)/(E sinh x) for q lb < 3, x/sinh(x) at q lb = 3, sin(F x)/(F sinh x) for q lb > 3.
 * Exact rod (lb >> L) and Gaussian (lb << L) limits. Beyond q = 10 pi/lb (L > lb) or 10 pi/L (L <= lb) the asymptote
 * pi/(L sqrt(q^2 - 9/lb^2)) - 2/(qL)^2 is used (relative error < 2e-4; before 2026-12-13 pi/(qL), up to 2 % off).
 * Since 2026-12-13 the wrapper evaluates the thin_objects function on a local copy of the parameters (the scratch
 * values in p[MAXPAR-13..MAXPAR-1] were written into the caller's parameters); errors are passed on.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b lb</td>
 *       <td>Kuhn length lb (= 2 x persistence length)</td>
 *       <td>(default=10)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>contour length L</td>
 *       <td>(default=200)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_kholodenko_worm
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_kholodenko_worm(scalar q, sasfit_param * p);

/**
 * \ingroup ff_kholodenko_worm
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_kholodenko_worm_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_kholodenko_worm
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_kholodenko_worm_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_kholodenko_worm ################ */

/* ################ start ff_freely_joined_chain_of_rods ################ */
/**
 * \defgroup ff_freely_joined_chain_of_rods freely joined chain of rods
 * \ingroup ff_polymer_worm
 *
 * \brief Freely jointed chain of N = L/lb thin rods of length lb
 *
 * N = L/lb rigid rods of length lb joined by free hinges: with G = Si(q lb)/(q lb) (amplitude of a rod about its end)
 * and gamma = sin(q lb)/(q lb), S = 2/N [G - j0^2(q lb/2)/2] + 2/N G^2 [N(1-gamma) - 1 + gamma^N]/(N (1-gamma)^2),
 * i.e. the rod form factor per segment plus the correlations of all segment pairs along the chain. Non-integer N:
 * gamma^N = |gamma|^N cos(pi N) for gamma < 0. A different chain model than the worm-like chain (kinks at the
 * joints).
 * Since 2026-12-13 the wrapper evaluates the thin_objects function on a local copy of the parameters (the scratch
 * values in p[MAXPAR-13..MAXPAR-1] were written into the caller's parameters); errors are passed on.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b lb</td>
 *       <td>Kuhn length lb (= 2 x persistence length) (here: the length of one rod)</td>
 *       <td>(default=10)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>contour length L</td>
 *       <td>(default=200)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_freely_joined_chain_of_rods
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_freely_joined_chain_of_rods(scalar q, sasfit_param * p);

/**
 * \ingroup ff_freely_joined_chain_of_rods
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_freely_joined_chain_of_rods_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_freely_joined_chain_of_rods
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_freely_joined_chain_of_rods_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_freely_joined_chain_of_rods ################ */

/* ################ start ff_koyama_worm ################ */
/**
 * \defgroup ff_koyama_worm Koyama worm
 * \ingroup ff_polymer_worm
 *
 * \brief Worm-like chain in Koyama's approximation (distance distribution from <r^2>, <r^4>)
 *
 * Koyama (J. Phys. Soc. Jpn. 34 (1973) 1029): the distance distribution of two points a contour length s apart is a
 * shifted Gaussian with the exact <r^2> and <r^4> of the worm-like chain; x = 2s/lb, X = 2L/lb, sigma = q lb/2,
 * S = 2/X^2 int_0^X (X-x) phi(x) dx, phi = exp(-sigma^2 x f(x)/3) j0(sigma x g(x)). Against Monte Carlo it is
 * 10 ... 14 % too low around q lb ~ 4 for L/lb >= 5 (exact limits for rods and Gaussian chains).
 * Since 2026-12-13 the integral is evaluated once per call (it was evaluated two or three times).
 * Since 2026-12-13 the wrapper evaluates the thin_objects function on a local copy of the parameters (the scratch
 * values in p[MAXPAR-13..MAXPAR-1] were written into the caller's parameters); errors are passed on.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b lb</td>
 *       <td>Kuhn length lb (= 2 x persistence length)</td>
 *       <td>(default=10)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>contour length L</td>
 *       <td>(default=200)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_koyama_worm
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_koyama_worm(scalar q, sasfit_param * p);

/**
 * \ingroup ff_koyama_worm
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_koyama_worm_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_koyama_worm
 *
 * \sa sasfit_polymer_semi_flexible.h, ff_polymer_worm
 */
sasfit_polymer_semi_flexible_DLLEXP scalar sasfit_ff_koyama_worm_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_koyama_worm ################ */


#endif // this file

