/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_SHEARFLOW_POLYMERS_LIN_H
#define SASFIT_PLUGIN_SHEARFLOW_POLYMERS_LIN_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_shearflow_polymers_lin.h
 * Public available functions and descriptions of the shearflow_polymers_lin plugin.
 */

/**
 * \def sasfit_shearflow_polymer_lin_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_shearflow_polymers_lin_EXPORTS)
	#ifdef sasfit_shearflow_polymers_lin_DLLEXP
	#undef sasfit_shearflow_polymers_lin_DLLEXP
	#endif
	#define sasfit_shearflow_polymers_lin_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_shearflow_polymers_lin_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_shearflow_polymers_lin_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_shearflow_lin ################ */
/**
 * \defgroup ff_shearflow_lin shearflow_lin
 * \ingroup ff_devel
 *
 * \brief chain in shear flow, two-stage mean-square distance, arbitrary orientation of the flow frame
 *
 * Form factor of a chain in shear flow with the two-stage mean-square distance of Korolkovas et al. (2019) in
 * three dimensions: slopes b = R_g^2 (alpha^2 q_f^2 + beta^2 q_v^2 + gamma^2 q_g^2) up to the contour fraction fp
 * and c = R_g^2 (A^2 q_f^2 + B^2 q_v^2 + C^2 q_g^2) beyond; q_f, q_v, q_g are the components of q along the
 * flow, vorticity and velocity-gradient axes. With all slopes 1 this is the Debye function.
 * The flow frame is rotated by the Euler angles (phi, theta, psi; z-y-z) against the detector (x, y) and
 * the beam (z); varphi is the direction of q on the detector. phi = theta = psi = 0: flow along x,
 * vorticity along y, velocity gradient along the beam.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration R_g of the chain at rest (nm)</td>
 *       <td>(default=10)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b fp</td>
 *       <td>fraction f of the contour at which the slope changes (|fp| is used)</td>
 *       <td>(default=0.5)</td>
 *       <td>[-1;1]</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: first slope along the flow</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: first slope along the vorticity</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b gamma</td>
 *       <td>gamma: first slope along the velocity gradient</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b A</td>
 *       <td>A: second slope along the flow</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b B</td>
 *       <td>B: second slope along the vorticity</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b C</td>
 *       <td>C: second slope along the velocity gradient</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b phi (deg)</td>
 *       <td>Euler angle phi (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b theta (deg)</td>
 *       <td>Euler angle theta (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b psi (deg)</td>
 *       <td>Euler angle psi (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b varphi (deg)</td>
 *       <td>direction varphi of q on the detector (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy(</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(0)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>

 */

/**
 * \ingroup ff_shearflow_lin
 *
 * \sa sasfit_shearflow_polymers_lin.h, ff_devel
 */
sasfit_shearflow_polymers_lin_DLLEXP scalar sasfit_ff_shearflow_lin(scalar q, sasfit_param * p);

/**
 * \ingroup ff_shearflow_lin
 *
 * \sa sasfit_shearflow_lin.h, ff_devel
 */
sasfit_shearflow_polymers_lin_DLLEXP scalar sasfit_ff_shearflow_lin_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_shearflow_polymers_lin
 *
 * \sa sasfit_shearflow_polymers_lin.h, ff_devel
 */
sasfit_shearflow_polymers_lin_DLLEXP scalar sasfit_ff_shearflow_lin_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_shearflow_lin ################ */

/* ################ start ff_shearflow_lin_g1 ################ */
/**
 * \defgroup ff_shearflow_lin_g1 shearflow_lin_g1
 * \ingroup ff_devel
 *
 * \brief chain in shear flow, two-stage mean-square distance, averaged over the flow direction
 *
 * Form factor of a chain in shear flow with the two-stage mean-square distance of Korolkovas et al. (2019) in
 * three dimensions: slopes b = R_g^2 (alpha^2 q_f^2 + beta^2 q_v^2 + gamma^2 q_g^2) up to the contour fraction fp
 * and c = R_g^2 (A^2 q_f^2 + B^2 q_v^2 + C^2 q_g^2) beyond; q_f, q_v, q_g are the components of q along the
 * flow, vorticity and velocity-gradient axes. With all slopes 1 this is the Debye function.
 * The flow direction is averaged uniformly over phi_0 +- Delta_phi/2 in the detector plane (theta = psi = 0).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration R_g of the chain at rest (nm)</td>
 *       <td>(default=10)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b fp</td>
 *       <td>fraction f of the contour at which the slope changes (|fp| is used)</td>
 *       <td>(default=0.5)</td>
 *       <td>[-1;1]</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: first slope along the flow</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: first slope along the vorticity</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b gamma</td>
 *       <td>gamma: first slope along the velocity gradient</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b A</td>
 *       <td>A: second slope along the flow</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b B</td>
 *       <td>B: second slope along the vorticity</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b C</td>
 *       <td>C: second slope along the velocity gradient</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b varphi (deg)</td>
 *       <td>direction varphi of q on the detector (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b phi_0 (deg)</td>
 *       <td>mean flow direction phi_0 (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Delta_phi (deg)</td>
 *       <td>full width Delta_phi of the distribution of flow directions (deg)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(0)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_shearflow_lin_g1
 *
 * \sa sasfit_shearflow_polymers_lin.h, ff_devel
 */
sasfit_shearflow_polymers_lin_DLLEXP scalar sasfit_ff_shearflow_lin_g1(scalar q, sasfit_param * p);

/**
 * \ingroup ff_shearflow_lin_g1
 *
 * \sa sasfit_shearflow_polymers_lin.h, ff_devel
 */
sasfit_shearflow_polymers_lin_DLLEXP scalar sasfit_ff_shearflow_lin_g1_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_shearflow_lin_g1
 *
 * \sa sasfit_shearflow_polymers_lin.h, ff_devel
 */
sasfit_shearflow_polymers_lin_DLLEXP scalar sasfit_ff_shearflow_lin_g1_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_shearflow_lin_g1 ################ */

/* ################ start ff_shearflow_lin_g2 ################ */
/**
 * \defgroup ff_shearflow_lin_g2 shearflow_lin_g2
 * \ingroup ff_devel
 *
 * \brief chain in shear flow, two-stage mean-square distance, Legendre distribution of the Euler angle psi
 *
 * Form factor of a chain in shear flow with the two-stage mean-square distance of Korolkovas et al. (2019) in
 * three dimensions: slopes b = R_g^2 (alpha^2 q_f^2 + beta^2 q_v^2 + gamma^2 q_g^2) up to the contour fraction fp
 * and c = R_g^2 (A^2 q_f^2 + B^2 q_v^2 + C^2 q_g^2) beyond; q_f, q_v, q_g are the components of q along the
 * flow, vorticity and velocity-gradient axes. With all slopes 1 this is the Debye function.
 * The Euler angle psi is averaged over [0, pi] with the weight 1 + 5/2 P2 P_2(cos(psi-psi_0)) +
 * 9/2 P4 P_4(cos(psi-psi_0)) (phi = 0, theta = theta_0), divided by its mean over psi,
 * 1 + 5/8 P2 + 81/128 P4 (must be > 0), so that I(0) = I0.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration R_g of the chain at rest (nm)</td>
 *       <td>(default=10)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b fp</td>
 *       <td>fraction f of the contour at which the slope changes (|fp| is used)</td>
 *       <td>(default=0.5)</td>
 *       <td>[-1;1]</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: first slope along the flow</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: first slope along the vorticity</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b gamma</td>
 *       <td>gamma: first slope along the velocity gradient</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b A</td>
 *       <td>A: second slope along the flow</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b B</td>
 *       <td>B: second slope along the vorticity</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b C</td>
 *       <td>C: second slope along the velocity gradient</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b psi_0 (deg)</td>
 *       <td>centre psi_0 of the distribution (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b P2</td>
 *       <td>P2: weight of the second Legendre polynomial</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b P4</td>
 *       <td>P4: weight of the fourth Legendre polynomial</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b varphi (deg)</td>
 *       <td>direction varphi of q on the detector (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b theta_0 (deg)</td>
 *       <td>Euler angle theta_0 (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(0)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_shearflow_lin_g2
 *
 * \sa sasfit_shearflow_polymers_lin.h, ff_devel
 */
sasfit_shearflow_polymers_lin_DLLEXP scalar sasfit_ff_shearflow_lin_g2(scalar q, sasfit_param * p);

/**
 * \ingroup ff_shearflow_lin_g2
 *
 * \sa sasfit_shearflow_polymers_lin.h, ff_devel
 */
sasfit_shearflow_polymers_lin_DLLEXP scalar sasfit_ff_shearflow_lin_g2_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_shearflow_lin_g2
 *
 * \sa sasfit_shearflow_polymers_lin.h, ff_devel
 */
sasfit_shearflow_polymers_lin_DLLEXP scalar sasfit_ff_shearflow_lin_g2_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_shearflow_lin_g2 ################ */


#endif // this file

