/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_HAMMOUDA_BRANCHED_H
#define SASFIT_PLUGIN_HAMMOUDA_BRANCHED_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_hammouda_branched.h
 * Public available functions and descriptions of the hammouda_branched plugin.
 */

/**
 * \def sasfit_hammouda_branched_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_hammouda_branched_EXPORTS)
	#ifdef sasfit_hammouda_branched_DLLEXP
	#undef sasfit_hammouda_branched_DLLEXP
	#endif
	#define sasfit_hammouda_branched_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_hammouda_branched_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_hammouda_branched_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_fract_branched_polym ################ */
/** 
 * \defgroup ff_fract_branched_polym fract branched polym
 * \ingroup ff_polymer_branched
 *
 * \brief branched polymer as a mass fractal of a minimum path with excluded volume (Hammouda 2012)
 *
 * The minimum path (backbone) of n_m segments is a chain with Flory exponent nu; the total number of segments
 * is n_t = n_m^c (B. Hammouda, Macromol. Theory Simul. 21 (2012) 372, doi:10.1002/mats.201100111, eq. 17):
 * I(q) = I0 c(c+1)/(2 nu) [U^(-c/2nu) gamma(c/2nu,U) - U^(-(c+1)/2nu) gamma((c+1)/2nu,U)],
 * U = q^2 Rg^2 (2 nu + c)(2 nu + c + 1)/6, gamma = lower incomplete gamma function.
 * Rg is R_gB of eq. 23 of the paper, which omits the normalisation of the weight x^(c-1)(1-x): the true radius
 * of gyration (Guinier) is Rg sqrt(c(c+1)/2); both agree for c = 1 (linear generalized Gaussian coil).
 * At large q I ~ q^(-c/nu) (mass-fractal dimension c/nu).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>R_gB of the paper (true radius of gyration: Rg sqrt(c(c+1)/2))</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b vm</td>
 *       <td>Flory exponent nu of the minimum path (0.5 theta solvent, 0.588 good solvent)</td>
 *       <td>(default=0.588)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b c</td>
 *       <td>scaling exponent c, n_t = n_m^c (1: linear chain)</td>
 *       <td>(default=1.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_fract_branched_polym
 *
 * \sa sasfit_hammouda_branched.h, ff_polymer_branched
 */
sasfit_hammouda_branched_DLLEXP scalar sasfit_ff_fract_branched_polym(scalar q, sasfit_param * p);

/**
 * \ingroup ff_fract_branched_polym
 *
 * \sa sasfit_hammouda_branched.h, ff_polymer_branched
 */
sasfit_hammouda_branched_DLLEXP scalar sasfit_ff_fract_branched_polym_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_fract_branched_polym
 *
 * \sa sasfit_hammouda_branched.h, ff_polymer_branched
 */
sasfit_hammouda_branched_DLLEXP scalar sasfit_ff_fract_branched_polym_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_fract_branched_polym ################ */


#endif // this file

