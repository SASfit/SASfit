/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_MULTI_LAMELLAR_H
#define SASFIT_PLUGIN_MULTI_LAMELLAR_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_multi_lamellar.h
 * Public available functions and descriptions of the multi_lamellar plugin.
 */

/**
 * \def sasfit_multi_lamellar_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_multi_lamellar_EXPORTS)
	#ifdef sasfit_multi_lamellar_DLLEXP
	#undef sasfit_multi_lamellar_DLLEXP
	#endif
	#define sasfit_multi_lamellar_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_multi_lamellar_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_multi_lamellar_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start sq_perfect_ordered ################ */
/**
 * \defgroup sq_perfect_ordered Perfect Finite Stack
 * \ingroup sq_plugins_multi_lamellar
 *
 * \brief Finite stack of N equidistant layers: S(q) = Nu + N + 2 sum_{k=1}^{N-1} (N-k) cos(k q d) = Nu + sin^2(N q d/2)/sin^2(q d/2)
 *
 * Structure factor of a stack of N parallel layers with mean spacing d,
 * S(q) = Nu + S_N(q),   S_N(q) = N + 2 sum_{k=1}^{N-1} (N-k) c_k(q), with
 * c_k = cos(k q d) (no disorder; the closed form sin^2(N q d/2)/sin^2(q d/2) is used for N < 0).
 * S_N(0) = N^2 and S_N -> N between the Bragg peaks q = 2 pi n/d. Non-integer |N| interpolate linearly between
 * S_floor(|N|) and S_floor(|N|)+1; the sign of N does not change the result.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td>number N of layers in the stack, |N| is used</td>
 *       <td>(default=10)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>stacking distance d (repeat distance)</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Nu</td>
 *       <td>additive constant Nu (diffuse scattering)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_perfect_ordered
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_perfect_ordered(scalar q, sasfit_param * p);

/**
 * \ingroup sq_perfect_ordered
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_perfect_ordered_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_perfect_ordered
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_perfect_ordered_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_perfect_ordered ################ */

/* ################ start sq_perfect_ordered_sum ################ */
/**
 * \defgroup sq_perfect_ordered_sum Perfect Finite Stack (polydisp.,sum.)
 * \ingroup sq_plugins_multi_lamellar
 *
 * \brief Finite stack of N equidistant layers: S(q) = Nu + N + 2 sum_{k=1}^{N-1} (N-k) cos(k q d) = Nu + sin^2(N q d/2)/sin^2(q d/2) (Gaussian distribution of N, sum)
 *
 * Structure factor of a stack of N parallel layers with mean spacing d,
 * S(q) = Nu + S_N(q),   S_N(q) = N + 2 sum_{k=1}^{N-1} (N-k) c_k(q), with
 * c_k = cos(k q d) (no disorder; the closed form sin^2(N q d/2)/sin^2(q d/2) is used for N < 0).
 * S_N(0) = N^2 and S_N -> N between the Bragg peaks q = 2 pi n/d. Non-integer |N| interpolate linearly between
 * S_floor(|N|) and S_floor(|N|)+1; the sign of N does not change the result.
 * Stack sizes distributed: S = Nu + sum_n g_n S_N(n) / sum_n g_n with Gaussian weights g_n = exp(-(n-floor|N|)^2/(2 sigma^2)),
 * n = round(floor|N| - 2 sigma) ... round(floor|N| + 2 sigma), sigma = sqrt(|N|) for |N| >= 5, else (|N|-1)/2.
 * [2026-12-13: weights normalised; scratch values no longer written into the parameter block]
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td>number N of layers in the stack (mean of the distribution), |N| is used</td>
 *       <td>(default=10)</td>
 *       <td>|N| > 1</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>stacking distance d (repeat distance)</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Nu</td>
 *       <td>additive constant Nu (diffuse scattering)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_perfect_ordered_sum
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_perfect_ordered_sum(scalar q, sasfit_param * p);

/**
 * \ingroup sq_perfect_ordered_sum
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_perfect_ordered_sum_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_perfect_ordered_sum
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_perfect_ordered_sum_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_perfect_ordered_sum ################ */

/* ################ start sq_perfect_ordered_sd ################ */
/**
 * \defgroup sq_perfect_ordered_sd Perfect Finite Stack (polydisp.,int.)
 * \ingroup sq_plugins_multi_lamellar
 *
 * \brief Finite stack of N equidistant layers: S(q) = Nu + N + 2 sum_{k=1}^{N-1} (N-k) cos(k q d) = Nu + sin^2(N q d/2)/sin^2(q d/2) (Gaussian distribution of N, integral)
 *
 * Structure factor of a stack of N parallel layers with mean spacing d,
 * S(q) = Nu + S_N(q),   S_N(q) = N + 2 sum_{k=1}^{N-1} (N-k) c_k(q), with
 * c_k = cos(k q d) (no disorder; the closed form sin^2(N q d/2)/sin^2(q d/2) is used for N < 0).
 * S_N(0) = N^2 and S_N -> N between the Bragg peaks q = 2 pi n/d. Non-integer |N| interpolate linearly between
 * S_floor(|N|) and S_floor(|N|)+1; the sign of N does not change the result.
 * Stack sizes distributed continuously: S = Nu + int G(x) S_x dx / int G(x) dx with a Gaussian G(x) of mean |N| and width
 * sigma = sqrt(|N|) for |N| >= 5, else (|N|-1)/2, truncated to [|N| - 2 sigma, |N| + 12 sigma]; S_x linear between
 * the integers, so that the integral is exact per interval. [2026-12-13: normalised by the weight of the truncated
 * Gaussian; the parameters are no longer modified]
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td>number N of layers in the stack (mean of the distribution), |N| is used</td>
 *       <td>(default=10)</td>
 *       <td>|N| > 1</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>stacking distance d (repeat distance)</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Nu</td>
 *       <td>additive constant Nu (diffuse scattering)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_perfect_ordered_sd
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_perfect_ordered_sd(scalar q, sasfit_param * p);

/**
 * \ingroup sq_perfect_ordered_sd
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_perfect_ordered_sd_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_perfect_ordered_sd
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_perfect_ordered_sd_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_perfect_ordered_sd ################ */


/* ################ start sq_thermaldisorder ################ */
/**
 * \defgroup sq_thermaldisorder Thermal Disorder
 * \ingroup sq_plugins_multi_lamellar
 *
 * \brief Finite stack with thermal (first-kind) disorder: S(q) = Nu + N (1-exp(-q^2 Delta^2/2)) + exp(-q^2 Delta^2/2) S_perfect(q)
 *
 * Structure factor of a stack of N parallel layers with mean spacing d,
 * S(q) = Nu + S_N(q),   S_N(q) = N + 2 sum_{k=1}^{N-1} (N-k) c_k(q), with
 * c_k = cos(k q d) exp(-q^2 Delta^2/2): the layers fluctuate about the sites of a perfect lattice; Delta^2 is the mean square relative displacement of two layers (Debye-Waller factor).
 * S_N(0) = N^2 and S_N -> N between the Bragg peaks q = 2 pi n/d. Non-integer |N| interpolate linearly between
 * S_floor(|N|) and S_floor(|N|)+1; the sign of N does not change the result.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td>number N of layers in the stack, |N| is used</td>
 *       <td>(default=10)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>stacking distance d (repeat distance)</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Delta</td>
 *       <td>rms relative displacement Delta of two layers (Debye-Waller factor exp(-q^2 Delta^2/2))</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Nu</td>
 *       <td>additive constant Nu (diffuse scattering)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_thermaldisorder
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_thermaldisorder(scalar q, sasfit_param * p);

/**
 * \ingroup sq_thermaldisorder
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_thermaldisorder_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_thermaldisorder
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_thermaldisorder_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_thermaldisorder ################ */

/* ################ start sq_thermaldisorder_sum ################ */
/**
 * \defgroup sq_thermaldisorder_sum Thermal Disorder (polydisp.,sum.)
 * \ingroup sq_plugins_multi_lamellar
 *
 * \brief Finite stack with thermal (first-kind) disorder: S(q) = Nu + N (1-exp(-q^2 Delta^2/2)) + exp(-q^2 Delta^2/2) S_perfect(q) (Gaussian distribution of N, sum)
 *
 * Structure factor of a stack of N parallel layers with mean spacing d,
 * S(q) = Nu + S_N(q),   S_N(q) = N + 2 sum_{k=1}^{N-1} (N-k) c_k(q), with
 * c_k = cos(k q d) exp(-q^2 Delta^2/2): the layers fluctuate about the sites of a perfect lattice; Delta^2 is the mean square relative displacement of two layers (Debye-Waller factor).
 * S_N(0) = N^2 and S_N -> N between the Bragg peaks q = 2 pi n/d. Non-integer |N| interpolate linearly between
 * S_floor(|N|) and S_floor(|N|)+1; the sign of N does not change the result.
 * Stack sizes distributed: S = Nu + sum_n g_n S_N(n) / sum_n g_n with Gaussian weights g_n = exp(-(n-floor|N|)^2/(2 sigma^2)),
 * n = round(floor|N| - 2 sigma) ... round(floor|N| + 2 sigma), sigma = sqrt(|N|) for |N| >= 5, else (|N|-1)/2.
 * [2026-12-13: weights normalised; scratch values no longer written into the parameter block]
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td>number N of layers in the stack (mean of the distribution), |N| is used</td>
 *       <td>(default=10)</td>
 *       <td>|N| > 1</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>stacking distance d (repeat distance)</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Delta</td>
 *       <td>rms relative displacement Delta of two layers (Debye-Waller factor exp(-q^2 Delta^2/2))</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Nu</td>
 *       <td>additive constant Nu (diffuse scattering)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_thermaldisorder_sum
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_thermaldisorder_sum(scalar q, sasfit_param * p);

/**
 * \ingroup sq_thermaldisorder_sum
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_thermaldisorder_sum_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_thermaldisorder_sum
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_thermaldisorder_sum_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_thermaldisorder_sum ################ */

/* ################ start sq_thermaldisorder_sd ################ */
/**
 * \defgroup sq_thermaldisorder_sd Thermal Disorder (polydisp.,int.)
 * \ingroup sq_plugins_multi_lamellar
 *
 * \brief Finite stack with thermal (first-kind) disorder: S(q) = Nu + N (1-exp(-q^2 Delta^2/2)) + exp(-q^2 Delta^2/2) S_perfect(q) (Gaussian distribution of N, integral)
 *
 * Structure factor of a stack of N parallel layers with mean spacing d,
 * S(q) = Nu + S_N(q),   S_N(q) = N + 2 sum_{k=1}^{N-1} (N-k) c_k(q), with
 * c_k = cos(k q d) exp(-q^2 Delta^2/2): the layers fluctuate about the sites of a perfect lattice; Delta^2 is the mean square relative displacement of two layers (Debye-Waller factor).
 * S_N(0) = N^2 and S_N -> N between the Bragg peaks q = 2 pi n/d. Non-integer |N| interpolate linearly between
 * S_floor(|N|) and S_floor(|N|)+1; the sign of N does not change the result.
 * Stack sizes distributed continuously: S = Nu + int G(x) S_x dx / int G(x) dx with a Gaussian G(x) of mean |N| and width
 * sigma = sqrt(|N|) for |N| >= 5, else (|N|-1)/2, truncated to [|N| - 2 sigma, |N| + 12 sigma]; S_x linear between
 * the integers, so that the integral is exact per interval. [2026-12-13: normalised by the weight of the truncated
 * Gaussian; the parameters are no longer modified]
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td>number N of layers in the stack (mean of the distribution), |N| is used</td>
 *       <td>(default=10)</td>
 *       <td>|N| > 1</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>stacking distance d (repeat distance)</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Delta</td>
 *       <td>rms relative displacement Delta of two layers (Debye-Waller factor exp(-q^2 Delta^2/2))</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Nu</td>
 *       <td>additive constant Nu (diffuse scattering)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_thermaldisorder_sd
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_thermaldisorder_sd(scalar q, sasfit_param * p);

/**
 * \ingroup sq_thermaldisorder_sd
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_thermaldisorder_sd_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_thermaldisorder_sd
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_thermaldisorder_sd_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_thermaldisorder_sd ################ */

/* ################ start sq_paracrystalline ################ */
/**
 * \defgroup sq_paracrystalline Paracrystalline
 * \ingroup sq_plugins_multi_lamellar
 *
 * \brief Finite paracrystalline stack (disorder of the second kind): c_k = cos(k q d) exp(-k q^2 Delta^2/2)
 *
 * Structure factor of a stack of N parallel layers with mean spacing d,
 * S(q) = Nu + S_N(q),   S_N(q) = N + 2 sum_{k=1}^{N-1} (N-k) c_k(q), with
 * c_k = cos(k q d) exp(-k q^2 Delta^2/2): the nearest-neighbour distances fluctuate independently with rms Delta (Hosemann paracrystal), the positional disorder grows with the distance k.
 * S_N(0) = N^2 and S_N -> N between the Bragg peaks q = 2 pi n/d. Non-integer |N| interpolate linearly between
 * S_floor(|N|) and S_floor(|N|)+1; the sign of N does not change the result.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td>number N of layers in the stack, |N| is used</td>
 *       <td>(default=10)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>stacking distance d (repeat distance)</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Delta</td>
 *       <td>rms fluctuation Delta of the distance between neighbouring layers</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Nu</td>
 *       <td>additive constant Nu (diffuse scattering)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_paracrystalline
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_paracrystalline(scalar q, sasfit_param * p);

/**
 * \ingroup sq_paracrystalline
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_paracrystalline_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_paracrystalline
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_paracrystalline_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_paracrystalline ################ */

/* ################ start sq_paracrystalline_sum ################ */
/**
 * \defgroup sq_paracrystalline_sum Paracrystalline (polydisp.,sum.)
 * \ingroup sq_plugins_multi_lamellar
 *
 * \brief Finite paracrystalline stack (disorder of the second kind): c_k = cos(k q d) exp(-k q^2 Delta^2/2) (Gaussian distribution of N, sum)
 *
 * Structure factor of a stack of N parallel layers with mean spacing d,
 * S(q) = Nu + S_N(q),   S_N(q) = N + 2 sum_{k=1}^{N-1} (N-k) c_k(q), with
 * c_k = cos(k q d) exp(-k q^2 Delta^2/2): the nearest-neighbour distances fluctuate independently with rms Delta (Hosemann paracrystal), the positional disorder grows with the distance k.
 * S_N(0) = N^2 and S_N -> N between the Bragg peaks q = 2 pi n/d. Non-integer |N| interpolate linearly between
 * S_floor(|N|) and S_floor(|N|)+1; the sign of N does not change the result.
 * Stack sizes distributed: S = Nu + sum_n g_n S_N(n) / sum_n g_n with Gaussian weights g_n = exp(-(n-floor|N|)^2/(2 sigma^2)),
 * n = round(floor|N| - 2 sigma) ... round(floor|N| + 2 sigma), sigma = sqrt(|N|) for |N| >= 5, else (|N|-1)/2.
 * [2026-12-13: weights normalised; scratch values no longer written into the parameter block]
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td>number N of layers in the stack (mean of the distribution), |N| is used</td>
 *       <td>(default=10)</td>
 *       <td>|N| > 1</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>stacking distance d (repeat distance)</td>
 *       <td>(default=50)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Delta</td>
 *       <td>rms fluctuation Delta of the distance between neighbouring layers</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Nu</td>
 *       <td>additive constant Nu (diffuse scattering)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_paracrystalline_sum
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_paracrystalline_sum(scalar q, sasfit_param * p);

/**
 * \ingroup sq_paracrystalline_sum
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_paracrystalline_sum_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_paracrystalline_sum
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_paracrystalline_sum_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_paracrystalline_sum ################ */

/* ################ start sq_paracrystalline_sd ################ */
/**
 * \defgroup sq_paracrystalline_sd Paracrystalline (polydisp.,int.)
 * \ingroup sq_plugins_multi_lamellar
 *
 * \brief Finite paracrystalline stack (disorder of the second kind): c_k = cos(k q d) exp(-k q^2 Delta^2/2) (Gaussian distribution of N, integral)
 *
 * Structure factor of a stack of N parallel layers with mean spacing d,
 * S(q) = Nu + S_N(q),   S_N(q) = N + 2 sum_{k=1}^{N-1} (N-k) c_k(q), with
 * c_k = cos(k q d) exp(-k q^2 Delta^2/2): the nearest-neighbour distances fluctuate independently with rms Delta (Hosemann paracrystal), the positional disorder grows with the distance k.
 * S_N(0) = N^2 and S_N -> N between the Bragg peaks q = 2 pi n/d. Non-integer |N| interpolate linearly between
 * S_floor(|N|) and S_floor(|N|)+1; the sign of N does not change the result.
 * Stack sizes distributed continuously: S = Nu + int G(x) S_x dx / int G(x) dx with a Gaussian G(x) of mean |N| and width
 * sigma = sqrt(|N|) for |N| >= 5, else (|N|-1)/2, truncated to [|N| - 2 sigma, |N| + 12 sigma]; S_x linear between
 * the integers, so that the integral is exact per interval. [2026-12-13: normalised by the weight of the truncated
 * Gaussian; the parameters are no longer modified]
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td>number N of layers in the stack (mean of the distribution), |N| is used</td>
 *       <td>(default=10)</td>
 *       <td>|N| > 1</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>stacking distance d (repeat distance)</td>
 *       <td>(default=50)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Delta</td>
 *       <td>rms fluctuation Delta of the distance between neighbouring layers</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Nu</td>
 *       <td>additive constant Nu (diffuse scattering)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_paracrystalline_sd
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_paracrystalline_sd(scalar q, sasfit_param * p);

/**
 * \ingroup sq_paracrystalline_sd
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_paracrystalline_sd_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_paracrystalline_sd
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_paracrystalline_sd_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_paracrystalline_sd ################ */

/* ################ start sq_modifiedcaille ################ */
/**
 * \defgroup sq_modifiedcaille Modified Caille
 * \ingroup sq_plugins_multi_lamellar
 *
 * \brief Finite smectic stack with bending fluctuations (modified Caille theory): c_k = cos(k q d) exp[-(q d/2 pi)^2 eta (gamma_E + ln(pi k))]
 *
 * Structure factor of a stack of N parallel layers with mean spacing d,
 * S(q) = Nu + S_N(q),   S_N(q) = N + 2 sum_{k=1}^{N-1} (N-k) c_k(q), with
 * c_k = cos(k q d) exp[-(q d/(2 pi))^2 eta (gamma_E + ln(pi k))] (Zhang, Suter & Nagle 1994; Pabst et al. 2000): the Bragg peaks have power-law tails; eta = pi k_B T/(2 d^2 sqrt(B K)) is the Caille parameter.
 * S_N(0) = N^2 and S_N -> N between the Bragg peaks q = 2 pi n/d. Non-integer |N| interpolate linearly between
 * S_floor(|N|) and S_floor(|N|)+1; the sign of N does not change the result.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td>number N of layers in the stack, |N| is used</td>
 *       <td>(default=10)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>stacking distance d (repeat distance)</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_1</td>
 *       <td>Caille parameter eta = pi k_B T/(2 d^2 sqrt(B K)) (B: compression modulus, K: bending modulus per volume)</td>
 *       <td>(default=0.1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Nu</td>
 *       <td>additive constant Nu (diffuse scattering)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_modifiedcaille
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_modifiedcaille(scalar q, sasfit_param * p);

/**
 * \ingroup sq_modifiedcaille
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_modifiedcaille_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_modifiedcaille
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_modifiedcaille_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_modifiedcaille ################ */

/* ################ start sq_modifiedcaille_sum ################ */
/**
 * \defgroup sq_modifiedcaille_sum Modified Caille (polydisp.,sum.)
 * \ingroup sq_plugins_multi_lamellar
 *
 * \brief Finite smectic stack with bending fluctuations (modified Caille theory): c_k = cos(k q d) exp[-(q d/2 pi)^2 eta (gamma_E + ln(pi k))] (Gaussian distribution of N, sum)
 *
 * Structure factor of a stack of N parallel layers with mean spacing d,
 * S(q) = Nu + S_N(q),   S_N(q) = N + 2 sum_{k=1}^{N-1} (N-k) c_k(q), with
 * c_k = cos(k q d) exp[-(q d/(2 pi))^2 eta (gamma_E + ln(pi k))] (Zhang, Suter & Nagle 1994; Pabst et al. 2000): the Bragg peaks have power-law tails; eta = pi k_B T/(2 d^2 sqrt(B K)) is the Caille parameter.
 * S_N(0) = N^2 and S_N -> N between the Bragg peaks q = 2 pi n/d. Non-integer |N| interpolate linearly between
 * S_floor(|N|) and S_floor(|N|)+1; the sign of N does not change the result.
 * Stack sizes distributed: S = Nu + sum_n g_n S_N(n) / sum_n g_n with Gaussian weights g_n = exp(-(n-floor|N|)^2/(2 sigma^2)),
 * n = round(floor|N| - 2 sigma) ... round(floor|N| + 2 sigma), sigma = sqrt(|N|) for |N| >= 5, else (|N|-1)/2.
 * [2026-12-13: weights normalised; scratch values no longer written into the parameter block]
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td>number N of layers in the stack (mean of the distribution), |N| is used</td>
 *       <td>(default=10)</td>
 *       <td>|N| > 1</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>stacking distance d (repeat distance)</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta</td>
 *       <td>Caille parameter eta = pi k_B T/(2 d^2 sqrt(B K)) (B: compression modulus, K: bending modulus per volume)</td>
 *       <td>(default=0.1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Nu</td>
 *       <td>additive constant Nu (diffuse scattering)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_modifiedcaille_sum
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_modifiedcaille_sum(scalar q, sasfit_param * p);

/**
 * \ingroup sq_modifiedcaille_sum
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_modifiedcaille_sum_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_modifiedcaille_sum
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_modifiedcaille_sum_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_modifiedcaille_sum ################ */

/* ################ start sq_modifiedcaille_sd ################ */
/**
 * \defgroup sq_modifiedcaille_sd Modified Caille (polydisp.,int.)
 * \ingroup sq_plugins_multi_lamellar
 *
 * \brief Finite smectic stack with bending fluctuations (modified Caille theory): c_k = cos(k q d) exp[-(q d/2 pi)^2 eta (gamma_E + ln(pi k))] (Gaussian distribution of N, integral)
 *
 * Structure factor of a stack of N parallel layers with mean spacing d,
 * S(q) = Nu + S_N(q),   S_N(q) = N + 2 sum_{k=1}^{N-1} (N-k) c_k(q), with
 * c_k = cos(k q d) exp[-(q d/(2 pi))^2 eta (gamma_E + ln(pi k))] (Zhang, Suter & Nagle 1994; Pabst et al. 2000): the Bragg peaks have power-law tails; eta = pi k_B T/(2 d^2 sqrt(B K)) is the Caille parameter.
 * S_N(0) = N^2 and S_N -> N between the Bragg peaks q = 2 pi n/d. Non-integer |N| interpolate linearly between
 * S_floor(|N|) and S_floor(|N|)+1; the sign of N does not change the result.
 * Stack sizes distributed continuously: S = Nu + int G(x) S_x dx / int G(x) dx with a Gaussian G(x) of mean |N| and width
 * sigma = sqrt(|N|) for |N| >= 5, else (|N|-1)/2, truncated to [|N| - 2 sigma, |N| + 12 sigma]; S_x linear between
 * the integers, so that the integral is exact per interval. [2026-12-13: normalised by the weight of the truncated
 * Gaussian; the parameters are no longer modified]
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td>number N of layers in the stack (mean of the distribution), |N| is used</td>
 *       <td>(default=10)</td>
 *       <td>|N| > 1</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>stacking distance d (repeat distance)</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta</td>
 *       <td>Caille parameter eta = pi k_B T/(2 d^2 sqrt(B K)) (B: compression modulus, K: bending modulus per volume)</td>
 *       <td>(default=0.1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Nu</td>
 *       <td>additive constant Nu (diffuse scattering)</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_modifiedcaille_sd
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_modifiedcaille_sd(scalar q, sasfit_param * p);

/**
 * \ingroup sq_modifiedcaille_sd
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_modifiedcaille_sd_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_modifiedcaille_sd
 *
 * \sa sasfit_multi_lamellar.h, sq_plugins_multi_lamellar
 */
sasfit_multi_lamellar_DLLEXP scalar sasfit_sq_modifiedcaille_sd_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_modifiedcaille_sd ################ */

#endif // this file

