/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_ONEYUKAWAFRACTALWITH_NN_H
#define SASFIT_PLUGIN_ONEYUKAWAFRACTALWITH_NN_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_oneyukawafractalwith_nn.h
 * Public available functions and descriptions of the oneyukawafractalwith_nn plugin.
 */

/**
 * \def sasfit_oneyukawafractalwith_nn_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_oneyukawafractalwith_nn_EXPORTS)
	#ifdef sasfit_oneyukawafractalwith_nn_DLLEXP
	#undef sasfit_oneyukawafractalwith_nn_DLLEXP
	#endif
	#define sasfit_oneyukawafractalwith_nn_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_oneyukawafractalwith_nn_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_oneyukawafractalwith_nn_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start sq_oneyukawa_on_fractal_incl_nn ################ */
/** 
 * \defgroup sq_oneyukawa_on_fractal_incl_nn OneYukawa_on_fractal_incl_nn
 * \ingroup sq_plugins_fractal_objects
 *
 * \brief One-Yukawa MSA S(q) between clusters times the mass-fractal S(q) with nearest neighbours inside a cluster
 *
 * S = S_1Y(q; Rcluster, K, lambda, phi) S_nn(q; R, z1, xi, D, N) (sq_one_yukawa and
 * sq_mass_fractal_incl__nn_pertubation).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rcluster</td>
 *       <td>radius of the clusters (hard core of the Yukawa fluid)</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b K</td>
 *       <td>Yukawa strength K in kT (positive attractive, negative repulsive)</td>
 *       <td>(default=-1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>Yukawa range lambda in units of 2 Rcluster</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b phi</td>
 *       <td>volume fraction of the clusters</td>
 *       <td>(default=0.1)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b molarity</td>
 *       <td>cluster concentration in mol/l (replaces phi if positive)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b R</td>
 *       <td>radius R of the particles in a cluster</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b z1</td>
 *       <td>number z1 of nearest neighbours</td>
 *       <td>(default=3)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>cut-off length xi of the fractal</td>
 *       <td>(default=100)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>mass fractal dimension D</td>
 *       <td>(default=2)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b N</td>
 *       <td>number N of particles per cluster</td>
 *       <td>(default=100)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_oneyukawa_on_fractal_incl_nn
 *
 * \sa sasfit_oneyukawafractalwith_nn.h, sq_plugins_fractal_objects
 */
sasfit_oneyukawafractalwith_nn_DLLEXP scalar sasfit_sq_oneyukawa_on_fractal_incl_nn(scalar q, sasfit_param * p);

/**
 * \ingroup sq_oneyukawa_on_fractal_incl_nn
 *
 * \sa sasfit_oneyukawafractalwith_nn.h, sq_plugins_fractal_objects
 */
sasfit_oneyukawafractalwith_nn_DLLEXP scalar sasfit_sq_oneyukawa_on_fractal_incl_nn_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_oneyukawa_on_fractal_incl_nn
 *
 * \sa sasfit_oneyukawafractalwith_nn.h, sq_plugins_fractal_objects
 */
sasfit_oneyukawafractalwith_nn_DLLEXP scalar sasfit_sq_oneyukawa_on_fractal_incl_nn_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_oneyukawa_on_fractal_incl_nn ################ */


#endif // this file

