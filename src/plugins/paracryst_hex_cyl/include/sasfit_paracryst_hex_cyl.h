/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_PARACRYST_HEX_CYL_H
#define SASFIT_PLUGIN_PARACRYST_HEX_CYL_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_paracryst_hex_cyl.h
 * Public available functions and descriptions of the paracryst_hex_cyl plugin.
 */

/**
 * \def sasfit_paracryst_hex_cyl_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_paracryst_hex_cyl_EXPORTS)
	#ifdef sasfit_paracryst_hex_cyl_DLLEXP
	#undef sasfit_paracryst_hex_cyl_DLLEXP
	#endif
	#define sasfit_paracryst_hex_cyl_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_paracryst_hex_cyl_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_paracryst_hex_cyl_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_paracryst_hex_cyl_rnd ################ */
/**
 * \defgroup ff_paracryst_hex_cyl_rnd paracryst_hex_cyl_rnd
 * \ingroup ff_plugins_cylindrical_obj
 *
 * \brief \<some brief description of paracryst_hex_cyl_rnd function\>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>avg. cylinder radius</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dR_ratio</td>
 *       <td>Gaussian width parameter</td>
 *       <td>(default=0.1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b a</td>
 *       <td>lattice constant</td>
 *       <td>(default=15)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b da_ratio</td>
 *       <td>paracrystalline distortion parameter</td>
 *       <td>(default=0.1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b version(SQ)</td>
 *       <td>parameter how to handle forward scattering of S(q)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>Length of cylinder</td>
 *       <td>(default=100)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_L</td>
 *       <td>LogNormal width parameter for cylinder length</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_paracryst_hex_cyl_rnd
 *
 * \sa sasfit_paracryst_hex_cyl.h, ff_plugins_cylindrical_obj
 */
sasfit_paracryst_hex_cyl_DLLEXP scalar sasfit_ff_paracryst_hex_cyl_rnd(scalar q, sasfit_param * p);

/**
 * \ingroup ff_paracryst_hex_cyl_rnd
 *
 * \sa sasfit_paracryst_hex_cyl.h, ff_plugins_cylindrical_obj
 */
sasfit_paracryst_hex_cyl_DLLEXP scalar sasfit_ff_paracryst_hex_cyl_rnd_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_paracryst_hex_cyl_rnd
 *
 * \sa sasfit_paracryst_hex_cyl.h, ff_plugins_cylindrical_obj
 */
sasfit_paracryst_hex_cyl_DLLEXP scalar sasfit_ff_paracryst_hex_cyl_rnd_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_paracryst_hex_cyl_rnd ################ */

/* ################ start ff_paracryst_hex_cyl_perp ################ */
/**
 * \defgroup ff_paracryst_hex_cyl_perp paracryst_hex_cyl_perp
 * \ingroup ff_plugins_cylindrical_obj
 *
 * \brief \<some brief description of paracryst_hex_cyl_rnd function\>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>avg. cylinder radius</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dR_ratio</td>
 *       <td>Gaussian width parameter</td>
 *       <td>(default=0.1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b a</td>
 *       <td>lattice constant</td>
 *       <td>(default=15)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b da_ratio</td>
 *       <td>paracrystalline distortion parameter</td>
 *       <td>(default=0.1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b version(SQ)</td>
 *       <td>parameter how to handle forward scattering of S(q)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_paracryst_hex_cyl_perp
 *
 * \sa sasfit_paracryst_hex_cyl.h, ff_plugins_cylindrical_obj
 */
sasfit_paracryst_hex_cyl_DLLEXP scalar sasfit_ff_paracryst_hex_cyl_perp(scalar q, sasfit_param * p);

/**
 * \ingroup ff_paracryst_hex_cyl_perp
 *
 * \sa sasfit_paracryst_hex_cyl.h, ff_plugins_cylindrical_obj
 */
sasfit_paracryst_hex_cyl_DLLEXP scalar sasfit_ff_paracryst_hex_cyl_perp_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_paracryst_hex_cyl
 *
 * \sa sasfit_paracryst_hex_cyl.h, ff_plugins_cylindrical_obj
 */
sasfit_paracryst_hex_cyl_DLLEXP scalar sasfit_ff_paracryst_hex_cyl_perp_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_paracryst_hex_cyl_perp ################ */

#endif // this file

