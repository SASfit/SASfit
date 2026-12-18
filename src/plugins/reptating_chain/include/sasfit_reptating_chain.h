/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#ifndef SASFIT_PLUGIN_REPTATING_CHAIN_H
#define SASFIT_PLUGIN_REPTATING_CHAIN_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_reptating_chain.h
 * Public available functions and descriptions of the reptating_chain plugin.
 */

/**
 * \def sasfit_reptating_chain_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_reptating_chain_EXPORTS)
	#ifdef sasfit_reptating_chain_DLLEXP
	#undef sasfit_reptating_chain_DLLEXP
	#endif
	#define sasfit_reptating_chain_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_reptating_chain_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_reptating_chain_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_reptating_chain ################ */
/**
 * \defgroup ff_reptating_chain reptating chain
 * \ingroup ff_plugins_deformed_textured
 *
 * \brief reptating chain after a uniaxial stretching step (Hong & Noolandi 1983), 2D
 *
 * K. M. Hong, J. Noolandi, Makromol. Chem., Rapid Commun. 4 (1983) 617, eq. 5: with alpha = (q Rg)^2,
 * beta = (lambda^2 q_ll^2 + q_perp^2/lambda) Rg^2/E, E = [lambda + asinh(sqrt(lambda^3-1))/sqrt(lambda(lambda^3-1))]/2,
 * I/I0 = D(alpha) + (alpha-beta)/6 (1+exp(-alpha)) H(alpha,t/tau)
 *        + (alpha-beta)^2/6 exp(-beta) int_0^1 y^3 exp(beta y) (1+exp(-alpha y)) H(alpha y, t/(tau y^2)) dy,
 * H(x,t/tau) = 96/pi^2 sum_(n odd) exp(-n^2 t/tau)/(n^2 (n^2 pi^2 + x^2)), D: Debye function.
 * t = 0: D(beta) (affinely deformed, retracted chain); t >> tau: D(alpha) (isotropic coil).
 * q_ll = q cos(psi-theta_0), q_perp = q sin(psi-theta_0).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg of the undeformed chain</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>stretch ratio lambda (>= 1)</td>
 *       <td>(default=1.5)</td>
 *       <td>[1;+inf)</td>
 *      </tr><tr>
 *       <td>\b t/tau</td>
 *       <td>time after the step in units of the reptation time, t/tau</td>
 *       <td>(default=0.1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b theta_0</td>
 *       <td>theta_0: stretching direction on the detector (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b psi</td>
 *       <td>psi: direction of q on the detector (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_reptating_chain
 *
 * \sa sasfit_reptating_chain.h, ff_plugins_deformed_textured
 */
sasfit_reptating_chain_DLLEXP scalar sasfit_ff_reptating_chain(scalar q, sasfit_param * p);

/**
 * \ingroup ff_reptating_chain
 *
 * \sa sasfit_reptating_chain.h, ff_plugins_deformed_textured
 */
sasfit_reptating_chain_DLLEXP scalar sasfit_ff_reptating_chain_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_reptating_chain
 *
 * \sa sasfit_reptating_chain.h, ff_plugins_deformed_textured
 */
sasfit_reptating_chain_DLLEXP scalar sasfit_ff_reptating_chain_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_reptating_chain ################ */


#endif // this file

