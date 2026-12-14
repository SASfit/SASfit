/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_POLYMER_STARS_H
#define SASFIT_PLUGIN_POLYMER_STARS_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_polymer_stars.h
 * Public available functions and descriptions of the polymer_stars plugin.
 */

/**
 * \def sasfit_polymer_stars_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_polymer_stars_EXPORTS)
	#ifdef sasfit_polymer_stars_DLLEXP
	#undef sasfit_polymer_stars_DLLEXP
	#endif
	#define sasfit_polymer_stars_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_polymer_stars_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_polymer_stars_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_benoitstar ################ */
/**
 * \defgroup ff_benoitstar BenoitStar
 * \ingroup ff_polymer_stars
 *
 * \brief Star of f Gaussian arms (Benoit 1953): I = I0 2/(f v^2) [v - 1 + exp(-v) + (f-1)/2 (1-exp(-v))^2]
 *
 * Combinatorial star of f identical arms joined at the centre (Huber & Burchard 1989):
 * I(q) = I0 2/(f v^2) [v - 1 + exp(-v) + (f-1)/2 (1 - exp(-v))^2],  v = f u/(3f-2),  u = q^2 Rg^2,
 * i.e. P_arm = Debye function and A = (1-exp(-v))/v of a Gaussian arm with Rg_arm^2 = f Rg^2/(3f-2).
 * Rg is the radius of gyration of the whole star (I = I0 (1 - q^2 Rg^2/3) at small q); f = 1 and f = 2 give the
 * Debye function of a linear chain. At large q, I -> I0 2(3f-2)/(f^2 u). No _f or _v function (both return 0).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg of the star</td>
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
 *       <td>\b f</td>
 *       <td>number of arms f (f > 2/3)</td>
 *       <td>(default=6)</td>
 *       <td>[0.666666666667;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_benoitstar
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_benoitstar(scalar q, sasfit_param * p);

/**
 * \ingroup ff_benoitstar
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_benoitstar_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_benoitstar
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_benoitstar_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_benoitstar ################ */

/* ################ start ff_polydispersestar ################ */
/**
 * \defgroup ff_polydispersestar PolydisperseStar
 * \ingroup ff_polymer_stars
 *
 * \brief Star of f Gaussian arms with a most probable (Schulz-Flory) arm length distribution (Burchard 1974)
 *
 * I(q) = I0 (1 + u/(3f)) / (1 + u (1+f)/(6f))^2,  u = q^2 Rg^2,
 * for a star whose f Gaussian arms have independent Schulz-Flory (most probable) length distributions
 * (Mw/Mn = 2 per arm). Rg is the z-average radius of gyration of the star (I = I0 (1 - q^2 Rg^2/3) at small q);
 * I -> I0 12 f/((1+f)^2 u) at large q. No _f or _v function (both return 0).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>z-average radius of gyration Rg of the star</td>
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
 *       <td>\b f</td>
 *       <td>number of arms f (f > 0)</td>
 *       <td>(default=6)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_polydispersestar
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_polydispersestar(scalar q, sasfit_param * p);

/**
 * \ingroup ff_polydispersestar
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_polydispersestar_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_polydispersestar
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_polydispersestar_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_polydispersestar ################ */

/* ################ start ff_gauss_exvol_star ################ */
/**
 * \defgroup ff_gauss_exvol_star star of polymer arms with excl. vol.
 * \ingroup ff_polymer_stars
 *
 * \brief Star of f arms with excluded volume (generalized Gaussian coils, Flory exponent nu)
 *
 * Combinatorial star of f identical arms joined at the centre (Huber & Burchard 1989):
 * I(q) = I0/f [P_arm(q) + (f-1) P_ib(q)], P_arm: form factor of one arm, P_ib: correlation of two different arms
 * (for independently oriented arms P_ib = A(q)^2, A: amplitude of an arm about its end at the centre).
 * Arms: generalized Gaussian coils (Hammouda) with radius of gyration Rg and Flory exponent nu, P_arm = P(q,Rg,nu).
 * Two arms joined at the centre are treated as one chain of twice the length (Li et al. 2014):
 * P_ib = 2 P(q, 2^nu Rg, nu) - P(q, Rg, nu), exact for nu = 1/2 (Benoit star with Rg_star^2 = (3f-2)/f Rg^2).
 * f = 2 is the generalized Gaussian coil of twice the arm length. p[3] is not used (it was overwritten before
 * 2026-11-18). No _f or _v function (both return 0).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg of one arm</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Flory exponent nu of the arms (1/2 theta solvent, 0.588 good solvent)</td>
 *       <td>(default=0.588)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b f</td>
 *       <td>number of arms f (f >= 1)</td>
 *       <td>(default=6)</td>
 *       <td>[1;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_gauss_exvol_star
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_gauss_exvol_star(scalar q, sasfit_param * p);

/**
 * \ingroup ff_gauss_exvol_star
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_gauss_exvol_star_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_gauss_exvol_star
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_gauss_exvol_star_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_gauss_exvol_star ################ */


/* ################ start ff_dozierstar ################ */
/**
 * \defgroup ff_dozierstar DozierStar
 * \ingroup ff_polymer_stars
 *
 * \brief Star polymer (Dozier 1991): Guinier term plus blob (fractal) term, I = I0 exp(-q^2Rg^2/3) + 4 pi alpha B(q)
 *
 * Star polymer after Dozier et al. (1991): a Guinier term for the whole star plus the scattering of the blobs
 * (mass fractal with dimension 1/nu and cut-off length xi):
 * I(q) = I0 exp(-q^2 Rg^2/3) + 4 pi alpha Gamma(mu) sin(mu atan(q xi)) / (q xi (1 + q^2 xi^2)^(mu/2)),
 * mu = 1/nu - 1, xi = 2 Rg/sqrt(f) (blob size). The blob term tends to 4 pi alpha Gamma(1+mu) for q -> 0 and to
 * q^(-1/nu) at large q; for nu = 1 (mu = 0) it is 4 pi alpha atan(q xi)/(q xi).
 * I(0) = I0 + 4 pi alpha Gamma(1+mu). No _f or _v function (both return 0).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b I0</td>
 *       <td>amplitude I0 of the Guinier (star) term</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg of the star</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>amplitude alpha of the blob term</td>
 *       <td>(default=0.1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Flory exponent nu (1/2 theta solvent, 0.588 good solvent)</td>
 *       <td>(default=0.588)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b f</td>
 *       <td>number of arms f (f >= 1), sets xi = 2 Rg/sqrt(f)</td>
 *       <td>(default=6)</td>
 *       <td>[1;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_dozierstar
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_dozierstar(scalar q, sasfit_param * p);

/**
 * \ingroup ff_dozierstar
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_dozierstar_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_dozierstar
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_dozierstar_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_dozierstar ################ */

/* ################ start ff_dozierstar2 ################ */
/**
 * \defgroup ff_dozierstar2 DozierStar2
 * \ingroup ff_polymer_stars
 *
 * \brief Star polymer (Dozier 1991) with the blob term scaled by 1/f relative to the star term
 *
 * Star polymer after Dozier et al. (1991): a Guinier term for the whole star plus the scattering of the blobs
 * (mass fractal with dimension 1/nu and cut-off length xi):
 * I(q) = I0/f [ (f-1) exp(-q^2 Rg^2/3) + Gamma(mu) sin(mu atan(q xi)) / (q xi (1 + q^2 xi^2)^(mu/2)) ],
 * mu = 1/nu - 1, xi = 2 Rg/sqrt(f): the alpha of ff_dozierstar is replaced by the arm number.
 * I(0) = I0 (f - 1 + Gamma(1+mu))/f, i.e. I0 only for nu = 1/2 and nu = 1 (before 2026-12-13 q = 0 returned I0,
 * a jump in the curve). No _f or _v function (both return 0).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b I0</td>
 *       <td>scale I0</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg of the star</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Flory exponent nu (1/2 theta solvent, 0.588 good solvent)</td>
 *       <td>(default=0.588)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b f</td>
 *       <td>number of arms f (f >= 1)</td>
 *       <td>(default=6)</td>
 *       <td>[1;+inf)</td>
 *      </tr><tr>
 *      </tr></table>
 */

/**
 * \ingroup ff_dozierstar2
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_dozierstar2(scalar q, sasfit_param * p);

/**
 * \ingroup ff_dozierstar2
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_dozierstar2_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_dozierstar2
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_dozierstar2_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_dozierstar2 ################ */

/* ################ start ff_broken_rods_star ################ */
/**
 * \defgroup ff_broken_rods_star star polymer with arms of rigid rods
 * \ingroup ff_polymer_stars
 *
 * \brief Star of f thin rigid rods of length L joined at one end (Huber & Burchard 1989)
 *
 * Combinatorial star of f identical arms joined at the centre (Huber & Burchard 1989):
 * I(q) = I0/f [P_arm(q) + (f-1) P_ib(q)], P_arm: form factor of one arm, P_ib: correlation of two different arms
 * (for independently oriented arms P_ib = A(q)^2, A: amplitude of an arm about its end at the centre).
 * Rods: P_arm = 2 Si(qL)/(qL) - j0(qL/2)^2, A = Si(qL)/(qL) (Si: sine integral, j0(x) = sin(x)/x).
 * Rg^2 = L^2 (4f-3)/(12f) (L^2/12 for f = 1, L^2/3 for f -> infinity). No _f or _v function (both return 0).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>length L of one rod (arm)</td>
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
 *       <td>\b f</td>
 *       <td>number of arms f (f >= 1)</td>
 *       <td>(default=6)</td>
 *       <td>[1;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_broken_rods_star
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_broken_rods_star(scalar q, sasfit_param * p);

/**
 * \ingroup ff_broken_rods_star
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_broken_rods_star_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_broken_rods_star
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_broken_rods_star_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_broken_rods_star ################ */


/* ################ start ff_broken_worms_star ################ */
/**
 * \defgroup ff_broken_worms_star star with semi-flexible arms
 * \ingroup ff_polymer_stars
 *
 * \brief Star of f semiflexible (worm-like) arms, Koyama chain statistics (Huber & Burchard 1989)
 *
 * Combinatorial star of f identical arms joined at the centre (Huber & Burchard 1989):
 * I(q) = I0/f [P_arm(q) + (f-1) P_ib(q)], P_arm: form factor of one arm, P_ib: correlation of two different arms
 * (for independently oriented arms P_ib = A(q)^2, A: amplitude of an arm about its end at the centre).
 * Arms: worm-like chains of contour length L and Kuhn length lb in Koyama's approximation (the distance distribution
 * reproduces <r^2> and <r^4> of the worm-like chain): with x = 2s/lb, X = 2L/lb, s_q = q lb/2,
 * P_arm = 2/X^2 int_0^X (X-x) phi(x) dx, A = 1/X int_0^X phi(x) dx, phi = exp(-s_q^2 xf/3) j0(s_q xg).
 * lb -> 0: star of Gaussian arms; lb >> L: star of rods. Koyama's approximation deviates from simulations of the
 * worm-like chain by up to ~10 % around q lb = 4. Since 2026-12-13 the integration uses a local copy of the
 * parameters (reentrant). No _f or _v function (both return 0).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>contour length L of one arm</td>
 *       <td>(default=100)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b lb</td>
 *       <td>Kuhn length lb of the arms (= 2 x persistence length)</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b f</td>
 *       <td>number of arms f (f >= 1)</td>
 *       <td>(default=6)</td>
 *       <td>[1;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_broken_worms_star
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_broken_worms_star(scalar q, sasfit_param * p);

/**
 * \ingroup ff_broken_worms_star
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_broken_worms_star_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_broken_worms_star
 *
 * \sa sasfit_polymer_stars.h, ff_polymer_stars
 */
sasfit_polymer_stars_DLLEXP scalar sasfit_ff_broken_worms_star_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_broken_worms_star ################ */

#endif // this file

