/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_CLUSTERYUKWA_H
#define SASFIT_PLUGIN_CLUSTERYUKWA_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_clusteryukwa.h
 * Public available functions and descriptions of the clusteryukwa plugin.
 */

/**
 * \def sasfit_clusteryukwa_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_clusteryukawa_EXPORTS)
	#ifdef sasfit_clusteryukawa_DLLEXP
	#undef sasfit_clusteryukawa_DLLEXP
	#endif
	#define sasfit_clusteryukawa_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_clusteryukawa_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_clusteryukawa_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start sq_clusteryukawa ################ */
/** 
 * \defgroup sq_clusteryukawa ClusterYukawa
 * \ingroup sq_plugins_yukawa
 *
 * \brief One-Yukawa MSA S(q) of the particles times a 1D random paracrystal S(q) of clusters of n particles
 *
 * S(q) = S_1Y(q; R, K, lambda, phi) S_pc(q; D, Delta, n), with S_pc of sq_paracrystal_1d_random
 * (chain of n particles with mean distance D and Gaussian spread Delta, random orientation).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>radius R of the hard core, contact distance sigma = 2R</td>
 *       <td>(default=20)</td>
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
 *       <td>\b phi</td>
 *       <td>volume fraction (used if molarity = 0)</td>
 *       <td>(default=0.1)</td>
 *       <td>(0;1)</td>
 *      </tr><tr>
 *       <td>\b molarity</td>
 *       <td>particle concentration in mol/l (lengths in nm); if positive it replaces phi = 4/3 pi R^3 N_A molarity 1e-24</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>mean distance D of neighbours in a cluster</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b n</td>
 *       <td>number n of particles in a cluster</td>
 *       <td>(default=3)</td>
 *       <td>[1;+inf)</td>
 *      </tr><tr>
 *       <td>\b Delta</td>
 *       <td>standard deviation Delta of the distance D</td>
 *       <td>(default=5)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_clusteryukawa
 *
 * \sa sasfit_clusteryukwa.h, sq_plugins_yukawa
 */
sasfit_clusteryukawa_DLLEXP scalar sasfit_sq_clusteryukawa(scalar q, sasfit_param * p);

/**
 * \ingroup sq_clusteryukawa
 *
 * \sa sasfit_clusteryukwa.h, sq_plugins_yukawa
 */
sasfit_clusteryukawa_DLLEXP scalar sasfit_sq_clusteryukawa_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_clusteryukawa
 *
 * \sa sasfit_clusteryukwa.h, sq_plugins_yukawa
 */
sasfit_clusteryukawa_DLLEXP scalar sasfit_sq_clusteryukawa_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_clusteryukawa ################ */


#endif // this file

