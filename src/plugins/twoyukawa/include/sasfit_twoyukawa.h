/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_TWOYUKAWA_H
#define SASFIT_PLUGIN_TWOYUKAWA_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_twoyukawa.h
 * Public available functions and descriptions of the twoyukawa plugin.
 */

/**
 * \def sasfit_twoyukawa_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_twoyukawa_EXPORTS)
	#ifdef sasfit_twoyukawa_DLLEXP
	#undef sasfit_twoyukawa_DLLEXP
	#endif
	#define sasfit_twoyukawa_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_twoyukawa_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_twoyukawa_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start sq_two_yukawa ################ */
/**
 * \defgroup sq_two_yukawa 2-Yukawa
 * \ingroup sq_plugins_yukawa
 *
 * \brief Two-Yukawa fluid (MSA): hard spheres with U/kT = -K1 exp(-Z1(x-1))/x - K2 exp(-Z2(x-1))/x, x = r/2R
 *
 * [Liu, Chen & Chen, J. Chem. Phys. 122, 044507 (2005); Hoye & Blum, J. Stat. Phys. 16, 399 (1977)],
 * e.g. short-range attraction plus long-range repulsion (SALR, cluster formation). Solved via a polynomial
 * of degree 22 (code of M. Hennig); the physical root is selected by g(r) ~ 0 inside the core.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>radius R of the hard core, contact distance sigma = 2R</td>
 *       <td>(default=50)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b K1</td>
 *       <td>strength K1 in kT: U(sigma+) = -K1 - K2; K positive attractive, negative repulsive</td>
 *       <td>(default=6)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda1</td>
 *       <td>range lambda1 in units of sigma = 2R; Z1 = 1/lambda1</td>
 *       <td>(default=0.1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b K2</td>
 *       <td>strength K2 in kT; K positive attractive, negative repulsive</td>
 *       <td>(default=-1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda2</td>
 *       <td>range lambda2 in units of sigma = 2R; Z2 = 1/lambda2</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b phi</td>
 *       <td>volume fraction (used if molarity = 0)</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b molarity</td>
 *       <td>particle concentration in mol/l (lengths in nm); if positive it replaces phi = 4/3 pi R^3 N_A molarity 1e-24</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_two_yukawa
 *
 * \sa sasfit_twoyukawa.h, sq_plugins_yukawa
 */
sasfit_twoyukawa_DLLEXP scalar sasfit_sq_two_yukawa(scalar q, sasfit_param * p);

/**
 * \ingroup sq_two_yukawa
 *
 * \sa sasfit_twoyukawa.h, sq_plugins_yukawa
 */
sasfit_twoyukawa_DLLEXP scalar sasfit_sq_two_yukawa_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_two_yukawa
 *
 * \sa sasfit_twoyukawa.h, sq_plugins_yukawa
 */
sasfit_twoyukawa_DLLEXP scalar sasfit_sq_two_yukawa_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_two_yukawa ################ */


/* ################ start sq_two_yukawa_potential ################ */
/**
 * \defgroup sq_two_yukawa_potential 2-Yukawa potential
 * \ingroup sq_plugins_yukawa
 *
 * \brief Two-Yukawa pair potential U(r)/kT of sq_two_yukawa (argument r instead of q)
 *
 * U/kT = -K1 exp(-Z1(x-1))/x - K2 exp(-Z2(x-1))/x for x = r/2R >= 1, 1e42 inside the core.
 * phi and molarity are not used (same parameter list as sq_two_yukawa).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>radius R of the hard core, contact distance sigma = 2R</td>
 *       <td>(default=50)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b K1</td>
 *       <td>strength K1 in kT: U(sigma+) = -K1 - K2; K positive attractive, negative repulsive</td>
 *       <td>(default=6)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda1</td>
 *       <td>range lambda1 in units of sigma = 2R; Z1 = 1/lambda1</td>
 *       <td>(default=0.1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b K2</td>
 *       <td>strength K2 in kT; K positive attractive, negative repulsive</td>
 *       <td>(default=-1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda2</td>
 *       <td>range lambda2 in units of sigma = 2R; Z2 = 1/lambda2</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b phi</td>
 *       <td>not used</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b molarity</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_two_yukawa_potential
 *
 * \sa sasfit_twoyukawa.h, sq_plugins_yukawa
 */
sasfit_twoyukawa_DLLEXP scalar sasfit_sq_two_yukawa_potential(scalar q, sasfit_param * p);

/**
 * \ingroup sq_two_yukawa_potential
 *
 * \sa sasfit_twoyukawa.h, sq_plugins_yukawa
 */
sasfit_twoyukawa_DLLEXP scalar sasfit_sq_two_yukawa_potential_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_two_yukawa_potential
 *
 * \sa sasfit_twoyukawa.h, sq_plugins_yukawa
 */
sasfit_twoyukawa_DLLEXP scalar sasfit_sq_two_yukawa_potential_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_two_yukawa_potential ################ */

/* ################ start sq_two_yukawa_gr ################ */
/**
 * \defgroup sq_two_yukawa_gr 2-Yukawa g(r)
 * \ingroup sq_plugins_yukawa
 *
 * \brief Pair correlation g(r) of the two-Yukawa MSA (argument r instead of q)
 *
 * g(r) from the Fourier transform of the two-Yukawa S(q) (65536 points, q sigma up to 262),
 * Steffen interpolation; 0 for r below the grid step, 1 beyond the grid.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>radius R of the hard core, contact distance sigma = 2R</td>
 *       <td>(default=50)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b K1</td>
 *       <td>strength K1 in kT: U(sigma+) = -K1 - K2; K positive attractive, negative repulsive</td>
 *       <td>(default=6)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda1</td>
 *       <td>range lambda1 in units of sigma = 2R; Z1 = 1/lambda1</td>
 *       <td>(default=0.1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b K2</td>
 *       <td>strength K2 in kT; K positive attractive, negative repulsive</td>
 *       <td>(default=-1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda2</td>
 *       <td>range lambda2 in units of sigma = 2R; Z2 = 1/lambda2</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b phi</td>
 *       <td>volume fraction (used if molarity = 0)</td>
 *       <td>(default=0.2)</td>
 *       <td>(0;1)</td>
 *      </tr><tr>
 *       <td>\b molarity</td>
 *       <td>particle concentration in mol/l (lengths in nm); if positive it replaces phi = 4/3 pi R^3 N_A molarity 1e-24</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_two_yukawa_gr
 *
 * \sa sasfit_twoyukawa.h, sq_plugins_yukawa
 */
sasfit_twoyukawa_DLLEXP scalar sasfit_sq_two_yukawa_gr(scalar q, sasfit_param * p);

/**
 * \ingroup sq_two_yukawa_gr
 *
 * \sa sasfit_twoyukawa.h, sq_plugins_yukawa
 */
sasfit_twoyukawa_DLLEXP scalar sasfit_sq_two_yukawa_gr_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_two_yukawa_gr
 *
 * \sa sasfit_twoyukawa.h, sq_plugins_yukawa
 */
sasfit_twoyukawa_DLLEXP scalar sasfit_sq_two_yukawa_gr_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_two_yukawa_gr ################ */

/* ################ start sq_one_yukawa ################ */
/**
 * \defgroup sq_one_yukawa 1-Yukawa
 * \ingroup sq_plugins_yukawa
 *
 * \brief One-Yukawa fluid (MSA): hard spheres with U/kT = -K exp(-Z(x-1))/x, x = r/2R
 *
 * [Hoye & Blum, J. Stat. Phys. 16, 399 (1977); Liu, Chen & Chen, J. Chem. Phys. 122, 044507 (2005)];
 * for negative K (screened Coulomb repulsion) the same as the unrescaled Hayter-Penfold MSA (sq_RMSA).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>radius R of the hard core, contact distance sigma = 2R</td>
 *       <td>(default=50)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b K</td>
 *       <td>strength K in kT: U(sigma+) = -K; K positive attractive, negative repulsive</td>
 *       <td>(default=-1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>range lambda in units of sigma = 2R; Z = 1/lambda</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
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
 *       <td>\b phi</td>
 *       <td>volume fraction (used if molarity = 0)</td>
 *       <td>(default=0.1)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b molarity</td>
 *       <td>particle concentration in mol/l (lengths in nm); if positive it replaces phi = 4/3 pi R^3 N_A molarity 1e-24</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_one_yukawa
 *
 * \sa sasfit_twoyukawa.h, sq_plugins_yukawa
 */
sasfit_twoyukawa_DLLEXP scalar sasfit_sq_one_yukawa(scalar q, sasfit_param * p);

/**
 * \ingroup sq_one_yukawa
 *
 * \sa sasfit_twoyukawa.h, sq_plugins_yukawa
 */
sasfit_twoyukawa_DLLEXP scalar sasfit_sq_one_yukawa_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_one_yukawa
 *
 * \sa sasfit_twoyukawa.h, sq_plugins_yukawa
 */
sasfit_twoyukawa_DLLEXP scalar sasfit_sq_one_yukawa_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_one_yukawa ################ */

#endif // this file

