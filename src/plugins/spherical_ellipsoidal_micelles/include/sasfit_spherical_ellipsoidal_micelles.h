/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_SPHERICAL_ELLIPSOIDAL_MICELLES_H
#define SASFIT_PLUGIN_SPHERICAL_ELLIPSOIDAL_MICELLES_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_spherical_ellipsoidal_micelles.h
 * Public available functions and descriptions of the spherical_ellipsoidal_micelles plugin.
 */

/**
 * \def sasfit_spherical_ellipsoidal_micelles_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_spherical_ellipsoidal_micelles_EXPORTS)
	#ifdef sasfit_spherical_ellipsoidal_micelles_DLLEXP
	#undef sasfit_spherical_ellipsoidal_micelles_DLLEXP
	#endif
	#define sasfit_spherical_ellipsoidal_micelles_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_spherical_ellipsoidal_micelles_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_spherical_ellipsoidal_micelles_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_sphere_chains_rw__nagg ################ */
/**
 * \defgroup ff_sphere_chains_rw__nagg sphere+chains(RW)_Nagg
 * \ingroup ff_spherical_micelles
 *
 * \brief sphere with Gaussian chains attached, the micelle consists of block copolymers, the core radius R_core is calculated from the aggregation number Nagg and the molecular volume V_core of the copolymer block unit in the core.
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Nagg</td>
 *       <td>aggregation number of copolymer molecules per micelle</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>molecular volume of the copolymer block unit inside core in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>molecular volume of the copolymer block unit in corona in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>scattering length density of spherical core</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>scattering length density of a Gaussian chain in corona</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_solv</td>
 *       <td>scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>amount of solvent in core</td>
 *       <td>(default=0)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>gyration radius of polymer chains in the corona</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>value should be around 1, non-penetration of the chains into the core is mimicked by d~1 for R_core>>Rg</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_sphere_chains_rw__nagg
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_rw__nagg(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_chains_rw__nagg
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_rw__nagg_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_chains_rw__nagg
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_rw__nagg_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_sphere_chains_rw__nagg ################ */

/* ################ start ff_sphere_chains_rw_ ################ */
/**
 * \defgroup ff_sphere_chains_rw_ sphere+Chains(RW)
 * \ingroup ff_spherical_micelles
 *
 * \brief sphere with Gaussian chains attached, in contrast to the form factor *_Rc and *_Nagg this one does not necassary consist of copolymers
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R_core</td>
 *       <td>core radius</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b n_agg</td>
 *       <td>specific aggregation number, number of chains per surface area</td>
 *       <td>(default=0.3)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>molecular volume of the copolymer block unit in corona in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>scattering length density of spherical core</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>scattering length density of a Gaussian chain in corona</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_solv</td>
 *       <td>scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>amount of solvent in core</td>
 *       <td>(default=0)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>gyration radius of polymer chains in the corona</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>value should be around 1, non-penetration of the chains into the core is mimicked by d~1 for R_core>>Rg</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_sphere_chains_rw_
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_rw_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_chains_rw_
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_rw__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_chains_rw_
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_rw__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_sphere_chains_rw_ ################ */

/* ################ start ff_sphere_chains_rw__rc ################ */
/**
 * \defgroup ff_sphere_chains_rw__rc sphere+chains(RW)_Rc
 * \ingroup ff_spherical_micelles
 *
 * \brief sphere with Gaussian chains attached, the micelle consists of block copolymers, the aggregation number Nagg is calculated from the core radius R_core and the molecular volume V_core of the copolymer block unit in the core
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R_core</td>
 *       <td>core radius</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>molecular volume of the copolymer block unit inside core in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>molecular volume of the copolymer block unit in corona in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>scattering length density of spherical core</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>scattering length density of a Gaussian chain in corona</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_solv</td>
 *       <td>scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>amount of solvent in core</td>
 *       <td>(default=0)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>gyration radius of polymer chains in the corona</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>value should be around 1, non-penetration of the chains into the core is mimicked by d~1 for R_core>>Rg</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_sphere_chains_rw__rc
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_rw__rc(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_chains_rw__rc
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_rw__rc_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_chains_rw__rc
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_rw__rc_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_sphere_chains_rw__rc ################ */

/* ################ start ff_sphere_chains_saw__nagg ################ */
/**
 * \defgroup ff_sphere_chains_saw__nagg sphere+chains(SAW)_Nagg
 * \ingroup ff_spherical_micelles
 *
 * \brief spherical micelle with self-avoiding worm-like chains in the corona (N_agg, V_core)
 *
 * Block copolymer micelle (Pedersen, model with interacting chains): homogeneous spherical core and a corona
 * of self-avoiding worm-like chains (Pedersen-Schurtenberger, excluded volume, R_g^2 = alpha^2(L/b) R_g,ideal^2)
 * whose radial density decays as a half Gaussian of width R_g from the core surface. The chain-chain
 * interactions in the corona are approximated by an RPA-like factor 1/(1 + nu P(qR_g)), nu = 1.4 sigma^1.04,
 * sigma = N R_g^2/(4 (R + R_g)^2) the surface coverage. I(0) = N^2 (beta_core + beta_brush)^2.
 * Parametrised by the aggregation number and the molecular volume of the core block:
 * R_core = (3 N V_core/(4 pi (1-xsolv)))^(1/3).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Nagg</td>
 *       <td>aggregation number of copolymer molecules per micelle</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>molecular volume of the copolymer block unit inside core in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=400)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>molecular volume of the copolymer block unit in corona in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=400)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>scattering length density of spherical core</td>
 *       <td>(default=6)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>scattering length density of a Gaussian chain in corona</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_solv</td>
 *       <td>scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>amount of solvent in core</td>
 *       <td>(default=0)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>contour length L of a corona chain (nm)</td>
 *       <td>(default=40)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b lb</td>
 *       <td>Kuhn length b of a corona chain (nm)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_sphere_chains_saw__nagg
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_saw__nagg(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_chains_saw__nagg
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_saw__nagg_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_chains_saw__nagg
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_saw__nagg_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_sphere_chains_saw__nagg ################ */

/* ################ start ff_sphere_chains_saw_ ################ */
/**
 * \defgroup ff_sphere_chains_saw_ sphere+chains(SAW)
 * \ingroup ff_spherical_micelles
 *
 * \brief spherical micelle with self-avoiding worm-like chains in the corona (R_core, n_agg)
 *
 * Block copolymer micelle (Pedersen, model with interacting chains): homogeneous spherical core and a corona
 * of self-avoiding worm-like chains (Pedersen-Schurtenberger, excluded volume, R_g^2 = alpha^2(L/b) R_g,ideal^2)
 * whose radial density decays as a half Gaussian of width R_g from the core surface. The chain-chain
 * interactions in the corona are approximated by an RPA-like factor 1/(1 + nu P(qR_g)), nu = 1.4 sigma^1.04,
 * sigma = N R_g^2/(4 (R + R_g)^2) the surface coverage. I(0) = N^2 (beta_core + beta_brush)^2.
 * Parametrised by the core radius and the number of chains per surface area, N = 4 pi R^2 n_agg.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R_core</td>
 *       <td>core radius</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b n_agg</td>
 *       <td>specific aggregation number, number of chains per surface area</td>
 *       <td>(default=0.02)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>molecular volume of the copolymer block unit in corona in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=400)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>scattering length density of spherical core</td>
 *       <td>(default=6)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>scattering length density of a Gaussian chain in corona</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_solv</td>
 *       <td>scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>amount of solvent in core</td>
 *       <td>(default=0)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>contour length L of a corona chain (nm)</td>
 *       <td>(default=40)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b lb</td>
 *       <td>Kuhn length b of a corona chain (nm)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_sphere_chains_saw_
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_saw_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_chains_saw_
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_saw__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_chains_saw_
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_saw__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_sphere_chains_saw_ ################ */

/* ################ start ff_sphere_chains_saw__rc ################ */
/**
 * \defgroup ff_sphere_chains_saw__rc sphere+chains(SAW)_Rc
 * \ingroup ff_spherical_micelles
 *
 * \brief spherical micelle with self-avoiding worm-like chains in the corona (R_core, V_core)
 *
 * Block copolymer micelle (Pedersen, model with interacting chains): homogeneous spherical core and a corona
 * of self-avoiding worm-like chains (Pedersen-Schurtenberger, excluded volume, R_g^2 = alpha^2(L/b) R_g,ideal^2)
 * whose radial density decays as a half Gaussian of width R_g from the core surface. The chain-chain
 * interactions in the corona are approximated by an RPA-like factor 1/(1 + nu P(qR_g)), nu = 1.4 sigma^1.04,
 * sigma = N R_g^2/(4 (R + R_g)^2) the surface coverage. I(0) = N^2 (beta_core + beta_brush)^2.
 * Parametrised by the core radius and the molecular volume of the core block: N = 4/3 pi R^3 (1-xsolv)/V_core.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R_core</td>
 *       <td>core radius</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>molecular volume of the copolymer block unit inside core in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=400)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>molecular volume of the copolymer block unit in corona in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=400)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>scattering length density of spherical core</td>
 *       <td>(default=6)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>scattering length density of a Gaussian chain in corona</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_solv</td>
 *       <td>scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>amount of solvent in core</td>
 *       <td>(default=0)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>contour length L of a corona chain (nm)</td>
 *       <td>(default=40)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b lb</td>
 *       <td>Kuhn length b of a corona chain (nm)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_sphere_chains_saw__rc
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_saw__rc(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_chains_saw__rc
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_saw__rc_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_chains_saw__rc
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_chains_saw__rc_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_sphere_chains_saw__rc ################ */

/* ################ start ff_sphere_r__a_nagg ################ */
/**
 * \defgroup ff_sphere_r__a_nagg sphere+R^-a_Nagg
 * \ingroup ff_spherical_micelles
 *
 * \brief spherical micelle with r^-alpha corona (N_agg, V_core)
 *
 * Block copolymer micelle: homogeneous spherical core and a corona whose radial density decays as r^-alpha
 * between R_core and R_core + t (alpha = 0: homogeneous shell, 4/3: star-like, 2: polyelectrolyte brush).
 * I = N^2 b_c^2 Phi^2 + N(N-1) b_sh^2 F_sh^2 + 2 N^2 b_c b_sh Phi F_sh + N b_sh^2 P_chain, F_sh the normalised
 * corona amplitude; P_chain is the worm-like chain of Pedersen-Schurtenberger (exvol = 0 without, 1 with
 * excluded volume; L, b) or the generalized Gaussian coil (exvol >= 2; then L is R_g and b is nu).
 * V_brush < 0 returns only the chain term N b_sh^2 P_chain. I(0) = N^2 (b_c + b_sh)^2.
 * Parametrised by N_agg and V_core: R_core = (3 N V_core/(4 pi (1-xsolv)))^(1/3).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Nagg</td>
 *       <td>aggregation number of copolymer molecules per micelle</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>molecular volume of the copolymer block unit inside core in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=400)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>molecular volume of the copolymer block unit in corona in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=400)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>scattering length density of spherical core</td>
 *       <td>(default=6)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>scattering length density of a Gaussian chain in corona</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_solv</td>
 *       <td>scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>exponent of radial profile (r^-alpha), alpha=2: polyelectrolyte, alpha=4/3: star-like polymer, alpha=0: compact shell</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b t</td>
 *       <td>shell thickness</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b L (RG)</td>
 *       <td>contour length of polymer in shell</td>
 *       <td>(default=40)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b b (nu)</td>
 *       <td>Kuhn length of polymer in shell</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>amount of solvent in core</td>
 *       <td>(default=0)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b exvol</td>
 *       <td>excluded volume parameter \n exvol = 0 without excluded volume, exvol = 1 with excluded volume, otherwise use of generalized Gaussian coil</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_sphere_r__a_nagg
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_r__a_nagg(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_r__a_nagg
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_r__a_nagg_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_r__a_nagg
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_r__a_nagg_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_sphere_r__a_nagg ################ */

/* ################ start ff_sphere_r__a ################ */
/**
 * \defgroup ff_sphere_r__a sphere+R^-a
 * \ingroup ff_spherical_micelles
 *
 * \brief spherical micelle with r^-alpha corona (R_core, n_agg)
 *
 * Block copolymer micelle: homogeneous spherical core and a corona whose radial density decays as r^-alpha
 * between R_core and R_core + t (alpha = 0: homogeneous shell, 4/3: star-like, 2: polyelectrolyte brush).
 * I = N^2 b_c^2 Phi^2 + N(N-1) b_sh^2 F_sh^2 + 2 N^2 b_c b_sh Phi F_sh + N b_sh^2 P_chain, F_sh the normalised
 * corona amplitude; P_chain is the worm-like chain of Pedersen-Schurtenberger (exvol = 0 without, 1 with
 * excluded volume; L, b) or the generalized Gaussian coil (exvol >= 2; then L is R_g and b is nu).
 * V_brush < 0 returns only the chain term N b_sh^2 P_chain. I(0) = N^2 (b_c + b_sh)^2.
 * Parametrised by R_core and the chains per surface area, N = 4 pi R^2 n_agg.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R_core</td>
 *       <td>core radius</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b n_agg</td>
 *       <td>specific aggregation number, number of chains per surface area</td>
 *       <td>(default=0.02)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>molecular volume of the copolymer block unit in corona in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=400)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>scattering length density of spherical core</td>
 *       <td>(default=6)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>scattering length density of a Gaussian chain in corona</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_solv</td>
 *       <td>scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>exponent of radial profile (r^-alpha), alpha=2: polyelectrolyte, alpha=4/3: star-like polymer, alpha=0: compact shell</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b t</td>
 *       <td>shell thickness</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b L/Rg</td>
 *       <td>contour length of polymer in shell or gyration radius</td>
 *       <td>(default=40)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b b/nu</td>
 *       <td>Kuhn length of polymer in shell or Flory exponent</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>amount of solvent in core</td>
 *       <td>(default=0)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b exvol</td>
 *       <td>excluded volume parameter \n exvol = 0 without excluded volume, exvol = 1 with excluded volume, otherwise use of generalized Gaussian coil</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_sphere_r__a
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_r__a(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_r__a
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_r__a_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_r__a
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_r__a_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_sphere_r__a ################ */

/* ################ start ff_sphere_r__a_rc ################ */
/**
 * \defgroup ff_sphere_r__a_rc sphere+R^-a_Rc
 * \ingroup ff_spherical_micelles
 *
 * \brief spherical micelle with r^-alpha corona (R_core, V_core)
 *
 * Block copolymer micelle: homogeneous spherical core and a corona whose radial density decays as r^-alpha
 * between R_core and R_core + t (alpha = 0: homogeneous shell, 4/3: star-like, 2: polyelectrolyte brush).
 * I = N^2 b_c^2 Phi^2 + N(N-1) b_sh^2 F_sh^2 + 2 N^2 b_c b_sh Phi F_sh + N b_sh^2 P_chain, F_sh the normalised
 * corona amplitude; P_chain is the worm-like chain of Pedersen-Schurtenberger (exvol = 0 without, 1 with
 * excluded volume; L, b) or the generalized Gaussian coil (exvol >= 2; then L is R_g and b is nu).
 * V_brush < 0 returns only the chain term N b_sh^2 P_chain. I(0) = N^2 (b_c + b_sh)^2.
 * Parametrised by R_core and V_core: N = 4/3 pi R^3 (1-xsolv)/V_core.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R_core</td>
 *       <td>core radius</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>molecular volume of the copolymer block unit inside core in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=400)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>molecular volume of the copolymer block unit in corona in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=400)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>scattering length density of spherical core</td>
 *       <td>(default=6)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>scattering length density of a Gaussian chain in corona</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_solv</td>
 *       <td>scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>exponent of radial profile (r^-alpha), alpha=2: polyelectrolyte, alpha=4/3: star-like polymer, alpha=0: compact shell</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b t</td>
 *       <td>shell thickness</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b L/Rg</td>
 *       <td>contour length of polymer in shell or gyration radius</td>
 *       <td>(default=40)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b b/nu</td>
 *       <td>Kuhn length of polymer in shell or Flory exponent</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>amount of solvent in core</td>
 *       <td>(default=0)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b exvol</td>
 *       <td>excluded volume parameter \n exvol = 0 without excluded volume, exvol = 1 with excluded volume, otherwise use of generalized Gaussian coil</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_sphere_r__a_rc
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_r__a_rc(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_r__a_rc
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_r__a_rc_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_r__a_rc
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_r__a_rc_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_sphere_r__a_rc ################ */

/* ################ start ff_sphere_smooth_interface_r__a_nagg ################ */
/**
 * \defgroup ff_sphere_smooth_interface_r__a_nagg sphere_smooth_interface+R^-a_Nagg
 * \ingroup ff_spherical_micelles
 *
 * \brief spherical micelle with r^-alpha corona and smooth core-corona interface (N_agg, V_core)
 *
 * Block copolymer micelle: homogeneous spherical core and a corona whose radial density decays as r^-alpha
 * between R_core and R_core + t (alpha = 0: homogeneous shell, 4/3: star-like, 2: polyelectrolyte brush).
 * I = N^2 b_c^2 Phi^2 + N(N-1) b_sh^2 F_sh^2 + 2 N^2 b_c b_sh Phi F_sh + N b_sh^2 P_chain, F_sh the normalised
 * corona amplitude; P_chain is the worm-like chain of Pedersen-Schurtenberger (exvol = 0 without, 1 with
 * excluded volume; L, b) or the generalized Gaussian coil (exvol >= 2; then L is R_g and b is nu).
 * V_brush < 0 returns only the chain term N b_sh^2 P_chain. I(0) = N^2 (b_c + b_sh)^2.
 * As sphere+R^-a_Nagg, with core and corona amplitudes multiplied by exp(-q^2 sigma^2/2) (interface
 * smeared by a Gaussian of width sigma).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N_agg</td>
 *       <td>aggregation number of copolymer molecules per micelle</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>molecular volume of the copolymer block unit inside core in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>molecular volume of the copolymer block unit in corona in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>scattering length density of spherical core</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>scattering length density of a Gaussian chain in corona</td>
 *      </tr><tr>
 *       <td>\b eta_solv</td>
 *       <td>scattering length density of solvent</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>exponent of radial profile (r^-alpha), alpha=2: polyelectrolyte, alpha=4/3: star-like polymer, alpha=0: compact shell</td>
 *      </tr><tr>
 *       <td>\b t</td>
 *       <td>shell thickness</td>
 *      </tr><tr>
 *       <td>\b L/Rg </td>
 *       <td>contour length of polymer in shell or gyration radius</td>
 *      </tr><tr>
 *       <td>\b b/nu </td>
 *       <td>Kuhn length of polymer in shell or Flory exponent</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>amount of solvent in core</td>
 *      </tr><tr>
 *       <td>\b exvol</td>
 *       <td>excluded volume parameter \n exvol = 0 without excluded volume, exvol = 1 with excluded volume, otherwise use of generalized Gaussian coil</td>
 *      </tr><tr>
 *       <td>\b sigma</td>
 *       <td>width of the smooth core-corona interface: core and corona amplitude times exp(-q^2 sigma^2/2)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_sphere_smooth_interface_r__a_nagg
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_smooth_interface_r__a_nagg(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_smooth_interface_r__a_nagg
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_smooth_interface_r__a_nagg_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_smooth_interface_r__a_nagg
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_smooth_interface_r__a_nagg_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_sphere_smooth_interface_r__a_nagg ################ */

/* ################ start ff_sphere_2nd_r__a_rc ################ */
/**
 * \defgroup ff_sphere_2nd_r__a_rc sphere_2nd+R^-a_Rc
 * \ingroup ff_spherical_micelles
 *
 * \brief spherical micelle with r^-alpha corona (R_core, total molecular volume V_tot)
 *
 * Same model as sphere+R^-a_Rc, but the second parameter is the total molecular volume of the copolymer:
 * the core block has V_core = V_tot - |V_brush| (must be > 0). N = 4/3 pi R^3 (1-xsolv)/V_core.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R_core</td>
 *       <td>core radius</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_tot</td>
 *       <td>total molecular volume of the copolymer in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=800)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>molecular volume of the copolymer block unit in corona in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=400)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>scattering length density of spherical core</td>
 *       <td>(default=6)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>scattering length density of a Gaussian chain in corona</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_solv</td>
 *       <td>scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>exponent of radial profile (r^-alpha), alpha=2: polyelectrolyte, alpha=4/3: star-like polymer, alpha=0: compact shell</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b t</td>
 *       <td>shell thickness</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b L/Rg</td>
 *       <td>contour length of polymer in shell or gyration radius</td>
 *       <td>(default=40)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b b/nu</td>
 *       <td>Kuhn length of polymer in shell or Flory exponent</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>amount of solvent in core</td>
 *       <td>(default=0)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b exvol</td>
 *       <td>excluded volume parameter \n exvol = 0 without excluded volume, exvol = 1 with excluded volume, otherwise use of generalized Gaussian coil</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_sphere_2nd_r__a_rc
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_2nd_r__a_rc(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_2nd_r__a_rc
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_2nd_r__a_rc_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphere_smooth_interface_r__a_rc
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_sphere_2nd_r__a_rc_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_sphere_2nd_r__a_rc ################ */

/* ################ start ff_ell_chains_rw__nagg ################ */
/**
 * \defgroup ff_ell_chains_rw__nagg ell+chains(RW)_Nagg
 * \ingroup ff_spherical_micelles
 *
 * \brief ellipsoid with Gaussian chains attached, the micelle consists of block copolymers, the core radius R_core is calculated from the aggregation number Nagg and the molecular volume V_core of the copolymer block unit in the core
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N_agg</td>
 *       <td>aggregation number of copolymer molecules per micelle</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>molecular volume of the copolymer block unit inside core in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>molecular volume of the copolymer block unit in corona in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>scattering length density of ellipsoidal core</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>scattering length density of a Gaussian chain in corona</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_solv</td>
 *       <td>scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>amount of solvent in core</td>
 *       <td>(default=0)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>gyration radius of polymer chains in the corona</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>value should be around 1, non-penetration of the chains into the core is mimicked by d~1 for R_core>>Rg</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b epsilon</td>
 *       <td>stretching factor of the ellipsoid (R,R,epsilon*R)</td>
 *       <td>(default=1.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_ell_chains_rw__nagg
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_ell_chains_rw__nagg(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ell_chains_rw__nagg
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_ell_chains_rw__nagg_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ell_chains_rw__nagg
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_ell_chains_rw__nagg_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_ell_chains_rw__nagg ################ */

/* ################ start ff_ell_chains_rw_ ################ */
/**
 * \defgroup ff_ell_chains_rw_ ell+chains(RW)
 * \ingroup ff_spherical_micelles
 *
 * \brief ellipsoid with Gaussian chains attached, in contrast to the form factor *_Rc and *_Nagg this one does not necessary consist of copolymers
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R_core</td>
 *       <td>core radius</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b n_agg</td>
 *       <td>specific aggregation number, number of chains per surface area</td>
 *       <td>(default=0.3)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>molecular volume of the copolymer block unit in corona in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>scattering length density of ellipsoidal core</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>scattering length density of a Gaussian chain in corona</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_solv</td>
 *       <td>scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>amount of solvent in core</td>
 *       <td>(default=0)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>gyration radius of polymer chains in the corona</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>value should be around 1, non-penetration of the chains into the core is mimicked by d~1 for R_core>>Rg</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b epsilon</td>
 *       <td>stretching factor of the ellipsoid (R,R,epsilon*R)</td>
 *       <td>(default=1.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_ell_chains_rw_
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_ell_chains_rw_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ell_chains_rw_
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_ell_chains_rw__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ell_chains_rw_
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_ell_chains_rw__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_ell_chains_rw_ ################ */

/* ################ start ff_ell_chains_rw__rc ################ */
/**
 * \defgroup ff_ell_chains_rw__rc ell+chains(RW)_Rc
 * \ingroup ff_spherical_micelles
 *
 * \brief ellipsoid with Gaussian chains attached, the micelle consists of block copolymers, the aggregation number Nagg is calculated from the core radius R_core and the molecular volume V_core of the copolymer block unit in the core
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R_core</td>
 *       <td>core radius</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>molecular volume of the copolymer block unit inside core in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>molecular volume of the copolymer block unit in corona in [nm^3] for Q in nm^-1 and in [A^3] for Q in A^-1</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>scattering length density of ellipsoidal core</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>scattering length density of a Gaussian chain in corona</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_solv</td>
 *       <td>scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>amount of solvent in core</td>
 *       <td>(default=0)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>gyration radius of polymer chains in the corona</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>value should be around 1, non-penetration of the chains into the core is mimicked by d~1 for R_core>>Rg</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b epsilon</td>
 *       <td>stretching factor of the ellipsoid (R,R,epsilon*R)</td>
 *       <td>(default=1.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_ell_chains_rw__rc
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_ell_chains_rw__rc(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ell_chains_rw__rc
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_ell_chains_rw__rc_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ell_chains_rw__rc
 *
 * \sa sasfit_spherical_ellipsoidal_micelles.h, ff_spherical_micelles
 */
sasfit_spherical_ellipsoidal_micelles_DLLEXP scalar sasfit_ff_ell_chains_rw__rc_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_ell_chains_rw__rc ################ */


#endif // this file

