/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_DEFORMED_POLYMER_NETWORK_H
#define SASFIT_PLUGIN_DEFORMED_POLYMER_NETWORK_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_deformed_polymer_network.h
 * Public available functions and descriptions of the deformed_polymer_network plugin.
 */

/**
 * \def sasfit_deformed_polymer_network_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_deformed_polymer_network_EXPORTS)
	#ifdef sasfit_deformed_polymer_network_DLLEXP
	#undef sasfit_deformed_polymer_network_DLLEXP
	#endif
	#define sasfit_deformed_polymer_network_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_deformed_polymer_network_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_deformed_polymer_network_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_we__deformed_polym__netw_ ################ */
/** 
 * \defgroup ff_we__deformed_polym__netw_ WE: deformed polym. netw.
 * \ingroup ff_plugins_deformed_textured
 *
 * \brief labelled chain in a uniaxially stretched network, Warner-Edwards tube model (2D)
 *
 * Labelled chain in a network stretched uniaxially by lambda along delta (detector plane), lambda_ll = lambda,
 * lambda_perp = lambda^(-1/2). Tube model (Warner & Edwards 1978; Straube et al., Macromolecules 27 (1994) 7681,
 * eq. 11): I = I0 2 int_0^1 (1-x) K(x) dx (ring: K(x(1-x)), Rg of the linear chain, Rg_ring^2 = Rg^2/2),
 * Q_ll = q Rg cos(psi-delta), Q_perp = q Rg sin(psi-delta).
 * ln K = sum_mu [-Q_mu^2 lambda_mu^2 x - Q_mu^2 (1 - lambda_mu^2) xi_mu (1 - exp(-x/xi_mu))],
 * xi_mu = d_mu^2/(2 sqrt(6) Rg^2), d_mu = d0 lambda_mu^nu. d0 -> 0: affine chain, d0 -> inf: undeformed chain.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg of the undeformed linear chain</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b d0</td>
 *       <td>tube diameter d0 of the undeformed network</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>exponent nu of the tube deformation d = d0 lambda^nu (0.5 networks, 1 affine)</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>stretch ratio lambda along delta</td>
 *       <td>(default=1.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b psi</td>
 *       <td>psi: direction of q on the detector (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>delta: stretching direction on the detector (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_we__deformed_polym__netw_
 *
 * \sa sasfit_deformed_polymer_network.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymer_network_DLLEXP scalar sasfit_ff_we__deformed_polym__netw_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_we__deformed_polym__netw_
 *
 * \sa sasfit_deformed_polymer_network.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymer_network_DLLEXP scalar sasfit_ff_we__deformed_polym__netw__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_we__deformed_polym__netw_
 *
 * \sa sasfit_deformed_polymer_network.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymer_network_DLLEXP scalar sasfit_ff_we__deformed_polym__netw__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_we__deformed_polym__netw_ ################ */

/* ################ start ff_hsh__deformed_polym__netw_ ################ */
/** 
 * \defgroup ff_hsh__deformed_polym__netw_ HSH: deformed polym. netw.
 * \ingroup ff_plugins_deformed_textured
 *
 * \brief labelled chain in a uniaxially stretched network, Heinrich-Straube-Helmis tube model (2D)
 *
 * Labelled chain in a network stretched uniaxially by lambda along delta (detector plane), lambda_ll = lambda,
 * lambda_perp = lambda^(-1/2). Tube model (Warner & Edwards 1978; Straube et al., Macromolecules 27 (1994) 7681,
 * eq. 11): I = I0 2 int_0^1 (1-x) K(x) dx (ring: K(x(1-x)), Rg of the linear chain, Rg_ring^2 = Rg^2/2),
 * Q_ll = q Rg cos(psi-delta), Q_perp = q Rg sin(psi-delta).
 * HSH: one tube diameter for the direction of q, d_psi = d0 (lambda_ll^2 cos^2 + lambda_perp^2 sin^2)^nu,
 * xi = d_psi^2/(2 sqrt(6) Rg^2), and a retraction coefficient gamma >= 1 (A. Blanchard 2004):
 * ln K = sum_mu [-Q_mu^2 lambda_mu^2 (x/gamma - xi (1 - exp(-x/(gamma xi)))) - Q_mu^2 xi (1 - exp(-x/xi))].
 * gamma = 1: WE expression with xi_psi.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg of the undeformed linear chain</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b d0</td>
 *       <td>tube diameter d0 of the undeformed network</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>exponent nu of the tube deformation d = d0 lambda^nu (0.5 networks, 1 affine)</td>
 *       <td>(default=0.5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>stretch ratio lambda along delta</td>
 *       <td>(default=1.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b gamma</td>
 *       <td>retraction coefficient gamma of the chain in the tube (1: none)</td>
 *       <td>(default=1.5)</td>
 *       <td>[1;+inf)</td>
 *      </tr><tr>
 *       <td>\b psi</td>
 *       <td>psi: direction of q on the detector (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>delta: stretching direction on the detector (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_hsh__deformed_polym__netw_
 *
 * \sa sasfit_deformed_polymer_network.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymer_network_DLLEXP scalar sasfit_ff_hsh__deformed_polym__netw_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_hsh__deformed_polym__netw_
 *
 * \sa sasfit_deformed_polymer_network.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymer_network_DLLEXP scalar sasfit_ff_hsh__deformed_polym__netw__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_hsh__deformed_polym__netw_
 *
 * \sa sasfit_deformed_polymer_network.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymer_network_DLLEXP scalar sasfit_ff_hsh__deformed_polym__netw__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_hsh__deformed_polym__netw_ ################ */


/* ################ start ff_we__deformed_ringpolym__netw_ ################ */
/** 
 * \defgroup ff_we__deformed_ringpolym__netw_ WE: deformed ring polym. netw.
 * \ingroup ff_plugins_deformed_textured
 *
 * \brief labelled ring in a uniaxially stretched network, Warner-Edwards tube model (2D)
 *
 * Labelled chain in a network stretched uniaxially by lambda along delta (detector plane), lambda_ll = lambda,
 * lambda_perp = lambda^(-1/2). Tube model (Warner & Edwards 1978; Straube et al., Macromolecules 27 (1994) 7681,
 * eq. 11): I = I0 2 int_0^1 (1-x) K(x) dx (ring: K(x(1-x)), Rg of the linear chain, Rg_ring^2 = Rg^2/2),
 * Q_ll = q Rg cos(psi-delta), Q_perp = q Rg sin(psi-delta).
 * ln K = sum_mu [-Q_mu^2 lambda_mu^2 x - Q_mu^2 (1 - lambda_mu^2) xi_mu (1 - exp(-x/xi_mu))],
 * xi_mu = d_mu^2/(2 sqrt(6) Rg^2), d_mu = d0 lambda_mu^nu. d0 -> 0: affine chain, d0 -> inf: undeformed chain.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg of the undeformed linear chain</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b d0</td>
 *       <td>tube diameter d0 of the undeformed network</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>exponent nu of the tube deformation d = d0 lambda^nu (0.5 networks, 1 affine)</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>stretch ratio lambda along delta</td>
 *       <td>(default=1.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b psi</td>
 *       <td>psi: direction of q on the detector (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>delta: stretching direction on the detector (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_we__deformed_ringpolym__netw_
 *
 * \sa sasfit_deformed_polymer_network.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymer_network_DLLEXP scalar sasfit_ff_we__deformed_ringpolym__netw_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_we__deformed_ringpolym__netw_
 *
 * \sa sasfit_deformed_polymer_network.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymer_network_DLLEXP scalar sasfit_ff_we__deformed_ringpolym__netw__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_we__deformed_ringpolym__netw_
 *
 * \sa sasfit_deformed_polymer_network.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymer_network_DLLEXP scalar sasfit_ff_we__deformed_ringpolym__netw__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_we__deformed_ringpolym__netw_ ################ */

/* ################ start ff_hsh__deformed_ringpolym__netw_ ################ */
/** 
 * \defgroup ff_hsh__deformed_ringpolym__netw_ HSH: deformed ring polym. netw.
 * \ingroup ff_plugins_deformed_textured
 *
 * \brief labelled ring in a uniaxially stretched network, Heinrich-Straube-Helmis tube model (2D)
 *
 * Labelled chain in a network stretched uniaxially by lambda along delta (detector plane), lambda_ll = lambda,
 * lambda_perp = lambda^(-1/2). Tube model (Warner & Edwards 1978; Straube et al., Macromolecules 27 (1994) 7681,
 * eq. 11): I = I0 2 int_0^1 (1-x) K(x) dx (ring: K(x(1-x)), Rg of the linear chain, Rg_ring^2 = Rg^2/2),
 * Q_ll = q Rg cos(psi-delta), Q_perp = q Rg sin(psi-delta).
 * HSH: one tube diameter for the direction of q, d_psi = d0 (lambda_ll^2 cos^2 + lambda_perp^2 sin^2)^nu,
 * xi = d_psi^2/(2 sqrt(6) Rg^2), and a retraction coefficient gamma >= 1 (A. Blanchard 2004):
 * ln K = sum_mu [-Q_mu^2 lambda_mu^2 (x/gamma - xi (1 - exp(-x/(gamma xi)))) - Q_mu^2 xi (1 - exp(-x/xi))].
 * gamma = 1: WE expression with xi_psi.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg of the undeformed linear chain</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b d0</td>
 *       <td>tube diameter d0 of the undeformed network</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>exponent nu of the tube deformation d = d0 lambda^nu (0.5 networks, 1 affine)</td>
 *       <td>(default=0.5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>stretch ratio lambda along delta</td>
 *       <td>(default=1.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b gamma</td>
 *       <td>retraction coefficient gamma of the chain in the tube (1: none)</td>
 *       <td>(default=1.5)</td>
 *       <td>[1;+inf)</td>
 *      </tr><tr>
 *       <td>\b psi</td>
 *       <td>psi: direction of q on the detector (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>delta: stretching direction on the detector (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_hsh__deformed_ringpolym__netw_
 *
 * \sa sasfit_deformed_polymer_network.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymer_network_DLLEXP scalar sasfit_ff_hsh__deformed_ringpolym__netw_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_hsh__deformed_ringpolym__netw_
 *
 * \sa sasfit_deformed_polymer_network.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymer_network_DLLEXP scalar sasfit_ff_hsh__deformed_ringpolym__netw__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_hsh__deformed_ringpolym__netw_
 *
 * \sa sasfit_deformed_polymer_network.h, ff_plugins_deformed_textured
 */
sasfit_deformed_polymer_network_DLLEXP scalar sasfit_ff_hsh__deformed_ringpolym__netw__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_hsh__deformed_ringpolym__netw_ ################ */

#endif // this file

