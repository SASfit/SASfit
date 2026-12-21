/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_PEAK_TRAPEZOIDAL_H
#define SASFIT_PLUGIN_PEAK_TRAPEZOIDAL_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_peak_trapezoidal.h
 * Public available functions and descriptions of the peak_trapezoidal plugin.
 */

/**
 * \def sasfit_peak_trapezoidal_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_peak_trapezoidal_EXPORTS)
	#ifdef sasfit_peak_trapezoidal_DLLEXP
	#undef sasfit_peak_trapezoidal_DLLEXP
	#endif
	#define sasfit_peak_trapezoidal_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_peak_trapezoidal_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_peak_trapezoidal_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_trapez__area ################ */
/**
 * \defgroup ff_trapez__area trapez. (Area)
 * \ingroup ff_peak_area
 *
 * \brief Trapezoidal peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = u\cdot\begin{cases}(x-\alpha)/(\beta-\alpha) & \alpha \le x < \beta\\ 1 & \beta \le x < \gamma\\ (\delta-x)/(\delta-\gamma) & \gamma \le x < \delta\end{cases},\quad u = \frac{2}{\delta+\gamma-\beta-\alpha}
 * \f]
 *
 * alpha < beta < gamma < delta.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: start of the rising edge</td>
 *       <td>(default=0.1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: start of the plateau</td>
 *       <td>(default=0.3)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b gamma</td>
 *       <td>gamma: end of the plateau</td>
 *       <td>(default=0.6)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>delta: end of the falling edge</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b c0</td>
 *       <td>c0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_trapez__area
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_area
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_trapez__area(scalar q, sasfit_param * p);

/**
 * \ingroup ff_trapez__area
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_area
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_trapez__area_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_trapez__area
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_area
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_trapez__area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_trapez__area ################ */

/* ################ start ff_symm__trapez__area ################ */
/**
 * \defgroup ff_symm__trapez__area symm. trapez. (Area)
 * \ingroup ff_peak_area
 *
 * \brief Symmetric trapezoidal peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   \text{trapezoid with } \beta,\gamma = x_c \mp \tfrac{w_p}2,\ \alpha,\delta = x_c \mp \tfrac{w_p+w_e}{2}
 * \f]
 *
 * Mean = median = mode = x_c; FWHM = w_p + w_e/2.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b center</td>
 *       <td>x_c: centre</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b wp</td>
 *       <td>w_p: width of the plateau</td>
 *       <td>(default=0.4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b we</td>
 *       <td>w_e: total width of the two edges</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b c0</td>
 *       <td>c0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_symm__trapez__area
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_area
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_symm__trapez__area(scalar q, sasfit_param * p);

/**
 * \ingroup ff_symm__trapez__area
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_area
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_symm__trapez__area_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_symm__trapez__area
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_area
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_symm__trapez__area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_symm__trapez__area ################ */

/* ################ start ff_smoothed_symm_trapez_area ################ */
/**
 * \defgroup ff_smoothed_symm_trapez_area smoothed symm. trapez. (Area)
 * \ingroup ff_peak_area
 *
 * \brief Smoothed symmetric trapezoidal peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p = \mathrm{box}(w_1) \ast \mathrm{box}(w_2) \ast N(0,\sigma^2):\quad p(x) = \frac{\Psi(u+a+b)-\Psi(u+a-b)-\Psi(u-a+b)+\Psi(u-a-b)}{w_1w_2},\ u = x-x_c,\ a = \tfrac{w_1}2,\ b = \tfrac{w_2}2
 * \f]
 *
 * Psi(t) = tPhi(t/sigma) + sigmaphi(t/sigma), the second antiderivative of the Gaussian. The convolution of two
 * boxes is a trapezoid with plateau |w1 - w2| and edges min(w1, w2); variance (w1^2 + w2^2)/12 + sigma^2.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b center</td>
 *       <td>x_c: centre</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b w1</td>
 *       <td>w1: width of the first box</td>
 *       <td>(default=0.4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b w2</td>
 *       <td>w2: width of the second box</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma</td>
 *       <td>sigma: Gaussian smoothing</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b c0</td>
 *       <td>c0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_smoothed_symm_trapez_area
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_area
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_smoothed_symm_trapez_area(scalar q, sasfit_param * p);

/**
 * \ingroup ff_smoothed_symm_trapez_area
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_area
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_smoothed_symm_trapez_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_smoothed_symm_trapez_area
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_area
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_smoothed_symm_trapez_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_smoothed_symm_trapez_area ################ */

/* ################ start ff_general__trapez__area ################ */
/**
 * \defgroup ff_general__trapez__area general. trapez. (Area)
 * \ingroup ff_peak_area
 *
 * \brief General trapezoidal peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = u\cdot\begin{cases}\varphi\,|(x-\alpha)/(\beta-\alpha)|^{n_1-1} & \alpha < x < \beta\\ (\varphi-1)\frac{\gamma-x}{\gamma-\beta}+1 & \beta \le x < \gamma\\ |(\delta-x)/(\delta-\gamma)|^{n_3-1} & \gamma \le x < \delta\end{cases},\quad u = \frac{2n_1n_3}{2\varphi(\beta-\alpha)n_3 + (\varphi+1)(\gamma-\beta)n_1n_3 + 2(\delta-\gamma)n_1}
 * \f]
 *
 * phi = 1, n1 = n3 = 2 is the trapezoid; n < 1 gives an integrable divergence at the end; the amplitude version
 * is normalised by max(u*phi, u).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: start of the rising edge</td>
 *       <td>(default=0.1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: end of the rising edge</td>
 *       <td>(default=0.3)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b gamma</td>
 *       <td>gamma: start of the falling edge</td>
 *       <td>(default=0.6)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>delta: end of the falling edge</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b phi</td>
 *       <td>phi: height at beta relative to the height at gamma (sloped top)</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b n1</td>
 *       <td>n1: power of the rising edge (2: linear)</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b n3</td>
 *       <td>n3: power of the falling edge (2: linear)</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b c0</td>
 *       <td>c0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_general__trapez__area
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_area
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_general__trapez__area(scalar q, sasfit_param * p);

/**
 * \ingroup ff_general__trapez__area
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_area
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_general__trapez__area_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_general__trapez__area
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_area
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_general__trapez__area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_general__trapez__area ################ */

/* ################ start ff_symm__general__trapez__area ################ */
/**
 * \defgroup ff_symm__general__trapez__area symm. general. trapez. (Area)
 * \ingroup ff_peak_area
 *
 * \brief Symmetric general trapezoidal peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   \text{general trapezoid with } \varphi = 1,\ n_1 = n_3,\ \beta,\gamma = x_c \mp \tfrac{w_p}2,\ \alpha,\delta = x_c \mp \tfrac{w_p+w_e}2
 * \f]
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b center</td>
 *       <td>x_c: centre</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b wp</td>
 *       <td>w_p: width of the plateau</td>
 *       <td>(default=0.4)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b we</td>
 *       <td>w_e: total width of the two edges</td>
 *       <td>(default=0.2)</td>
 *       <td>(0;+inf)</td>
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
 *       <td>\b n1</td>
 *       <td>n1: power of both edges (2: linear)</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b c0</td>
 *       <td>c0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_symm__general__trapez__area
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_area
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_symm__general__trapez__area(scalar q, sasfit_param * p);

/**
 * \ingroup ff_symm__general__trapez__area
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_area
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_symm__general__trapez__area_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_symm__general__trapez__area
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_area
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_symm__general__trapez__area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_symm__general__trapez__area ################ */

/* ################ start ff_trapez__ampl_ ################ */
/**
 * \defgroup ff_trapez__ampl_ trapez. (Ampl)
 * \ingroup ff_peak_amplitudes
 *
 * \brief Trapezoidal peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = u\cdot\begin{cases}(x-\alpha)/(\beta-\alpha) & \alpha \le x < \beta\\ 1 & \beta \le x < \gamma\\ (\delta-x)/(\delta-\gamma) & \gamma \le x < \delta\end{cases},\quad u = \frac{2}{\delta+\gamma-\beta-\alpha}
 * \f]
 *
 * alpha < beta < gamma < delta.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: start of the rising edge</td>
 *       <td>(default=0.1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: start of the plateau</td>
 *       <td>(default=0.3)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b gamma</td>
 *       <td>gamma: end of the plateau</td>
 *       <td>(default=0.6)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>delta: end of the falling edge</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b c0</td>
 *       <td>c0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_trapez__ampl_
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_amplitudes
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_trapez__ampl_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_trapez__ampl_
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_amplitudes
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_trapez__ampl__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_trapez__ampl_
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_amplitudes
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_trapez__ampl__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_trapez__ampl_ ################ */

/* ################ start ff_symm__trapez__ampl_ ################ */
/**
 * \defgroup ff_symm__trapez__ampl_ symm. trapez. (Ampl)
 * \ingroup ff_peak_amplitudes
 *
 * \brief Symmetric trapezoidal peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   \text{trapezoid with } \beta,\gamma = x_c \mp \tfrac{w_p}2,\ \alpha,\delta = x_c \mp \tfrac{w_p+w_e}{2}
 * \f]
 *
 * Mean = median = mode = x_c; FWHM = w_p + w_e/2.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b center</td>
 *       <td>x_c: centre</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b wp</td>
 *       <td>w_p: width of the plateau</td>
 *       <td>(default=0.4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b we</td>
 *       <td>w_e: total width of the two edges</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b c0</td>
 *       <td>c0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_symm__trapez__ampl_
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_amplitudes
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_symm__trapez__ampl_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_symm__trapez__ampl_
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_amplitudes
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_symm__trapez__ampl__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_symm__trapez__ampl_
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_amplitudes
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_symm__trapez__ampl__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_symm__trapez__ampl_ ################ */

/* ################ start ff_smoothed_symm_trapez_ampl ################ */
/**
 * \defgroup ff_smoothed_symm_trapez_ampl smoothed symm. trapez. (Ampl)
 * \ingroup ff_peak_amplitudes
 *
 * \brief Smoothed symmetric trapezoidal peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p = \mathrm{box}(w_1) \ast \mathrm{box}(w_2) \ast N(0,\sigma^2):\quad p(x) = \frac{\Psi(u+a+b)-\Psi(u+a-b)-\Psi(u-a+b)+\Psi(u-a-b)}{w_1w_2},\ u = x-x_c,\ a = \tfrac{w_1}2,\ b = \tfrac{w_2}2
 * \f]
 *
 * Psi(t) = tPhi(t/sigma) + sigmaphi(t/sigma), the second antiderivative of the Gaussian. The convolution of two
 * boxes is a trapezoid with plateau |w1 - w2| and edges min(w1, w2); variance (w1^2 + w2^2)/12 + sigma^2.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b center</td>
 *       <td>x_c: centre</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b w1</td>
 *       <td>w1: width of the first box</td>
 *       <td>(default=0.4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b w2</td>
 *       <td>w2: width of the second box</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma</td>
 *       <td>sigma: Gaussian smoothing</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b c0</td>
 *       <td>c0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_smoothed_symm_trapez_ampl
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_amplitudes
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_smoothed_symm_trapez_ampl(scalar q, sasfit_param * p);

/**
 * \ingroup ff_smoothed_symm_trapez_ampl
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_amplitudes
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_smoothed_symm_trapez_ampl_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_smoothed_symm_trapez_ampl
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_amplitudes
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_smoothed_symm_trapez_ampl_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_smoothed_symm_trapez_ampl ################ */

/* ################ start ff_general__trapez__ampl_ ################ */
/**
 * \defgroup ff_general__trapez__ampl_ general. trapez. (Ampl)
 * \ingroup ff_peak_amplitudes
 *
 * \brief General trapezoidal peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = u\cdot\begin{cases}\varphi\,|(x-\alpha)/(\beta-\alpha)|^{n_1-1} & \alpha < x < \beta\\ (\varphi-1)\frac{\gamma-x}{\gamma-\beta}+1 & \beta \le x < \gamma\\ |(\delta-x)/(\delta-\gamma)|^{n_3-1} & \gamma \le x < \delta\end{cases},\quad u = \frac{2n_1n_3}{2\varphi(\beta-\alpha)n_3 + (\varphi+1)(\gamma-\beta)n_1n_3 + 2(\delta-\gamma)n_1}
 * \f]
 *
 * phi = 1, n1 = n3 = 2 is the trapezoid; n < 1 gives an integrable divergence at the end; the amplitude version
 * is normalised by max(u*phi, u).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: start of the rising edge</td>
 *       <td>(default=0.1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: end of the rising edge</td>
 *       <td>(default=0.3)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b gamma</td>
 *       <td>gamma: start of the falling edge</td>
 *       <td>(default=0.6)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>delta: end of the falling edge</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b phi</td>
 *       <td>phi: height at beta relative to the height at gamma (sloped top)</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b n1</td>
 *       <td>n1: power of the rising edge (2: linear)</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b n3</td>
 *       <td>n3: power of the falling edge (2: linear)</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b c0</td>
 *       <td>c0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_general__trapez__ampl_
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_amplitudes
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_general__trapez__ampl_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_general__trapez__ampl_
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_amplitudes
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_general__trapez__ampl__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_general__trapez__ampl_
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_amplitudes
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_general__trapez__ampl__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_general__trapez__ampl_ ################ */

/* ################ start ff_symm__general__trapez__ampl_ ################ */
/**
 * \defgroup ff_symm__general__trapez__ampl_ symm. general. trapez. (Ampl)
 * \ingroup ff_peak_amplitudes
 *
 * \brief Symmetric general trapezoidal peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   \text{general trapezoid with } \varphi = 1,\ n_1 = n_3,\ \beta,\gamma = x_c \mp \tfrac{w_p}2,\ \alpha,\delta = x_c \mp \tfrac{w_p+w_e}2
 * \f]
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b center</td>
 *       <td>x_c: centre</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b wp</td>
 *       <td>w_p: width of the plateau</td>
 *       <td>(default=0.4)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b we</td>
 *       <td>w_e: total width of the two edges</td>
 *       <td>(default=0.2)</td>
 *       <td>(0;+inf)</td>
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
 *       <td>\b n1</td>
 *       <td>n1: power of both edges (2: linear)</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b c0</td>
 *       <td>c0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_symm__general__trapez__ampl_
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_amplitudes
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_symm__general__trapez__ampl_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_symm__general__trapez__ampl_
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_amplitudes
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_symm__general__trapez__ampl__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_symm__general__trapez__ampl_
 *
 * \sa sasfit_peak_trapezoidal.h, ff_peak_amplitudes
 */
sasfit_peak_trapezoidal_DLLEXP scalar sasfit_ff_symm__general__trapez__ampl__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_symm__general__trapez__ampl_ ################ */


#endif // this file

