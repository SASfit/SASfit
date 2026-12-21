/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_Q_DISTRIBUTION_H
#define SASFIT_PLUGIN_Q_DISTRIBUTION_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_q_distribution.h
 * Public available functions and descriptions of the q_distribution plugin.
 */

/**
 * \def sasfit_q_distribution_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_q_distribution_EXPORTS)
	#ifdef sasfit_q_distribution_DLLEXP
	#undef sasfit_q_distribution_DLLEXP
	#endif
	#define sasfit_q_distribution_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_q_distribution_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_q_distribution_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_q_weibull__area_ ################ */
/**
 * \defgroup ff_q_weibull__area_ q-Weibull (Area)
 * \ingroup ff_peak_area_n_z
 *
 * \brief q-Weibull peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = (2-q)\frac\kappa\lambda\Big(\frac{x-x_s}{\lambda}\Big)^{\kappa-1}e_q\!\Big(-\Big(\frac{x-x_s}{\lambda}\Big)^\kappa\Big),\quad x > x_s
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
 *       <td>\b q</td>
 *       <td>q: entropic index (1 Weibull)</td>
 *       <td>(default=1.5)</td>
 *       <td>(-inf;2)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>lambda: scale</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b kappa</td>
 *       <td>kappa: shape</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shift</td>
 *       <td>x_s: shift</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b y0</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_q_weibull__area_
 *
 * \sa sasfit_q_distribution.h, ff_peak_area_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_weibull__area_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_q_weibull__area_
 *
 * \sa sasfit_q_distribution.h, ff_peak_area_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_weibull__area__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_q_weibull__area_
 *
 * \sa sasfit_q_distribution.h, ff_peak_area_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_weibull__area__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_q_weibull__area_ ################ */

/* ################ start ff_q_weibull__ampl_ ################ */
/**
 * \defgroup ff_q_weibull__ampl_ q-Weibull (Ampl)
 * \ingroup ff_peak_amplitudes_n_z
 *
 * \brief q-Weibull peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = (2-q)\frac\kappa\lambda\Big(\frac{x-x_s}{\lambda}\Big)^{\kappa-1}e_q\!\Big(-\Big(\frac{x-x_s}{\lambda}\Big)^\kappa\Big),\quad x > x_s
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
 *       <td>\b q</td>
 *       <td>q: entropic index (1 Weibull)</td>
 *       <td>(default=1.5)</td>
 *       <td>(-inf;2)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>lambda: scale</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b kappa</td>
 *       <td>kappa: shape</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shift</td>
 *       <td>x_s: shift</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b y0</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_q_weibull__ampl_
 *
 * \sa sasfit_q_distribution.h, ff_peak_amplitudes_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_weibull__ampl_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_q_weibull__ampl_
 *
 * \sa sasfit_q_distribution.h, ff_peak_amplitudes_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_weibull__ampl__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_q_weibull__ampl_
 *
 * \sa sasfit_q_distribution.h, ff_peak_amplitudes_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_weibull__ampl__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_q_weibull__ampl_ ################ */

/* ################ start ff_q_gaussian__area_ ################ */
/**
 * \defgroup ff_q_gaussian__area_ q-Gaussian (Area)
 * \ingroup ff_peak_area_n_z
 *
 * \brief q-Gaussian peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\sqrt\beta}{C_q}\,e_q\!\big(-\beta(x-x_s)^2\big)
 * \f]
 *
 * C_q the normalisation (sqrt pi for q = 1); compact support for q < 1 (symmetric beta), a Student t for 1 < q <
 * 3.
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
 *       <td>\b q</td>
 *       <td>q: entropic index (1 Gaussian, < 3)</td>
 *       <td>(default=1.5)</td>
 *       <td>(-inf;3)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: inverse width^2</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b shift</td>
 *       <td>x_s: centre</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b y0</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_q_gaussian__area_
 *
 * \sa sasfit_q_distribution.h, ff_peak_area_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_gaussian__area_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_q_gaussian__area_
 *
 * \sa sasfit_q_distribution.h, ff_peak_area_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_gaussian__area__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_q_gaussian__area_
 *
 * \sa sasfit_q_distribution.h, ff_peak_area_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_gaussian__area__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_q_gaussian__area_ ################ */

/* ################ start ff_q_gaussian__ampl_ ################ */
/**
 * \defgroup ff_q_gaussian__ampl_ q-Gaussian (Ampl)
 * \ingroup ff_peak_amplitudes_n_z
 *
 * \brief q-Gaussian peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\sqrt\beta}{C_q}\,e_q\!\big(-\beta(x-x_s)^2\big)
 * \f]
 *
 * C_q the normalisation (sqrt pi for q = 1); compact support for q < 1 (symmetric beta), a Student t for 1 < q <
 * 3.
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
 *       <td>\b q</td>
 *       <td>q: entropic index (1 Gaussian, < 3)</td>
 *       <td>(default=1.5)</td>
 *       <td>(-inf;3)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: inverse width^2</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b shift</td>
 *       <td>x_s: centre</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b y0</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_q_gaussian__ampl_
 *
 * \sa sasfit_q_distribution.h, ff_peak_amplitudes_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_gaussian__ampl_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_q_gaussian__ampl_
 *
 * \sa sasfit_q_distribution.h, ff_peak_amplitudes_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_gaussian__ampl__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_q_gaussian__ampl_
 *
 * \sa sasfit_q_distribution.h, ff_peak_amplitudes_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_gaussian__ampl__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_q_gaussian__ampl_ ################ */

/* ################ start ff_q_exponential__area_ ################ */
/**
 * \defgroup ff_q_exponential__area_ q-exponential (Area)
 * \ingroup ff_peak_area_n_z
 *
 * \brief q-exponential peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = (2-q)\lambda\,e_q\!\big(-\lambda(x-x_s)\big),\quad x \ge x_s,\qquad e_q(t) = [1+(1-q)t]_+^{1/(1-q)}
 * \f]
 *
 * Tsallis q-exponential distribution; bounded above for q < 1, power-law tail for q > 1.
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
 *       <td>\b q</td>
 *       <td>q: entropic index (1 exponential, < 2)</td>
 *       <td>(default=1.5)</td>
 *       <td>(-inf;2)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>lambda: rate</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b shift</td>
 *       <td>x_s: shift (start of the support)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b y0</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_q_exponential__area_
 *
 * \sa sasfit_q_distribution.h, ff_peak_area_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_exponential__area_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_q_exponential__area_
 *
 * \sa sasfit_q_distribution.h, ff_peak_area_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_exponential__area__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_q_exponential__area_
 *
 * \sa sasfit_q_distribution.h, ff_peak_area_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_exponential__area__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_q_exponential__area_ ################ */

/* ################ start ff_q_exponential__ampl_ ################ */
/**
 * \defgroup ff_q_exponential__ampl_ q-exponential (Ampl)
 * \ingroup ff_peak_amplitudes_n_z
 *
 * \brief q-exponential peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = (2-q)\lambda\,e_q\!\big(-\lambda(x-x_s)\big),\quad x \ge x_s,\qquad e_q(t) = [1+(1-q)t]_+^{1/(1-q)}
 * \f]
 *
 * Tsallis q-exponential distribution; bounded above for q < 1, power-law tail for q > 1.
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
 *       <td>\b q</td>
 *       <td>q: entropic index (1 exponential, < 2)</td>
 *       <td>(default=1.5)</td>
 *       <td>(-inf;2)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>lambda: rate</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b shift</td>
 *       <td>x_s: shift (start of the support)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b y0</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_q_exponential__ampl_
 *
 * \sa sasfit_q_distribution.h, ff_peak_amplitudes_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_exponential__ampl_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_q_exponential__ampl_
 *
 * \sa sasfit_q_distribution.h, ff_peak_amplitudes_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_exponential__ampl__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_q_exponential__ampl_
 *
 * \sa sasfit_q_distribution.h, ff_peak_amplitudes_n_z
 */
sasfit_q_distribution_DLLEXP scalar sasfit_ff_q_exponential__ampl__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_q_exponential__ampl_ ################ */


#endif // this file

