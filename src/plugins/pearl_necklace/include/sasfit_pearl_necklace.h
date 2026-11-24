/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_PEARL_NECKLACE_H
#define SASFIT_PLUGIN_PEARL_NECKLACE_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_pearl_necklace.h
 * Public available functions and descriptions of the pearl_necklace plugin.
 */

/**
 * \def sasfit_pearl_necklace_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_pearl_necklace_EXPORTS)
	#ifdef sasfit_pearl_necklace_DLLEXP
	#undef sasfit_pearl_necklace_DLLEXP
	#endif
	#define sasfit_pearl_necklace_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_pearl_necklace_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_pearl_necklace_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_pearl_necklace ################ */
/**
 * \defgroup ff_pearl_necklace Pearl Necklace
 * \ingroup ff_devel
 *
 * \brief pearl necklace (Schweins & Huber): Np pearls joined by Np-1 freely jointed rods
 *
 * Pearls of radius R (excess scattering length beta_s) and rods of length l (beta_r) between the pearl surfaces,
 * rod axes through the pearl centres (pearl centres l+2R apart).
 * I(0) = (m beta_r + N beta_s)^2 with m the number of rods (SASfit convention I(0) = (Delta eta V)^2; normalised to
 * P(0) = 1 until 2026-11-18). Non-integer Np interpolates linearly between floor(Np) and floor(Np)+1.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>radius of pearl particle</td>
 *       <td>(default=5)</td>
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
 *       <td>\b l</td>
 *       <td>length of monomers (rods)</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta_r</td>
 *       <td>excess scattering length of monomers (rods)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta_s</td>
 *       <td>excess scattering length of spheres</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Np</td>
 *       <td>number of pearls</td>
 *       <td>(default=5)</td>
 *       <td>[1;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_pearl_necklace
 *
 * \sa sasfit_pearl_necklace.h, ff_devel
 */
sasfit_pearl_necklace_DLLEXP scalar sasfit_ff_pearl_necklace(scalar q, sasfit_param * p);

/**
 * \ingroup ff_pearl_necklace
 *
 * \sa sasfit_pearl_necklace.h, ff_devel
 */
sasfit_pearl_necklace_DLLEXP scalar sasfit_ff_pearl_necklace_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_pearl_necklace
 *
 * \sa sasfit_pearl_necklace.h, ff_devel
 */
sasfit_pearl_necklace_DLLEXP scalar sasfit_ff_pearl_necklace_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_pearl_necklace ################ */


/* ################ start ff_pearl_necklace_ext ################ */
/**
 * \defgroup ff_pearl_necklace_ext Pearl Necklace (ext)
 * \ingroup ff_devel
 *
 * \brief pearl necklace with g rods between neighbouring pearls
 *
 * N pearls (radius R, excess scattering length beta_s); between neighbouring pearls g freely jointed rods of
 * length l (excess scattering length beta_r each). The first rod starts on the surface of a pearl and the last
 * rod ends on the surface of the next one, both with their axes through the pearl centres; g = 1 is the
 * original pearl necklace (pearl centres l+2R apart). I(0) = (g(Np-1) beta_r + Np beta_s)^2 (SASfit convention;
 * normalised to P(0) = 1 until 2026-11-18). Non-integer Np and g interpolate bilinearly. (Rewritten 2026-11-18; the former formula did not reduce to the original for g = 1.)
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>radius of pearl particle</td>
 *       <td>(default=5)</td>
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
 *       <td>\b l</td>
 *       <td>length of monomers (rods)</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta_r</td>
 *       <td>excess scattering length of monomers (rods)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta_s</td>
 *       <td>excess scattering length of spheres</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Np</td>
 *       <td>number of pearls</td>
 *       <td>(default=5)</td>
 *       <td>[1;+inf)</td>
 *      </tr><tr>
 *       <td>\b g</td>
 *       <td>number of rods (monomers) between neighbouring pearls</td>
 *       <td>(default=1)</td>
 *       <td>[1;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_pearl_necklace_ext
 *
 * \sa sasfit_pearl_necklace.h, ff_devel
 */
sasfit_pearl_necklace_DLLEXP scalar sasfit_ff_pearl_necklace_ext(scalar q, sasfit_param * p);

/**
 * \ingroup ff_pearl_necklace_ext
 *
 * \sa sasfit_pearl_necklace.h, ff_devel
 */
sasfit_pearl_necklace_DLLEXP scalar sasfit_ff_pearl_necklace_ext_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_pearl_necklace_ext
 *
 * \sa sasfit_pearl_necklace.h, ff_devel
 */
sasfit_pearl_necklace_DLLEXP scalar sasfit_ff_pearl_necklace_ext_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_pearl_necklace_ext ################ */

/* ################ start ff_pearl_necklace_mod ################ */
/**
 * \defgroup ff_pearl_necklace_mod Pearl Necklace (mod)
 * \ingroup ff_devel
 *
 * \brief pearl necklace as Pearl Necklace, with the geometric sums continued analytically to real Np
 *
 * I(0) = ((Np-1) beta_r + Np beta_s)^2 (SASfit convention; normalised to P(0) = 1 until 2026-11-18).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>radius of pearl particle</td>
 *       <td>(default=5)</td>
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
 *       <td>\b l</td>
 *       <td>length of monomers (rods)</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta_r</td>
 *       <td>excess scattering length of monomers (rods)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta_s</td>
 *       <td>excess scattering length of spheres</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Np</td>
 *       <td>number of pearls</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_pearl_necklace_mod
 *
 * \sa sasfit_pearl_necklace.h, ff_devel
 */
sasfit_pearl_necklace_DLLEXP scalar sasfit_ff_pearl_necklace_mod(scalar q, sasfit_param * p);

/**
 * \ingroup ff_pearl_necklace_mod
 *
 * \sa sasfit_pearl_necklace.h, ff_devel
 */
sasfit_pearl_necklace_DLLEXP scalar sasfit_ff_pearl_necklace_mod_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_pearl_necklace_mod
 *
 * \sa sasfit_pearl_necklace.h, ff_devel
 */
sasfit_pearl_necklace_DLLEXP scalar sasfit_ff_pearl_necklace_mod_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_pearl_necklace_mod ################ */

#endif // this file

