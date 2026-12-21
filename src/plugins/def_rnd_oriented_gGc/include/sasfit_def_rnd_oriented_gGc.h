/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_def_rnd_oriented_gGc_H
#define SASFIT_PLUGIN_def_rnd_oriented_gGc_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_def_rnd_oriented_gGc.h
 * Public available functions and descriptions of the def_rnd_oriented_gGc plugin.
 */

/**
 * \def sasfit_def_rnd_oriented_gGc_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_def_rnd_oriented_gGc_EXPORTS)
	#ifdef sasfit_def_rnd_oriented_gGc_DLLEXP
	#undef sasfit_def_rnd_oriented_gGc_DLLEXP
	#endif
	#define sasfit_def_rnd_oriented_gGc_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_def_rnd_oriented_gGc_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_def_rnd_oriented_gGc_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_def_rnd_oriented_gGc ################ */
/** 
 * \defgroup ff_def_rnd_oriented_gGc stretched random oriented generalized gaussian coil
 * \ingroup ff_devel
 *
 * \brief randomly oriented, affinely stretched generalized Gaussian coil
 *
 * Isotropic form factor of uniaxially deformed coils whose stretching axes are randomly oriented (e.g. a
 * polydomain sample): the generalized Gaussian coil with R_g(mu)^2 = R_g,p^2 mu^2 + R_g,e^2 (1 - mu^2),
 * averaged over mu = cos of the angle between q and the stretching axis. Guinier radius:
 * R_g^2 = (R_g,p^2 + 2 R_g,e^2)/3.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg_p</td>
 *       <td>R_g,p along the stretching direction (nm)</td>
 *       <td>(default=20)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Rg_e</td>
 *       <td>R_g,e perpendicular to it (nm)</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Flory exponent (0.5: theta solvent)</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(0)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_def_rnd_oriented_gGc
 *
 * \sa sasfit_def_rnd_oriented_gGc.h, ff_devel
 */
sasfit_def_rnd_oriented_gGc_DLLEXP scalar sasfit_ff_def_rnd_oriented_gGc(scalar q, sasfit_param * p);

/**
 * \ingroup ff_def_rnd_oriented_gGc
 *
 * \sa sasfit_def_rnd_oriented_gGc.h, ff_devel
 */
sasfit_def_rnd_oriented_gGc_DLLEXP scalar sasfit_ff_def_rnd_oriented_gGc_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_def_rnd_oriented_gGc
 *
 * \sa sasfit_def_rnd_oriented_gGc.h, ff_devel
 */
sasfit_def_rnd_oriented_gGc_DLLEXP scalar sasfit_ff_def_rnd_oriented_gGc_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_def_rnd_oriented_gGc ################ */


#endif // this file

