/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#ifndef SASFIT_PLUGIN_SHEARFLOW_H
#define SASFIT_PLUGIN_SHEARFLOW_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_shearflow.h
 * Public available functions and descriptions of the shearflow plugin.
 */

/**
 * \def sasfit_shearflow_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_shearflow_EXPORTS)
	#ifdef sasfit_shearflow_DLLEXP
	#undef sasfit_shearflow_DLLEXP
	#endif
	#define sasfit_shearflow_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_shearflow_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_shearflow_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_polymer_under_shearflow ################ */
/**
 * \defgroup ff_polymer_under_shearflow Polymer under ShearFlow
 * \ingroup ff_devel
 *
 * \brief Rouse chain in steady shear flow (flow-vorticity plane), Korolkovas et al. 2019
 *
 * Form factor of a flexible chain in steady shear flow, measured in the flow-vorticity plane. The mean-square
 * distance of two segments a fraction mu = |n-m|/N apart gets, along the flow direction, the Rouse term
 * pi^4/180 (Wi mu cos(psi-theta_0))^2 (1 + mu - mu^2/4 - 2mu^3 + mu^4) (eq. 27 of Korolkovas A et al. (2019) Soft Matter 15, 371-380, doi:10.1039/c8sm02255k).
 * For nu != 1/2, mu is replaced by mu^(2nu) and the generalized Gaussian coil is used. Wi = 0 gives the
 * Debye function (generalized Gaussian coil). The intensity can be averaged over a sector of the detector.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration R_g of the chain at rest (nm)</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Wi</td>
 *       <td>Weissenberg number Wi = shear rate x longest Rouse time</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Flory exponent (0.5: theta solvent, 0.588: good solvent)</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b theta_0</td>
 *       <td>flow direction on the detector, measured from the horizontal (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b psi</td>
 *       <td>direction of q on the detector, measured from the horizontal (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Delta_theta_0</td>
 *       <td>full opening angle of the averaged sector theta_0 +- Delta_theta_0/2 (deg, 0: no average)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_polymer_under_shearflow
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_polymer_under_shearflow(scalar q, sasfit_param * p);

/**
 * \ingroup ff_polymer_under_shearflow
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_polymer_under_shearflow_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_polymer_under_shearflow
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_polymer_under_shearflow_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_polymer_under_shearflow ################ */


/* ################ start ff_polymer_under_shearflow1 ################ */
/**
 * \defgroup ff_polymer_under_shearflow1 Polymer under ShearFlow1
 * \ingroup ff_devel
 *
 * \brief chain in shear flow with power-law deformation of the segment distances
 *
 * Form factor of a chain in shear flow (flow-vorticity plane) with the empirical mean-square distance of
 * Korolkovas et al. (2019): <(q.r_nm)^2>/2 = (q R_g)^2 [mu + mu^xi k(psi)], mu = |n-m|/N,
 * k = sgn(B_x) B_x^2 cos^2(psi) + sgn(B_z) B_z^2 sin^2(psi). xi = 1 is an affine (rubber-like) deformation,
 * xi = 2 the small-mu limit of the Rouse chain.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration R_g (nm)</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b psi</td>
 *       <td>direction of q on the detector, from the flow direction (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>deformation exponent xi (1: affine, 2: Rouse)</td>
 *       <td>(default=1.5)</td>
 *       <td>[1;2]</td>
 *      </tr><tr>
 *       <td>\b Bx</td>
 *       <td>deformation amplitude B_x along the flow (negative: compression)</td>
 *       <td>(default=0.5)</td>
 *       <td>[-1;+inf)</td>
 *      </tr><tr>
 *       <td>\b Bz</td>
 *       <td>deformation amplitude B_z along the vorticity (negative: compression)</td>
 *       <td>(default=0)</td>
 *       <td>[-1;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_polymer_under_shearflow1
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_polymer_under_shearflow1(scalar q, sasfit_param * p);

/**
 * \ingroup ff_polymer_under_shearflow1
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_polymer_under_shearflow1_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_polymer_under_shearflow1
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_polymer_under_shearflow1_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_polymer_under_shearflow1 ################ */

/* ################ start ff_polymer_under_shearflow2 ################ */
/**
 * \defgroup ff_polymer_under_shearflow2 Polymer under ShearFlow2
 * \ingroup ff_devel
 *
 * \brief chain in shear flow with a two-stage mean-square distance (Korolkovas et al. 2019)
 *
 * Form factor of a chain in shear flow with a piecewise linear mean-square distance of two segments
 * (eqs. 17-20 of Korolkovas A et al. (2019) Soft Matter 15, 371-380, doi:10.1039/c8sm02255k): slope b = R_g^2 q^2 (alpha^2 cos^2 + beta^2 sin^2) up to the
 * contour fraction f and c = R_g^2 q^2 (gamma^2 cos^2 + delta^2 sin^2) beyond (angles psi - theta_0).
 * alpha = beta = gamma = delta = 1 gives the Debye function. Closed form, evaluated without cancellation.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration R_g of the chain at rest (nm)</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b f</td>
 *       <td>fraction f of the contour at which the slope changes</td>
 *       <td>(default=0.5)</td>
 *       <td>[0;1]</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: first slope of the mean-square distance along the flow</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: first slope along the vorticity</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b gamma</td>
 *       <td>gamma: second slope along the flow</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>delta: second slope along the vorticity</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b theta_0</td>
 *       <td>flow direction on the detector, from the horizontal (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b psi</td>
 *       <td>direction of q on the detector, from the horizontal (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Delta_theta_0</td>
 *       <td>full opening angle of the averaged sector (deg, 0: no average)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_polymer_under_shearflow2
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_polymer_under_shearflow2(scalar q, sasfit_param * p);

/**
 * \ingroup ff_polymer_under_shearflow2
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_polymer_under_shearflow2_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_polymer_under_shearflow2
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_polymer_under_shearflow2_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_polymer_under_shearflow2 ################ */


/* ################ start ff_ring_under_shearflow ################ */
/**
 * \defgroup ff_ring_under_shearflow Ring under ShearFlow
 * \ingroup ff_devel
 *
 * \brief Rouse ring polymer in steady shear flow (flow-vorticity plane)
 *
 * Ring polymer in steady shear flow, the ring version of Polymer under ShearFlow. The mean-square distance
 * of two segments has the ring term mu = (x(1-x))^(2nu) and, along the flow direction, the Rouse-mode sum of a
 * ring pi^4/1440 (Wi cos(psi-theta_0))^2 (mu^2 + 2mu^3). With the excluded volume ring of Bensafi et al. for
 * nu != 1/2. Wi = 0 gives the ring form factor (Casassa ring for nu = 1/2). R_g is that of the ring.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg of the RING at rest (nm)</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Wi</td>
 *       <td>Weissenberg number Wi = shear rate x longest Rouse time</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Flory exponent (0.5: theta solvent, 0.588: good solvent)</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b theta_0</td>
 *       <td>flow direction on the detector, measured from the horizontal (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b psi</td>
 *       <td>direction of q on the detector, measured from the horizontal (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Delta theta_0</td>
 *       <td>full opening angle of the averaged sector theta_0 +- Delta_theta_0/2 (deg, 0: no average)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_ring_under_shearflow
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_ring_under_shearflow(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ring_under_shearflow
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_ring_under_shearflow_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ring_under_shearflow
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_ring_under_shearflow_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_ring_under_shearflow ################ */


/* ################ start ff_ring_under_shearflow1 ################ */
/**
 * \defgroup ff_ring_under_shearflow1 Ring under ShearFlow1
 * \ingroup ff_devel
 *
 * \brief ring polymer in shear flow (power-law deformation); NOTE: Rg is that of the LINEAR chain of the same length, the ring has Rg/sqrt(2)
 *
 * Ring version of Polymer under ShearFlow1: the exponent is (q R_g)^2 r(x) r(1-x) with
 * r(mu) = mu + mu^xi (B_x^2 cos^2(psi) - B_z^2 sin^2(psi)). Without deformation this is the Casassa ring;
 * R_g is that of the linear chain of the same length (the ring has R_g/sqrt(2)).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>Rg of the LINEAR chain with the same contour length (nm); the ring itself has Rg/sqrt(2)</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b psi</td>
 *       <td>direction of q on the detector, from the flow direction (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>deformation exponent xi (1: affine, 2: Rouse)</td>
 *       <td>(default=1.5)</td>
 *       <td>[1;2]</td>
 *      </tr><tr>
 *       <td>\b Bx</td>
 *       <td>deformation amplitude B_x along the flow</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Bz</td>
 *       <td>deformation amplitude B_z along the vorticity (compression)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_ring_under_shearflow1
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_ring_under_shearflow1(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ring_under_shearflow1
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_ring_under_shearflow1_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ring_under_shearflow1
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_ring_under_shearflow1_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_ring_under_shearflow1 ################ */

/* ################ start ff_ring_under_shearflow2 ################ */
/**
 * \defgroup ff_ring_under_shearflow2 Ring under ShearFlow2
 * \ingroup ff_devel
 *
 * \brief ring polymer in shear flow with a two-stage mean-square distance
 *
 * Ring version of Polymer under ShearFlow2: the path t(x) along the ring is piecewise linear with the slopes
 * b (x < f and x > 1-f) and c in between, scaled so that t(1) = 1 without deformation; the exponent is
 * 2 (q R_g)^2 t(x) (t(1) - t(x)). alpha = beta = gamma = delta = 1 gives the Casassa ring (R_g of the ring).
 * f must not exceed 1/2.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg of the RING at rest (nm)</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b f</td>
 *       <td>fraction f of the contour (from both ends of the path) with the first slope</td>
 *       <td>(default=0.5)</td>
 *       <td>[0;0.5]</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: first slope of the mean-square distance along the flow</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: first slope along the vorticity</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b gamma</td>
 *       <td>gamma: second slope along the flow</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>delta: second slope along the vorticity</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b theta_0</td>
 *       <td>flow direction on the detector, from the horizontal (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b psi</td>
 *       <td>direction of q on the detector, from the horizontal (deg)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Delta_theta_0</td>
 *       <td>full opening angle of the averaged sector (deg, 0: no average)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_ring_under_shearflow2
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_ring_under_shearflow2(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ring_under_shearflow2
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_ring_under_shearflow2_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ring_under_shearflow2
 *
 * \sa sasfit_shearflow.h, ff_devel
 */
sasfit_shearflow_DLLEXP scalar sasfit_ff_ring_under_shearflow2_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_ring_under_shearflow2 ################ */

#endif // this file

