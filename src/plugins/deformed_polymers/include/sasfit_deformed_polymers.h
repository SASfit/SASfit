/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_DEFORMED_POLYMERS_H
#define SASFIT_PLUGIN_DEFORMED_POLYMERS_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_deformed_polymers.h
 * Public available functions and descriptions of the deformed_polymers plugin.
 */

/**
 * \def sasfit_deformed_polymers_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_deformed_polymers_EXPORTS)
	#ifdef sasfit_deformed_polymers_DLLEXP
	#undef sasfit_deformed_polymers_DLLEXP
	#endif
	#define sasfit_deformed_polymers_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_deformed_polymers_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_deformed_polymers_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_deformed_ring_polymer__bmb_ ################ */
/** 
 * \defgroup ff_deformed_ring_polymer__bmb_ deformed ring polymer (BMB)
 * \ingroup ff_plugins_deformed_textured
 *
 * \brief affinely deformed ring polymer with excluded volume (Bensafi, Maschke & Benmouna 2000)
 *
 * Affine deformation: the isotropic form factor evaluated at (q Rg)^2 = beta,
 * beta = q^2 [Rg_ll^2 cos^2(psi-theta_0) + Rg_perp^2 sin^2(psi-theta_0)]; theta_0 is the main deformation axis
 * on the detector, psi the direction of q. Uniaxial stretch at constant volume: Rg_ll = lambda Rg,
 * Rg_perp = Rg/sqrt(lambda). Only psi - theta_0 matters.
 * Isotropic part: ff_ringpolymerBMB, I = I0 2 int_0^1 (1-x) exp(-mu [x(1-x)]^(2nu)) dx, mu = beta/(6 K),
 * K = Gamma(2nu+1) Gamma(2nu+2)/Gamma(4nu+3); Rg is the radius of gyration of the ring.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg_ll</td>
 *       <td>radius of gyration Rg_ll along the main deformation axis</td>
 *       <td>(default=12)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Rg_perp</td>
 *       <td>radius of gyration Rg_perp perpendicular to it</td>
 *       <td>(default=8)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Flory exponent nu (0.5 Gaussian, 0.588 good solvent)</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b theta_0</td>
 *       <td>theta_0: direction of the main deformation axis on the detector (deg)</td>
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
 * \ingroup ff_deformed_ring_polymer__bmb_
 *
 * \sa sasfit_deformed_polymers.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymers_DLLEXP scalar sasfit_ff_deformed_ring_polymer__bmb_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_deformed_ring_polymer__bmb_
 *
 * \sa sasfit_deformed_polymers.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymers_DLLEXP scalar sasfit_ff_deformed_ring_polymer__bmb__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_deformed_ring_polymer__bmb_
 *
 * \sa sasfit_deformed_polymers.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymers_DLLEXP scalar sasfit_ff_deformed_ring_polymer__bmb__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_deformed_ring_polymer__bmb_ ################ */

/* ################ start ff_deformed_generalized_gaussian_chain ################ */
/** 
 * \defgroup ff_deformed_generalized_gaussian_chain deformed generalized Gaussian chain
 * \ingroup ff_plugins_deformed_textured
 *
 * \brief affinely deformed generalized Gaussian chain (anisotropic, 2D)
 *
 * Affine deformation: the isotropic form factor evaluated at (q Rg)^2 = beta,
 * beta = q^2 [Rg_ll^2 cos^2(psi-theta_0) + Rg_perp^2 sin^2(psi-theta_0)]; theta_0 is the main deformation axis
 * on the detector, psi the direction of q. Uniaxial stretch at constant volume: Rg_ll = lambda Rg,
 * Rg_perp = Rg/sqrt(lambda). Only psi - theta_0 matters.
 * Isotropic part: generalized Gaussian coil (Hammouda 1993), u = (2nu+1)(2nu+2) beta/6,
 * I = I0/nu [u^(-1/2nu) gamma(1/2nu,u) - u^(-1/nu) gamma(1/nu,u)]; nu = 1/2: Debye function D(beta).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg_ll</td>
 *       <td>radius of gyration Rg_ll along the main deformation axis</td>
 *       <td>(default=12)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Rg_perp</td>
 *       <td>radius of gyration Rg_perp perpendicular to it</td>
 *       <td>(default=8)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Flory exponent nu (0.5 Gaussian, 0.588 good solvent)</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b theta_0</td>
 *       <td>theta_0: direction of the main deformation axis on the detector (deg)</td>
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
 * \ingroup ff_deformed_generalized_gaussian_chain
 *
 * \sa sasfit_deformed_polymers.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymers_DLLEXP scalar sasfit_ff_deformed_generalized_gaussian_chain(scalar q, sasfit_param * p);

/**
 * \ingroup ff_deformed_generalized_gaussian_chain
 *
 * \sa sasfit_deformed_polymers.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymers_DLLEXP scalar sasfit_ff_deformed_generalized_gaussian_chain_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_deformed_generalized_gaussian_chain
 *
 * \sa sasfit_deformed_polymers.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymers_DLLEXP scalar sasfit_ff_deformed_generalized_gaussian_chain_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_deformed_generalized_gaussian_chain ################ */

/* ################ start ff_deformed_ring_polymer__bz_ ################ */
/** 
 * \defgroup ff_deformed_ring_polymer__bz_ deformed ring polymer (BZ)
 * \ingroup ff_plugins_deformed_textured
 *
 * \brief affinely deformed ring polymer with excluded volume (Bloomfield-Zimm distances)
 *
 * Affine deformation: the isotropic form factor evaluated at (q Rg)^2 = beta,
 * beta = q^2 [Rg_ll^2 cos^2(psi-theta_0) + Rg_perp^2 sin^2(psi-theta_0)]; theta_0 is the main deformation axis
 * on the detector, psi the direction of q. Uniaxial stretch at constant volume: Rg_ll = lambda Rg,
 * Rg_perp = Rg/sqrt(lambda). Only psi - theta_0 matters.
 * Isotropic part: ff_ringpolymerBZ, I = I0 2 int_0^1 (1-x) exp(-mu [x(1-x)]^a/((1-x)^a + x^a)) dx, a = 2nu,
 * mu = beta/(6 K) with K normalising the Guinier term; nu = 1/2: Casassa ring.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg_ll</td>
 *       <td>radius of gyration Rg_ll along the main deformation axis</td>
 *       <td>(default=12)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Rg_perp</td>
 *       <td>radius of gyration Rg_perp perpendicular to it</td>
 *       <td>(default=8)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Flory exponent nu (0.5 Gaussian, 0.588 good solvent)</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b theta_0</td>
 *       <td>theta_0: direction of the main deformation axis on the detector (deg)</td>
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
 * \ingroup ff_deformed_ring_polymer__bz_
 *
 * \sa sasfit_deformed_polymers.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymers_DLLEXP scalar sasfit_ff_deformed_ring_polymer__bz_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_deformed_ring_polymer__bz_
 *
 * \sa sasfit_deformed_polymers.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymers_DLLEXP scalar sasfit_ff_deformed_ring_polymer__bz__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_deformed_ring_polymer__bz_
 *
 * \sa sasfit_deformed_polymers.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymers_DLLEXP scalar sasfit_ff_deformed_ring_polymer__bz__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_deformed_ring_polymer__bz_ ################ */


#endif // this file

