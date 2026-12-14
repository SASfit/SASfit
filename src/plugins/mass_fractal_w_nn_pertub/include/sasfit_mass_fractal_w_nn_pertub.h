/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#ifndef SASFIT_PLUGIN_MASS_FRACTAL_W_NN_PERTUB_H
#define SASFIT_PLUGIN_MASS_FRACTAL_W_NN_PERTUB_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_mass_fractal_w_nn_pertub.h
 * Public available functions and descriptions of the mass_fractal_w_nn_pertub plugin.
 */

/**
 * \def sasfit_mass_fractal_w_nn_pertub_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_mass_fractal_w_nn_pertub_EXPORTS)
	#ifdef sasfit_mass_fractal_w_nn_pertub_DLLEXP
	#undef sasfit_mass_fractal_w_nn_pertub_DLLEXP
	#endif
	#define sasfit_mass_fractal_w_nn_pertub_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_mass_fractal_w_nn_pertub_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_mass_fractal_w_nn_pertub_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start sq_mass_fractal_incl__nn_pertubation ################ */
/**
 * \defgroup sq_mass_fractal_incl__nn_pertubation mass fractal incl. nn pertubation
 * \ingroup sq_plugins_fractal_objects
 *
 * \brief Mass fractal of N spheres with z1 nearest neighbours at contact 2R plus an exponential fractal tail
 *
 * [Dimon et al., Phys. Rev. Lett. 57, 595 (1986); in this form S3 of Larsen, Pedersen & Arleth, J. Appl. Cryst. 53 (2020)]:
 * S = 1 + z1 j0(2qR) + zA int_2R^inf r^(D-1) exp(-r/xi) j0(qr) dr,
 * zA chosen so that S(0) = N (requires N - z1 - 1 not negative).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>radius R of the spheres; nearest neighbours at 2R</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b z1</td>
 *       <td>number z1 of nearest neighbours in contact</td>
 *       <td>(default=3)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>cut-off length xi of the fractal correlations</td>
 *       <td>(default=100)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>mass fractal dimension D</td>
 *       <td>(default=2)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b N</td>
 *       <td>number N of particles per cluster, S(0) = N</td>
 *       <td>(default=100)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_mass_fractal_incl__nn_pertubation
 *
 * \sa sasfit_mass_fractal_w_nn_pertub.h, sq_plugins_fractal_objects
 */
sasfit_mass_fractal_w_nn_pertub_DLLEXP scalar sasfit_sq_mass_fractal_incl__nn_pertubation(scalar q, sasfit_param * p);

/**
 * \ingroup sq_mass_fractal_incl__nn_pertubation
 *
 * \sa sasfit_mass_fractal_w_nn_pertub.h, sq_plugins_fractal_objects
 */
sasfit_mass_fractal_w_nn_pertub_DLLEXP scalar sasfit_sq_mass_fractal_incl__nn_pertubation_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_mass_fractal_incl__nn_pertubation
 *
 * \sa sasfit_mass_fractal_w_nn_pertub.h, sq_plugins_fractal_objects
 */
sasfit_mass_fractal_w_nn_pertub_DLLEXP scalar sasfit_sq_mass_fractal_incl__nn_pertubation_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_mass_fractal_incl__nn_pertubation ################ */

/* ################ start sq_rlca_incl_nn_pertubation ################ */
/**
 * \defgroup sq_rlca_incl_nn_pertubation RLCA incl. nn pertubation
 * \ingroup sq_plugins_fractal_objects
 *
 * \brief Structure factor of a reaction-limited (RLCA) cluster of N spheres: contact peak, near-neighbour shell and cut-off fractal tail
 *
 * [Lattuada, Wu & Morbidelli, J. Colloid Interface Sci. 268, 106 (2003)]: g(r) with N-dependent fits,
 * D_f = 2.05; S(0) = N. Meant for clusters of more than a few particles (the fits give g(r) below 0 for N below 3).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>radius R of the primary spheres</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b N</td>
 *       <td>number N of primary particles per cluster</td>
 *       <td>(default=100)</td>
 *       <td>[1;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_rlca_incl_nn_pertubation
 *
 * \sa sasfit_mass_fractal_w_nn_pertub.h, sq_plugins_fractal_objects
 */
sasfit_mass_fractal_w_nn_pertub_DLLEXP scalar sasfit_sq_rlca_incl_nn_pertubation(scalar q, sasfit_param * p);

/**
 * \ingroup sq_rlca_incl_nn_pertubation
 *
 * \sa sasfit_mass_fractal_w_nn_pertub.h, sq_plugins_fractal_objects
 */
sasfit_mass_fractal_w_nn_pertub_DLLEXP scalar sasfit_sq_rlca_incl_nn_pertubation_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_rlca_incl_nn_pertubation
 *
 * \sa sasfit_mass_fractal_w_nn_pertub.h, sq_plugins_fractal_objects
 */
sasfit_mass_fractal_w_nn_pertub_DLLEXP scalar sasfit_sq_rlca_incl_nn_pertubation_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_RLCA_incl_nn_pertubation ################ */

/* ################ start sq_DLCA_incl_nn_pertubation ################ */
/**
 * \defgroup sq_dlca_incl_nn_pertubation DLCA incl. nn pertubation
 * \ingroup sq_plugins_fractal_objects
 *
 * \brief Structure factor of a diffusion-limited (DLCA) cluster of N spheres: contact peak, near-neighbour shell and cut-off fractal tail
 *
 * [Lattuada, Wu & Morbidelli, J. Colloid Interface Sci. 268, 106 (2003)]: g(r) with N-dependent fits,
 * D_f = 1.85; S(0) = N. Meant for clusters of more than a few particles (the fits give g(r) below 0 for N below 4).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>radius R of the primary spheres</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b N</td>
 *       <td>number N of primary particles per cluster</td>
 *       <td>(default=100)</td>
 *       <td>[1;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_dlca_incl_nn_pertubation
 *
 * \sa sasfit_mass_fractal_w_nn_pertub.h, sq_plugins_fractal_objects
 */
sasfit_mass_fractal_w_nn_pertub_DLLEXP scalar sasfit_sq_dlca_incl_nn_pertubation(scalar q, sasfit_param * p);

/**
 * \ingroup sq_dlca_incl_nn_pertubation
 *
 * \sa sasfit_mass_fractal_w_nn_pertub.h, sq_plugins_fractal_objects
 */
sasfit_mass_fractal_w_nn_pertub_DLLEXP scalar sasfit_sq_dlca_incl_nn_pertubation_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_dlca_incl_nn_pertubation
 *
 * \sa sasfit_mass_fractal_w_nn_pertub.h, sq_plugins_fractal_objects
 */
sasfit_mass_fractal_w_nn_pertub_DLLEXP scalar sasfit_sq_dlca_incl_nn_pertubation_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_dlca_incl_nn_pertubation ################ */


#endif // this file

