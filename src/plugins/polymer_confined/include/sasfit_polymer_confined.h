/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_POLYMER_CONFINED_H
#define SASFIT_PLUGIN_POLYMER_CONFINED_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_polymer_confined.h
 * Public available functions and descriptions of the polymer_confined plugin.
 */

/**
 * \def sasfit_polymer_confined_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_polymer_confined_EXPORTS)
	#ifdef sasfit_polymer_confined_DLLEXP
	#undef sasfit_polymer_confined_DLLEXP
	#endif
	#define sasfit_polymer_confined_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_polymer_confined_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_polymer_confined_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_polymer_confined ################ */
/**
 * \defgroup ff_polymer_confined polymer_confined
 * \ingroup ff_polymer_chains
 *
 * \brief Gaussian chain with D unconfined directions: I0 2F2(D/2, 1; 3/2, 3; -q^2 R0^2/6)
 *
 * The D free directions keep the bulk variance R0^2/3 per direction, the 3-D confined ones are frozen; the
 * orientation average gives the generalised Debye function above (D = 3: Debye function). The confined chain has
 * <R^2> = D R0^2/3 and Rg^2 = D R0^2/18.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R0</td>
 *       <td>root mean square end-to-end distance of the unconfined (bulk) chain</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>number of unconfined dimensions (1: tube, 2: slit, 3: bulk)</td>
 *       <td>(default=2.5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_polymer_confined
 *
 * \sa sasfit_polymer_confined.h, ff_polymer_chains
 */
sasfit_polymer_confined_DLLEXP scalar sasfit_ff_polymer_confined(scalar q, sasfit_param * p);

/**
 * \ingroup ff_polymer_confined
 *
 * \sa sasfit_polymer_confined.h, ff_polymer_chains
 */
sasfit_polymer_confined_DLLEXP scalar sasfit_ff_polymer_confined_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_polymer_confined
 *
 * \sa sasfit_polymer_confined.h, ff_polymer_chains
 */
sasfit_polymer_confined_DLLEXP scalar sasfit_ff_polymer_confined_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_polymer_confined ################ */

/* ################ start ff_dolgushev_krutyeva_polymer ################ */
/**
 * \defgroup ff_dolgushev_krutyeva_polymer Dolgushev-Krutyeva-polymer
 * \ingroup ff_polymer_chains
 *
 * \brief Rouse chain in a harmonic transverse confinement (Dolgushev & Krutyeva 2012)
 *
 * Gaussian chain of N segments with mean-square segment length l^2, confined in the two directions perpendicular
 * to the pore axis by a harmonic potential (term 16 N/d^2 in the normal modes, d ~ pore diameter); orientation
 * average of the Gaussian distances. I0 > 0: continuous chain (double integral over the contour positions,
 * a = sqrt(8/3) N l/d); I0 < 0: discrete Rouse sums over the N beads, I(0) = |I0|. Without confinement (d -> inf)
 * the Debye function of R^2 = N l^2.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R0</td>
 *       <td>not used (R^2 = N l^2)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>confinement size (about the pore diameter); the confinement strength is 16 N/d^2</td>
 *       <td>(default=40)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b l</td>
 *       <td>l**2 is the mean-square length of each spring (segment)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Nl</td>
 *       <td>number of segments N (rounded for the discrete sums)</td>
 *       <td>(default=100)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering (I0 &lt; 0: discrete Rouse sums with I(0) = |I0|)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_dolgushev_krutyeva_polymer
 *
 * \sa sasfit_polymer_confined.h, ff_polymer_chains
 */
sasfit_polymer_confined_DLLEXP scalar sasfit_ff_dolgushev_krutyeva_polymer(scalar q, sasfit_param * p);

/**
 * \ingroup ff_dolgushev_krutyeva_polymer
 *
 * \sa sasfit_polymer_confined.h, ff_polymer_chains
 */
sasfit_polymer_confined_DLLEXP scalar sasfit_ff_dolgushev_krutyeva_polymer_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_dolgushev_krutyeva_polymer
 *
 * \sa sasfit_polymer_confined.h, ff_polymer_chains
 */
sasfit_polymer_confined_DLLEXP scalar sasfit_ff_dolgushev_krutyeva_polymer_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_dolgushev_krutyeva_polymer ################ */


#endif // this file

