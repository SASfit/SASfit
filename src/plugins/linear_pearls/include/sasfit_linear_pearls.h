/* 
	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
	
	Author(s) of this file: Martin Schmiele (martin.schmiele@nbi.ku.dk)
*/

#ifndef SASFIT_PLUGIN_LINEAR_PEARLS_H
#define SASFIT_PLUGIN_LINEAR_PEARLS_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_linear_pearls.h
 * Public available functions and descriptions of the linear_pearls plugin.
 */

/**
 * \def sasfit_linear_pearls_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_linear_pearls_EXPORTS)
	#ifdef sasfit_linear_pearls_DLLEXP
	#undef sasfit_linear_pearls_DLLEXP
	#endif
	#define sasfit_linear_pearls_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_linear_pearls_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_linear_pearls_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_linear_pearls ################ */
/**
 * \defgroup ff_linear_pearls linear string of spheres
 * \ingroup ff_plugins_spheres_shells
 *
 * \brief linear string of N touching or separated spheres (centre distance edge_sep + 2 R_pearl)
 *
 * \f[I(q) = (\Delta\eta V)^2 \psi^2(qR) \left[N + 2\sum_{k=1}^{N-1}(N-k)\frac{\sin(qdk)}{qdk}\right]\f]
 * with \f$V = \frac{4}{3}\pi R^3\f$, \f$d\f$ = edge_sep + 2 R_pearl, so that
 * \f$I(0) = (\Delta\eta\, N V)^2\f$ (SASfit convention; before 2026-11-18 the intensity was divided by
 * \f$N V\f$ as in SASview). Non-integer N interpolates linearly between floor(N) and floor(N)+1.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R_pearl</td>
 *       <td>Radius of the pearls</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b edge_sep</td>
 *       <td>Length of the string segment - surface to surface</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b num_pearls</td>
 *       <td>Number of the pearls</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta</td>
 *       <td>scattering length density of pearls</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_sol</td>
 *       <td>scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */


/**
 * \ingroup ff_linear_pearls
 *
 * \sa sasfit_linear_pearls.h, ff_plugins_spheres_shells
 */
sasfit_linear_pearls_DLLEXP scalar sasfit_ff_linear_pearls(scalar q, sasfit_param * p);

/**
* \ingroup ff_linear_pearls
*
* \sa sasfit_linear_pearls.h, ff_plugins_spheres_shells
*/
// since it does not exist, it does return a dummy value (this function is required in build step)
sasfit_linear_pearls_DLLEXP scalar sasfit_ff_linear_pearls_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_linear_pearls
 *
 * \sa sasfit_linear_pearls.h, ff_plugins_spheres_shells
 */
sasfit_linear_pearls_DLLEXP scalar sasfit_ff_linear_pearls_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_linear_pearls ################ */


#endif // this file

