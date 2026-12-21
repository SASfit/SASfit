/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 *   8th of May 2016
 */

#ifndef SASFIT_PLUGIN_PEAK_H
#define SASFIT_PLUGIN_PEAK_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_peak.h
 * Public available functions and descriptions of the peak plugin.
 */

/**
 * \def sasfit_peak_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_peak_EXPORTS)
	#ifdef sasfit_peak_DLLEXP
	#undef sasfit_peak_DLLEXP
	#endif
	#define sasfit_peak_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_peak_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_peak_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style


/* ################ start peak_beta_amplitude ################ */
/**
 * \defgroup peak_beta_amplitude Beta Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Beta peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{z^{\alpha-1}(1-z)^{\beta-1}}{B(\alpha,\beta)\,(x_{\max}-x_{\min})},\quad z = \frac{x-x_{\min}}{x_{\max}-x_{\min}}\in(0,1),\qquad x_m = x_{\min} + \frac{\alpha-1}{\alpha+\beta-2}(x_{\max}-x_{\min})
 * \f]
 *
 * x_min and x_max are swapped if x_min > x_max.
 * The amplitude version needs alpha > 1 and beta > 1 (interior maximum).
 *
 * History: 2026-11-24 (patch 15a_peaks): the area version divided twice by the width.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b x_min</td>
 *       <td>x_min: lower end of the support</td>
 *       <td>(default=-0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b x_max</td>
 *       <td>x_max: upper end of the support</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: shape parameter</td>
 *       <td>(default=2.6)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: shape parameter</td>
 *       <td>(default=2.6)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_beta_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_beta_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_beta_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_beta_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_beta_amplitude_a_m
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_beta_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_beta_amplitude ################ */

/* ################ start peak_beta_area ################ */
/**
 * \defgroup peak_beta_area Beta Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Beta peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{z^{\alpha-1}(1-z)^{\beta-1}}{B(\alpha,\beta)\,(x_{\max}-x_{\min})},\quad z = \frac{x-x_{\min}}{x_{\max}-x_{\min}}\in(0,1),\qquad x_m = x_{\min} + \frac{\alpha-1}{\alpha+\beta-2}(x_{\max}-x_{\min})
 * \f]
 *
 * x_min and x_max are swapped if x_min > x_max.
 * The amplitude version needs alpha > 1 and beta > 1 (interior maximum).
 *
 * History: 2026-11-24 (patch 15a_peaks): the area version divided twice by the width.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b x_min</td>
 *       <td>x_min: lower end of the support</td>
 *       <td>(default=-0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b x_max</td>
 *       <td>x_max: upper end of the support</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: shape parameter</td>
 *       <td>(default=2.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: shape parameter</td>
 *       <td>(default=2.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_beta_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_beta_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_beta_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_beta_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_beta_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_beta_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_beta_area ################ */

/* ################ start peak_chi_squared_amplitude ################ */
/**
 * \defgroup peak_chi_squared_amplitude Chi-squared Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Chi-squared peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{y^{k/2-1}e^{-y/2}}{W\,2^{k/2}\Gamma(k/2)},\quad y = \frac{x-x_m}{W} + k - 2 \ge 0,\quad x_m = \mathrm{mode} + X_0
 * \f]
 *
 * The maximum lies at mode + X0 for k >= 2; the lower end of the support is mode + X0 - (k - 2)W.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b mode</td>
 *       <td>mode: position of the maximum (with X0)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b X0</td>
 *       <td>X0: additional shift</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>k: degrees of freedom (shape, > 2 for a maximum)</td>
 *       <td>(default=5.1)</td>
 *       <td>[2;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_chi_squared_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_chi_squared_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_chi_squared_amplitude_
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_chi_squared_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_chi_squared_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_chi_squared_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_chi_squared_amplitude ################ */

/* ################ start peak_chi_squared_area ################ */
/**
 * \defgroup peak_chi_squared_area Chi-squared Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Chi-squared peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{y^{k/2-1}e^{-y/2}}{W\,2^{k/2}\Gamma(k/2)},\quad y = \frac{x-x_m}{W} + k - 2 \ge 0,\quad x_m = \mathrm{mode} + X_0
 * \f]
 *
 * The maximum lies at mode + X0 for k >= 2; the lower end of the support is mode + X0 - (k - 2)W.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b mode</td>
 *       <td>mode: position of the maximum (with X0)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b X0</td>
 *       <td>X0: additional shift</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>k: degrees of freedom (shape, > 2 for a maximum)</td>
 *       <td>(default=5.1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_chi_squared_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_chi_squared_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_chi_squared_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_chi_squared_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_chi_squared_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_chi_squared_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_chi_squared_area ################ */

/* ################ start peak_erfc_amplitude ################ */
/**
 * \defgroup peak_erfc_amplitude Erfc Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Erfc peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\sqrt\pi}{2W\,\Gamma(3/4)}\,\mathrm{erfc}\!\Big(\Big(\frac{x-x_c}{W}\Big)^2\Big)
 * \f]
 *
 * A flat-topped symmetric peak with Gaussian-like flanks; int erfc(t^2) dt = Gamma(3/4)/sqrt pi over t > 0.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_erfc_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_erfc_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_erfc_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_erfc_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_erfc_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_erfc_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_erfc_amplitude ################ */

/* ################ start peak_erfc_area ################ */
/**
 * \defgroup peak_erfc_area Erfc Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Erfc peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\sqrt\pi}{2W\,\Gamma(3/4)}\,\mathrm{erfc}\!\Big(\Big(\frac{x-x_c}{W}\Big)^2\Big)
 * \f]
 *
 * A flat-topped symmetric peak with Gaussian-like flanks; int erfc(t^2) dt = Gamma(3/4)/sqrt pi over t > 0.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_erfc_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_erfc_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_erfc_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_erfc_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_erfc_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_erfc_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_erfc_area ################ */

/* ################ start peak_error_amplitude ################ */
/**
 * \defgroup peak_error_amplitude Error Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Error-function peak (exponential power), amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\exp\!\big(-\tfrac12|x-x_c|^{2/s}/W\big)}{W^{s/2}\,2^{s/2+1}\,\Gamma(s/2+1)}
 * \f]
 *
 * The generalised normal (exponential power) distribution with exponent 2/s; s = 1 is a Gaussian with variance
 * W.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width parameter</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>s: shape (1 Gaussian, 2 Laplace, -> 0 box)</td>
 *       <td>(default=0.949)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_error_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_error_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_error_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_error_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_error_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_error_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_error_amplitude ################ */

/* ################ start peak_error_area ################ */
/**
 * \defgroup peak_error_area Error Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Error-function peak (exponential power), area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\exp\!\big(-\tfrac12|x-x_c|^{2/s}/W\big)}{W^{s/2}\,2^{s/2+1}\,\Gamma(s/2+1)}
 * \f]
 *
 * The generalised normal (exponential power) distribution with exponent 2/s; s = 1 is a Gaussian with variance
 * W.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width parameter</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>s: shape (1 Gaussian, 2 Laplace, -> 0 box)</td>
 *       <td>(default=0.949)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_error_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_error_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_error_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_error_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_error_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_error_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_error_area ################ */


/* ################ start peak_exponentially_modified_gaussian_amplitude ################ */
/**
 * \defgroup peak_exponentially_modified_gaussian_amplitude Exponentially Modified Gaussian Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Exponentially modified Gaussian peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{2|\tau|}\exp\!\Big(\frac{W^2}{2\tau^2} - \frac{x-x_c}{\tau}\Big)\,\mathrm{erfc}\!\Big(\frac{1}{\sqrt2}\Big(\frac{W}{|\tau|} - \frac{x-x_c}{W}\operatorname{sgn}\tau\Big)\Big)
 * \f]
 *
 * Convolution of a Gaussian with an exponential decay (chromatography, detector response). The maximum is not at
 * x_c; it is found numerically for the amplitude version.
 *
 * History: 2026-11-27: the C code evaluated exp(...)*(erf(z) +/- 1), which cancels on the flank (errors up to
 * 0.4 %); now exp(argument + log erfc).
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: centre of the Gaussian</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: standard deviation of the Gaussian</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b distortion</td>
 *       <td>tau: distortion (decay length of the exponential; sign: tail to the right or left)</td>
 *       <td>(default=1.1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_exponentially_modified_gaussian_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_exponentially_modified_gaussian_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_exponentially_modified_gaussian_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_exponentially_modified_gaussian_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_exponentially_modified_gaussian_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_exponentially_modified_gaussian_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_exponentially_modified_gaussian_amplitude ################ */

/* ################ start peak_exponentially_modified_gaussian_area ################ */
/**
 * \defgroup peak_exponentially_modified_gaussian_area Exponentially Modified Gaussian Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Exponentially modified Gaussian peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{2|\tau|}\exp\!\Big(\frac{W^2}{2\tau^2} - \frac{x-x_c}{\tau}\Big)\,\mathrm{erfc}\!\Big(\frac{1}{\sqrt2}\Big(\frac{W}{|\tau|} - \frac{x-x_c}{W}\operatorname{sgn}\tau\Big)\Big)
 * \f]
 *
 * Convolution of a Gaussian with an exponential decay (chromatography, detector response). The maximum is not at
 * x_c; it is found numerically for the amplitude version.
 *
 * History: 2026-11-27: the C code evaluated exp(...)*(erf(z) +/- 1), which cancels on the flank (errors up to
 * 0.4 %); now exp(argument + log erfc).
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: centre of the Gaussian</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: standard deviation of the Gaussian</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b distortion</td>
 *       <td>tau: distortion (decay length of the exponential; sign: tail to the right or left)</td>
 *       <td>(default=1.1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_exponentially_modified_gaussian_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_exponentially_modified_gaussian_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_exponentially_modified_gaussian_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_exponentially_modified_gaussian_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_exponentially_modified_gaussian_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_exponentially_modified_gaussian_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_exponentially_modified_gaussian_area ################ */

/* ################ start peak_extreme_value_amplitude ################ */
/**
 * \defgroup peak_extreme_value_amplitude Extreme Value Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Extreme value (Gumbel) peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac1W\exp\!\big(-e^{-z} - z\big),\quad z = \frac{x-x_c}{W},\qquad x_m = x_c
 * \f]
 *
 * Skewed to the right; mean x_c + gamma_E W, variance pi^2W^2/6.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: mode</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_extreme_value_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_extreme_value_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_extreme_value_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_extreme_value_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_extreme_value_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_extreme_value_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_extreme_value_amplitude ################ */

/* ################ start peak_extreme_value_area ################ */
/**
 * \defgroup peak_extreme_value_area Extreme Value Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Extreme value (Gumbel) peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac1W\exp\!\big(-e^{-z} - z\big),\quad z = \frac{x-x_c}{W},\qquad x_m = x_c
 * \f]
 *
 * Skewed to the right; mean x_c + gamma_E W, variance pi^2W^2/6.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: mode</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_extreme_value_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_extreme_value_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_extreme_value_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_extreme_value_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_extreme_value_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_extreme_value_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_extreme_value_area ################ */

/* ################ start peak_fatique_life_amplitude ################ */
/**
 * \defgroup peak_fatique_life_amplitude Fatique Life Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Fatigue-life (Birnbaum-Saunders) peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\sqrt z + 1/\sqrt z}{2\gamma\,\beta z}\;\varphi\!\Big(\frac{\sqrt z - 1/\sqrt z}{\gamma}\Big),\quad z = \frac{x-X_0}{\beta} > 0
 * \f]
 *
 * phi the standard normal density; the mode is the closed-form root of the C code (else found numerically).
 *
 * History: 2026-11-24 (patch 15a_peaks): sign error in the Birnbaum-Saunders density of the area version.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b X0</td>
 *       <td>X0: lower end of the support</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: scale</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b gamma</td>
 *       <td>gamma: shape</td>
 *       <td>(default=0.632)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_fatique_life_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_fatique_life_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_fatique_life_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_fatique_life_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_fatique_life_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_fatique_life_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_fatique_life_amplitude ################ */

/* ################ start peak_fatique_life_area ################ */
/**
 * \defgroup peak_fatique_life_area Fatique Life Area Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Fatigue-life (Birnbaum-Saunders) peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\sqrt z + 1/\sqrt z}{2\gamma\,\beta z}\;\varphi\!\Big(\frac{\sqrt z - 1/\sqrt z}{\gamma}\Big),\quad z = \frac{x-X_0}{\beta} > 0
 * \f]
 *
 * phi the standard normal density; the mode is the closed-form root of the C code (else found numerically).
 *
 * History: 2026-11-24 (patch 15a_peaks): sign error in the Birnbaum-Saunders density of the area version.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b X0</td>
 *       <td>X0: lower end of the support</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: scale</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b gamma</td>
 *       <td>gamma: shape</td>
 *       <td>(default=0.632)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_fatique_life_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_fatique_life_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_fatique_life_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_fatique_life_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_fatique_life_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_fatique_life_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_fatique_life_area ################ */

/* ################ start peak_f_variance_amplitude ################ */
/**
 * \defgroup peak_f_variance_amplitude F-variance Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief F-variance peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{W\,B(d_1/2, d_2/2)}\,\frac1z\Big(\frac{d_1z}{d_1z+d_2}\Big)^{d_1/2}\Big(\frac{d_2}{d_1z+d_2}\Big)^{d_2/2},\quad z = \frac{x-x_c}{W} + \frac{d_2}{d_1}\,\frac{d_1-2}{d_2+2}
 * \f]
 *
 * The F (variance-ratio) distribution shifted so that its maximum lies at x_c.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: mode</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b wifth</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape1</td>
 *       <td>d1: shape 1 (> 2 for a maximum)</td>
 *       <td>(default=6.25)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape2</td>
 *       <td>d2: shape 2</td>
 *       <td>(default=6.25)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_f_variance_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_f_variance_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_f_variance_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_f_variance_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_f_variance_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_f_variance_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_f_variance_amplitude ################ */

/* ################ start peak_f_variance_area ################ */
/**
 * \defgroup peak_f_variance_area F-variance Area Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief F-variance peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{W\,B(d_1/2, d_2/2)}\,\frac1z\Big(\frac{d_1z}{d_1z+d_2}\Big)^{d_1/2}\Big(\frac{d_2}{d_1z+d_2}\Big)^{d_2/2},\quad z = \frac{x-x_c}{W} + \frac{d_2}{d_1}\,\frac{d_1-2}{d_2+2}
 * \f]
 *
 * The F (variance-ratio) distribution shifted so that its maximum lies at x_c.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: mode</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b wifth</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape1</td>
 *       <td>d1: shape 1 (> 2 for a maximum)</td>
 *       <td>(default=6.25)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape2</td>
 *       <td>d2: shape 2</td>
 *       <td>(default=6.25)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_f_variance_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_f_variance_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_f_variance_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_f_variance_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_f_variance_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_f_variance_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_f_variance_area ################ */

/* ################ start peak_gamma_amplitude ################ */
/**
 * \defgroup peak_gamma_amplitude Gamma Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Gamma peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{z^{k-1}e^{-z}}{W\,\Gamma(k)},\quad z = \frac{x-x_c}{W} + k - 1 \ge 0,\qquad x_m = x_c
 * \f]
 *
 * Skewed to the right; tends to a Gaussian for large k.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: mode</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>k: shape (> 1 for a maximum)</td>
 *       <td>(default=3.6)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_gamma_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gamma_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gamma_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gamma_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gamma_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gamma_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_gamma_amplitude ################ */

/* ################ start peak_gamma_area ################ */
/**
 * \defgroup peak_gamma_area Gamma Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Gamma peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{z^{k-1}e^{-z}}{W\,\Gamma(k)},\quad z = \frac{x-x_c}{W} + k - 1 \ge 0,\qquad x_m = x_c
 * \f]
 *
 * Skewed to the right; tends to a Gaussian for large k.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: mode</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>k: shape (> 1 for a maximum)</td>
 *       <td>(default=3.6)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_gamma_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gamma_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gamma_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gamma_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gamma_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gamma_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_gamma_area ################ */

/* ################ start peak_gaussian_amplitude ################ */
/**
 * \defgroup peak_gaussian_amplitude Gaussian Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Gaussian peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{\sqrt{2\pi}\,W}\exp\!\Big(-\frac{(x-x_c)^2}{2W^2}\Big)
 * \f]
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: standard deviation (FWHM = 2.3548 W)</td>
 *       <td>(default=0.775)</td>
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
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_gaussian_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gaussian_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gaussian_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_gaussian_amplitude ################ */

/* ################ start peak_gaussian_area ################ */
/**
 * \defgroup peak_gaussian_area Gaussian Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Gaussian peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{\sqrt{2\pi}\,W}\exp\!\Big(-\frac{(x-x_c)^2}{2W^2}\Big)
 * \f]
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: standard deviation (FWHM = 2.3548 W)</td>
 *       <td>(default=0.775)</td>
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
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_gaussian_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gaussian_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gaussian_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_gaussian_area ################ */

/* ################ start peak_gaussian_lorentzian_cross_product_amplitude ################ */
/**
 * \defgroup peak_gaussian_lorentzian_cross_product_amplitude Gaussian-Lorentzian Cross-Product Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Gaussian-Lorentzian cross-product peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{N}\,\frac{1}{(1+sz^2)\,\exp\!\big((1-s)z^2/2\big)},\quad z = \frac{x-x_c}{W},\quad N = \frac{\pi W}{\sqrt s}\,\mathrm{erfcx}\sqrt{\frac{1-s}{2s}}
 * \f]
 *
 * s = 0: Gaussian with standard deviation W (N = sqrt(2pi) W); s = 1: Lorentzian with HWHM W.
 *
 * History: 2026-11-24 (patch 15a_peaks): the background was missing.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>s: shape, 0 Gaussian ... 1 Lorentzian</td>
 *       <td>(default=0.45)</td>
 *       <td>[0;1]</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_gaussian_lorentzian_cross_product_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_lorentzian_cross_product_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gaussian_lorentzian_cross_product_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_lorentzian_cross_product_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gaussian_lorentzian_cross_product_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_lorentzian_cross_product_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_gaussian_lorentzian_cross_product_amplitude ################ */

/* ################ start peak_gaussian_lorentzian_cross_product_area ################ */
/**
 * \defgroup peak_gaussian_lorentzian_cross_product_area Gaussian-Lorentzian Cross-Product Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Gaussian-Lorentzian cross-product peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{N}\,\frac{1}{(1+sz^2)\,\exp\!\big((1-s)z^2/2\big)},\quad z = \frac{x-x_c}{W},\quad N = \frac{\pi W}{\sqrt s}\,\mathrm{erfcx}\sqrt{\frac{1-s}{2s}}
 * \f]
 *
 * s = 0: Gaussian with standard deviation W (N = sqrt(2pi) W); s = 1: Lorentzian with HWHM W.
 *
 * History: 2026-11-24 (patch 15a_peaks): the background was missing.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>s: shape, 0 Gaussian ... 1 Lorentzian</td>
 *       <td>(default=0.45)</td>
 *       <td>[0;1]</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_gaussian_lorentzian_cross_product_area
 *
 * \sa sasfit_peak.h, peak_gaussian_lorentzian_cross_product_area
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_lorentzian_cross_product_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gaussian_lorentzian_cross_product_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_lorentzian_cross_product_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gaussian_lorentzian_cross_product_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_lorentzian_cross_product_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_gaussian_lorentzian_cross_product_area ################ */

/* ################ start peak_gaussian_lorentzian_sum_amplitude ################ */
/**
 * \defgroup peak_gaussian_lorentzian_sum_amplitude Gaussian-Lorentzian Sum Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Gaussian-Lorentzian sum (pseudo-Voigt) peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = s\,\frac{2\sqrt{\ln2}}{\sqrt\pi\,W}e^{-4\ln2\,z^2} + (1-s)\,\frac{2}{\pi W}\,\frac{1}{1+4z^2},\quad z = \frac{x-x_c}{W}
 * \f]
 *
 * Both parts have the same FWHM W, so the sum has FWHM W as well.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: full width at half maximum of both parts</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>s: Gaussian fraction (1 Gaussian, 0 Lorentzian)</td>
 *       <td>(default=0.5)</td>
 *       <td>[0;1]</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_gaussian_lorentzian_sum_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_lorentzian_sum_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gaussian_lorentzian_sum_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_lorentzian_sum_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gaussian_lorentzian_sum_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_lorentzian_sum_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_gaussian_lorentzian_sum_amplitude ################ */

/* ################ start peak_gaussian_lorentzian_sum_area ################ */
/**
 * \defgroup peak_gaussian_lorentzian_sum_area Gaussian-Lorentzian Sum Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Gaussian-Lorentzian sum (pseudo-Voigt) peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = s\,\frac{2\sqrt{\ln2}}{\sqrt\pi\,W}e^{-4\ln2\,z^2} + (1-s)\,\frac{2}{\pi W}\,\frac{1}{1+4z^2},\quad z = \frac{x-x_c}{W}
 * \f]
 *
 * Both parts have the same FWHM W, so the sum has FWHM W as well.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: full width at half maximum of both parts</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>s: Gaussian fraction (1 Gaussian, 0 Lorentzian)</td>
 *       <td>(default=0.5)</td>
 *       <td>[0;1]</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_gaussian_lorentzian_sum_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_lorentzian_sum_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gaussian_lorentzian_sum_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_lorentzian_sum_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gaussian_lorentzian_sum_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gaussian_lorentzian_sum_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_gaussian_lorentzian_sum_area ################ */

/* ################ start peak_generalized_gaussian1_amplitude ################ */
/**
 * \defgroup peak_generalized_gaussian1_amplitude generalized Gaussian1 Amplitude
 * \ingroup ff_peak_amplitudes_generalized
 *
 * \brief Generalized Gaussian 1 (exponential power) peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{b}{2a\,\Gamma(1/b)}\exp\!\Big(-\Big(\frac{|x-L|}{a}\Big)^b\Big)
 * \f]
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b location</td>
 *       <td>L: location</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b scale</td>
 *       <td>a: scale</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>b: shape (2 Gaussian, 1 Laplace, inf box)</td>
 *       <td>(default=1.41)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_generalized_gaussian1_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_gaussian1_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_generalized_gaussian1_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_gaussian1_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_generalized_gaussian1_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_gaussian1_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_generalized_gaussian1_amplitude ################ */

/* ################ start peak_generalized_gaussian1_area ################ */
/**
 * \defgroup peak_generalized_gaussian1_area generalized Gaussian1 Area
 * \ingroup ff_peak_area_generalized
 *
 * \brief Generalized Gaussian 1 (exponential power) peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{b}{2a\,\Gamma(1/b)}\exp\!\Big(-\Big(\frac{|x-L|}{a}\Big)^b\Big)
 * \f]
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b location</td>
 *       <td>L: location</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b scale</td>
 *       <td>a: scale</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>b: shape (2 Gaussian, 1 Laplace, inf box)</td>
 *       <td>(default=1.41)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_generalized_gaussian1_area
 *
 * \sa sasfit_peak.h, ff_peak_area_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_gaussian1_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_generalized_gaussian1_area
 *
 * \sa sasfit_peak.h, ff_peak_area_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_gaussian1_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_generalized_gaussian1_area
 *
 * \sa sasfit_peak.h, ff_peak_area_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_gaussian1_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_generalized_gaussian1_area ################ */

/* ################ start peak_generalized_gaussian2_area ################ */
/**
 * \defgroup peak_generalized_gaussian2_area generalized Gaussian2 Area
 * \ingroup ff_peak_area_generalized
 *
 * \brief Generalized Gaussian 2 (skewed) peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\varphi(y)}{a - k(x-\xi)},\quad y = -\frac1k\ln\!\Big(1 - \frac{k(x-\xi)}{a}\Big)\ (k \ne 0),\quad y = \frac{x-\xi}{a}\ (k = 0)
 * \f]
 *
 * Hosking's generalized normal: y ~ N(0, 1); bounded above for k > 0 (x < xi + a/k), below for k < 0; mode xi +
 * a(1 - e^(-k^2))/k.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b location</td>
 *       <td>xi: location (median)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b scale</td>
 *       <td>a: scale</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>k: shape (skewness; 0 Gaussian)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_generalized_gaussian2_area
 *
 * \sa sasfit_peak.h, ff_peak_area_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_gaussian2_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_generalized_gaussian2_area
 *
 * \sa sasfit_peak.h, ff_peak_area_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_gaussian2_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_generalized_gaussian2_area
 *
 * \sa sasfit_peak.h, ff_peak_area_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_gaussian2_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_generalized_gaussian2_are ################ */

/* ################ start peak_generalized_gaussian2_amplitude ################ */
/**
 * \defgroup peak_generalized_gaussian2_amplitude generalized Gaussian2 Amplitude
 * \ingroup ff_peak_amplitudes_generalized
 *
 * \brief Generalized Gaussian 2 (skewed) peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\varphi(y)}{a - k(x-\xi)},\quad y = -\frac1k\ln\!\Big(1 - \frac{k(x-\xi)}{a}\Big)\ (k \ne 0),\quad y = \frac{x-\xi}{a}\ (k = 0)
 * \f]
 *
 * Hosking's generalized normal: y ~ N(0, 1); bounded above for k > 0 (x < xi + a/k), below for k < 0; mode xi +
 * a(1 - e^(-k^2))/k.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b location</td>
 *       <td>xi: location (median)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b scale</td>
 *       <td>a: scale</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>k: shape (skewness; 0 Gaussian)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_generalized_gaussian2_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_gaussian2_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_generalized_gaussian2_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_gaussian2_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_generalized_gaussian2_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_gaussian2_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_generalized_gaussian2_amplitude ################ */

/* ################ start peak_generalized_maxwell_area ################ */
/**
 * \defgroup peak_generalized_maxwell_area generalized Maxwell Area
 * \ingroup ff_peak_area_generalized
 *
 * \brief Generalized Maxwell peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{|n|\,y^m e^{-\frac12(y/W)^n}}{2^{(1+m)/n}W^{1+m}\Gamma\big((1+m)/n\big)},\quad y = x - x_0 > 0,\qquad x_m = x_0 + (2m/n)^{1/n}W
 * \f]
 *
 * m = 2, n = 2 is the Maxwell distribution; a generalized gamma distribution.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b offset</td>
 *       <td>x0: offset (lower end of the support)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b n</td>
 *       <td>m: power of the rising flank</td>
 *       <td>(default=2.15)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b m</td>
 *       <td>n: power of the exponential</td>
 *       <td>(default=2.25)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_generalized_maxwell_area
 *
 * \sa sasfit_peak.h, ff_peak_area_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_maxwell_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_generalized_gaussian2_area
 *
 * \sa sasfit_peak.h, ff_peak_area_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_maxwell_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_generalized_gaussian2_area
 *
 * \sa sasfit_peak.h, ff_peak_area_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_maxwell_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sasfit_peak_generalized_maxwell_area ################ */

/* ################ start peak_generalized_maxwell_amplitude ################ */
/**
 * \defgroup peak_generalized_maxwell_amplitude generalized Maxwell Amplitude
 * \ingroup ff_peak_amplitudes_generalized
 *
 * \brief Generalized Maxwell peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{|n|\,y^m e^{-\frac12(y/W)^n}}{2^{(1+m)/n}W^{1+m}\Gamma\big((1+m)/n\big)},\quad y = x - x_0 > 0,\qquad x_m = x_0 + (2m/n)^{1/n}W
 * \f]
 *
 * m = 2, n = 2 is the Maxwell distribution; a generalized gamma distribution.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b offset</td>
 *       <td>x0: offset (lower end of the support)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b n</td>
 *       <td>m: power of the rising flank</td>
 *       <td>(default=2.15)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b m</td>
 *       <td>n: power of the exponential</td>
 *       <td>(default=2.25)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_generalized_maxwell_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_maxwell_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_generalized_maxwell_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_maxwell_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_generalized_maxwell_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_generalized_maxwell_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_generalized_maxwell_amplitude ################ */

/* ################ start peak_gex_amplitude ################ */
/**
 * \defgroup peak_gex_amplitude GEX Amplitude
 * \ingroup ff_peak_amplitudes_generalized
 *
 * \brief GEX (generalized exponential) peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{|\beta|}{\gamma\,\Gamma\big(\frac{\lambda+2}{\beta}\big)}\Big(\frac{x-X_0}{\gamma}\Big)^{\lambda+1}e^{-((x-X_0)/\gamma)^\beta},\quad \gamma = (x_m-X_0)\Big(\frac{\lambda+1}{\beta}\Big)^{-1/\beta}
 * \f]
 *
 * The chromatographic GEX function = generalized gamma distribution, parametrised by its mode.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b mode</td>
 *       <td>x_m: mode</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b X0</td>
 *       <td>X0: lower end of the support</td>
 *       <td>(default=-0.1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: exponent</td>
 *       <td>(default=1.8)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>lambda: power of the rising flank</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_gex_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gex_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gex_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gex_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gex_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gex_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_gex_amplitude ################ */

/* ################ start peak_gex_area ################ */
/**
 * \defgroup peak_gex_area GEX Area
 * \ingroup ff_peak_area_generalized
 *
 * \brief GEX (generalized exponential) peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{|\beta|}{\gamma\,\Gamma\big(\frac{\lambda+2}{\beta}\big)}\Big(\frac{x-X_0}{\gamma}\Big)^{\lambda+1}e^{-((x-X_0)/\gamma)^\beta},\quad \gamma = (x_m-X_0)\Big(\frac{\lambda+1}{\beta}\Big)^{-1/\beta}
 * \f]
 *
 * The chromatographic GEX function = generalized gamma distribution, parametrised by its mode.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b mode</td>
 *       <td>x_m: mode</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b X0</td>
 *       <td>X0: lower end of the support</td>
 *       <td>(default=-0.1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: exponent</td>
 *       <td>(default=1.8)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>lambda: power of the rising flank</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_gex_area
 *
 * \sa sasfit_peak.h, ff_peak_area_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gex_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gex_area
 *
 * \sa sasfit_peak.h, ff_peak_area_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gex_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_gex_area
 *
 * \sa sasfit_peak.h, ff_peak_area_generalized
 */
sasfit_peak_DLLEXP scalar sasfit_peak_gex_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_gex_area ################ */

/* ################ start peak_giddings_area ################ */
/**
 * \defgroup peak_giddings_area Giddings Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Giddings peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{1-e^{-x_c/W}}\;\frac1W\sqrt{\frac{x_c}{x}}\,I_1\!\Big(\frac{2\sqrt{x_cx}}{W}\Big)\,e^{-(x+x_c)/W},\quad x > 0
 * \f]
 *
 * Chromatographic peak of the Giddings-Eyring theory; I1 the modified Bessel function. The part x > 0 of the
 * original density has the weight 1 - e^(-x_c/W), by which it is normalised.
 *
 * History: 2026-11-24 (patch 15a_peaks): the background was read from p[3], the height normalised at x = 0.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b mode</td>
 *       <td>x_c: centre</td>
 *       <td>(default=1.75)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b X0</td>
 *       <td>W: width</td>
 *       <td>(default=0.548)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_giddings_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_giddings_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_giddings_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_giddings_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_giddings_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_giddings_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_giddings_area ################ */

/* ################ start peak_giddings_amplitude ################ */
/**
 * \defgroup peak_giddings_amplitude Giddings Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Giddings peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{1-e^{-x_c/W}}\;\frac1W\sqrt{\frac{x_c}{x}}\,I_1\!\Big(\frac{2\sqrt{x_cx}}{W}\Big)\,e^{-(x+x_c)/W},\quad x > 0
 * \f]
 *
 * Chromatographic peak of the Giddings-Eyring theory; I1 the modified Bessel function. The part x > 0 of the
 * original density has the weight 1 - e^(-x_c/W), by which it is normalised.
 *
 * History: 2026-11-24 (patch 15a_peaks): the background was read from p[3], the height normalised at x = 0.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b mode</td>
 *       <td>x_c: centre</td>
 *       <td>(default=1.75)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b X0</td>
 *       <td>W: width</td>
 *       <td>(default=0.548)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_giddings_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_giddings_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_giddings_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_giddings_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_giddings_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_giddings_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_giddings_amplitude ################ */

/* ################ start peak_haarhoff_vander_linde_area ################ */
/**
 * \defgroup peak_haarhoff_vander_linde_area Haarhoff Van der Linde Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Haarhoff-Van der Linde peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{e^{-z^2}}{k\sqrt{2\pi}\,W\,\big[1/(e^k-1) + \tfrac12\mathrm{erfc}(-z)\big]},\quad z = \frac{x-x_c}{\sqrt2W},\quad k = \frac{x_cD}{W^2}
 * \f]
 *
 * Non-ideal chromatography peak; D = 0 is a Gaussian. Closed cumulative function F = ln(1 + (e^k - 1)Phi)/k.
 * Only the area version exists.
 * Only the area version exists.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=1.75)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b distortion</td>
 *       <td>D: distortion (sign gives the side of the tail)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_haarhoff_vander_linde_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_haarhoff_vander_linde_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_haarhoff_vander_linde_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_haarhoff_vander_linde_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_haarhoff_vander_linde_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_haarhoff_vander_linde_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_haarhoff_vander_linde_area ################ */

/* ################ start peak_half_gaussian_modified_gaussian_area ################ */
/**
 * \defgroup peak_half_gaussian_modified_gaussian_area half Gaussian modified Gaussian Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Half-Gaussian modified Gaussian (skew normal) peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{\sqrt{2\pi}\,\omega}e^{-(x-x_c)^2/2\omega^2}\Big[1 + \mathrm{erf}\Big(\frac{D(x-x_c)}{\sqrt2W\omega}\Big)\Big],\quad \omega = \sqrt{W^2+D^2}
 * \f]
 *
 * Convolution of a Gaussian with a half-Gaussian = skew-normal distribution with shape D/W. Only the area
 * version exists.
 * Only the area version exists.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: location</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width of the Gaussian</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b distortion</td>
 *       <td>D: width of the half-Gaussian (distortion)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_half_gaussian_modified_gaussian_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_half_gaussian_modified_gaussian_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_half_gaussian_modified_gaussian_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_half_gaussian_modified_gaussian_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_half_gaussian_modified_gaussian_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_half_gaussian_modified_gaussian_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_half_gaussian_modified_gaussian_area ################ */

/* ################ start peak_inverted_gamma_area ################ */
/**
 * \defgroup peak_inverted_gamma_area Inverted Gamma Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Inverted gamma peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{s+1}{u\,\Gamma(s)}\Big(\frac{W(s+1)}{u}\Big)^s e^{-W(s+1)/u},\quad u = (s+1)(x-x_c) + W > 0,\qquad x_m = x_c
 * \f]
 *
 * Heavy right tail (mean exists for s > 1, variance for s > 2).
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: mode</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>s: shape</td>
 *       <td>(default=2.75)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_inverted_gamma_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_inverted_gamma_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_inverted_gamma_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_inverted_gamma_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_inverted_gamma_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_inverted_gamma_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_inverted_gamma_area ################ */

/* ################ start peak_inverted_gamma_amplitude ################ */
/**
 * \defgroup peak_inverted_gamma_amplitude Inverted Gamma Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Inverted gamma peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{s+1}{u\,\Gamma(s)}\Big(\frac{W(s+1)}{u}\Big)^s e^{-W(s+1)/u},\quad u = (s+1)(x-x_c) + W > 0,\qquad x_m = x_c
 * \f]
 *
 * Heavy right tail (mean exists for s > 1, variance for s > 2).
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: mode</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>s: shape</td>
 *       <td>(default=2.75)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_inverted_gamma_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_inverted_gamma_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_inverted_gamma_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_inverted_gamma_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_inverted_gamma_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_inverted_gamma_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_inverted_gamma_amplitude ################ */

/* ################ start peak_kumaraswamy_area ################ */
/**
 * \defgroup peak_kumaraswamy_area Kumaraswamy Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Kumaraswamy peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{ab}{D}\,z^{a-1}(1-z^a)^{b-1},\quad z = \frac{x-x_{\min}}{D},\ D = x_{\max}-x_{\min},\qquad x_m = x_{\min} + D\Big(\frac{a-1}{ab-1}\Big)^{1/a}
 * \f]
 *
 * Like the beta distribution but with closed cumulative F = 1 - (1 - z^a)^b and quantile.
 *
 * History: 2026-11-24 (patch 15a_peaks): the area version divided twice by the width.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xmin</td>
 *       <td>x_min: lower end</td>
 *       <td>(default=-0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xmax</td>
 *       <td>x_max: upper end</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>a: shape</td>
 *       <td>(default=2.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>b: shape</td>
 *       <td>(default=2.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_kumaraswamy_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_kumaraswamy_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_kumaraswamy_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_kumaraswamy_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_kumaraswamy_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_kumaraswamy_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_kumaraswamy_area ################ */

/* ################ start peak_kumaraswamy_amplitude ################ */
/**
 * \defgroup peak_kumaraswamy_amplitude Kumaraswamy Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Kumaraswamy peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{ab}{D}\,z^{a-1}(1-z^a)^{b-1},\quad z = \frac{x-x_{\min}}{D},\ D = x_{\max}-x_{\min},\qquad x_m = x_{\min} + D\Big(\frac{a-1}{ab-1}\Big)^{1/a}
 * \f]
 *
 * Like the beta distribution but with closed cumulative F = 1 - (1 - z^a)^b and quantile.
 *
 * History: 2026-11-24 (patch 15a_peaks): the area version divided twice by the width.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xmin</td>
 *       <td>x_min: lower end</td>
 *       <td>(default=-0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xmax</td>
 *       <td>x_max: upper end</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>a: shape</td>
 *       <td>(default=2.6)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>b: shape</td>
 *       <td>(default=2.6)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_kumaraswamy_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_kumaraswamy_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_kumaraswamy_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_kumaraswamy_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_kumaraswamy_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_kumaraswamy_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_kumaraswamy_amplitude ################ */

/* ################ start peak_laplace_area ################ */
/**
 * \defgroup peak_laplace_area Laplace Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Laplace peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{2W}e^{-|x-x_c|/W}
 * \f]
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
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
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_laplace_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_laplace_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_laplace_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_laplace_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_laplace_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_laplace_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_laplace_area ################ */

/* ################ start peak_laplace_amplitude ################ */
/**
 * \defgroup peak_laplace_amplitude Laplace Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Laplace peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{2W}e^{-|x-x_c|/W}
 * \f]
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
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
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_laplace_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_laplace_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_laplace_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_laplace_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_laplace_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_laplace_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_laplace_amplitude ################ */

/* ################ start peak_logistic_area ################ */
/**
 * \defgroup peak_logistic_area Logistic Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Logistic peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{e^{-|z|}}{W\,(1+e^{-|z|})^2},\quad z = \frac{x-x_c}{W}
 * \f]
 *
 * Variance pi^2W^2/3.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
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
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_logistic_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_logistic_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_logistic_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_logistic_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_logistic_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_logistic_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_logistic_area ################ */

/* ################ start peak_logistic_amplitude ################ */
/**
 * \defgroup peak_logistic_amplitude Logistic Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Logistic peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{e^{-|z|}}{W\,(1+e^{-|z|})^2},\quad z = \frac{x-x_c}{W}
 * \f]
 *
 * Variance pi^2W^2/3.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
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
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_logistic_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_logistic_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_logistic_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_logistic_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_logistic_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_logistic_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_logistic_amplitude ################ */

/* ################ start peak_logit_amplitude ################ */
/**
 * \defgroup peak_logit_amplitude LogitNormal Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Logit-normal peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{\sigma\sqrt{2\pi}\,D}\,\frac{1}{z(1-z)}\exp\!\Big(-\frac{(\mathrm{logit}\,z-\mu)^2}{2\sigma^2}\Big),\quad z = \frac{x-x_{\min}}{D}
 * \f]
 *
 * logit z = ln(z/(1 - z)) is normally distributed; bimodal for sigma^2 > 2. The mode of the amplitude version is
 * the root of logit z - mu - sigma^2(2z - 1) (sigma^2 <= 2).
 *
 * History: 2026-11-24 (patch 15a_peaks): the amplitude version failed for mu = 0.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b x_min</td>
 *       <td>x_min: lower end</td>
 *       <td>(default=-0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b x_max</td>
 *       <td>x_max: upper end</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b mu</td>
 *       <td>mu: location of logit z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma</td>
 *       <td>sigma: width of logit z</td>
 *       <td>(default=0.85)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_logit_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_logit_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_logit_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_logit_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_logit_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_logit_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_logit_amplitude ################ */

/* ################ start peak_logit_area ################ */
/**
 * \defgroup peak_logit_area LogitNormal Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Logit-normal peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{\sigma\sqrt{2\pi}\,D}\,\frac{1}{z(1-z)}\exp\!\Big(-\frac{(\mathrm{logit}\,z-\mu)^2}{2\sigma^2}\Big),\quad z = \frac{x-x_{\min}}{D}
 * \f]
 *
 * logit z = ln(z/(1 - z)) is normally distributed; bimodal for sigma^2 > 2. The mode of the amplitude version is
 * the root of logit z - mu - sigma^2(2z - 1) (sigma^2 <= 2).
 *
 * History: 2026-11-24 (patch 15a_peaks): the amplitude version failed for mu = 0.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b x_min</td>
 *       <td>x_min: lower end</td>
 *       <td>(default=-0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b x_max</td>
 *       <td>x_max: upper end</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b mu</td>
 *       <td>mu: location of logit z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma</td>
 *       <td>sigma: width of logit z</td>
 *       <td>(default=0.85)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_logit_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_logit_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_logit_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_logit_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_logit_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_logit_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_logit_area ################ */


/* ################ start peak_loglogistic_area ################ */
/**
 * \defgroup peak_loglogistic_area LogLogistic Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Log-logistic (Fisk) peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{e^{-|z|}}{\sigma\,(x-x_0)\,(1+e^{-|z|})^2},\quad z = \frac{\ln((x-x_0)/\mu)}{\sigma},\qquad x_m = x_0 + \mu\Big(\frac{1-\sigma}{1+\sigma}\Big)^\sigma
 * \f]
 *
 * History: 2026-11-24 (patch 15a_peaks): the mode of the amplitude version ignored the location x0.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b x0</td>
 *       <td>x0: lower end of the support</td>
 *       <td>(default=-0.25)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b mu</td>
 *       <td>mu: scale (median above x0)</td>
 *       <td>(default=1.75)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma</td>
 *       <td>sigma: shape (< 1 for a maximum)</td>
 *       <td>(default=0.45)</td>
 *       <td>(0;1)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_loglogistic_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_loglogistic_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_loglogistic_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_loglogistic_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_loglogistic_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_loglogistic_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_loglogistic_area ################ */

/* ################ start peak_loglogistic_amplitude ################ */
/**
 * \defgroup peak_loglogistic_amplitude LogLogistic Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Log-logistic (Fisk) peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{e^{-|z|}}{\sigma\,(x-x_0)\,(1+e^{-|z|})^2},\quad z = \frac{\ln((x-x_0)/\mu)}{\sigma},\qquad x_m = x_0 + \mu\Big(\frac{1-\sigma}{1+\sigma}\Big)^\sigma
 * \f]
 *
 * History: 2026-11-24 (patch 15a_peaks): the mode of the amplitude version ignored the location x0.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b x0</td>
 *       <td>x0: lower end of the support</td>
 *       <td>(default=-0.25)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b mu</td>
 *       <td>mu: scale (median above x0)</td>
 *       <td>(default=1.75)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma</td>
 *       <td>sigma: shape (< 1 for a maximum)</td>
 *       <td>(default=0.45)</td>
 *       <td>(0;1)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_loglogistic_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_loglogistic_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_loglogistic_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_loglogistic_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_loglogistic_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_loglogistic_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_loglogistic_amplitude ################ */

/* ################ start peak_lognormal_area ################ */
/**
 * \defgroup peak_lognormal_area LogNormal Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Log-normal peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{\sqrt{2\pi}\,\sigma\,(x-x_0)}\exp\!\Big(-\frac{\ln^2((x-x_0)/\mu)}{2\sigma^2}\Big),\qquad x_m = x_0 + \mu e^{-\sigma^2}
 * \f]
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b mu</td>
 *       <td>mu: median above x0</td>
 *       <td>(default=1.75)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma</td>
 *       <td>sigma: width of ln x</td>
 *       <td>(default=0.55)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b x0</td>
 *       <td>x0: lower end of the support</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_lognormal_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lognormal_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_lognormal_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lognormal_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_lognormal_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lognormal_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_lognormal_area ################ */

/* ################ start peak_lognormal_amplitude ################ */
/**
 * \defgroup peak_lognormal_amplitude LogNormal Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Log-normal peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{\sqrt{2\pi}\,\sigma\,(x-x_0)}\exp\!\Big(-\frac{\ln^2((x-x_0)/\mu)}{2\sigma^2}\Big),\qquad x_m = x_0 + \mu e^{-\sigma^2}
 * \f]
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b mu</td>
 *       <td>mu: median above x0</td>
 *       <td>(default=1.75)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma</td>
 *       <td>sigma: width of ln x</td>
 *       <td>(default=0.55)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b x0</td>
 *       <td>x0: lower end of the support</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_lognormal_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lognormal_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_lognormal_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lognormal_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_lognormal_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lognormal_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_lognormal_amplitude ################ */

/* ################ start peak_lognormal4parameter_area ################ */
/**
 * \defgroup peak_lognormal4parameter_area LogNormal4Parameter Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Log-normal 4-parameter peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) \propto \exp\!\Big(-\frac{\ln2}{\ln^2 s}\,\ln^2\!\Big(\frac{(x-x_c)(s^2-1)}{sW} + 1\Big)\Big),\quad \text{normalised by } \frac{\sqrt{\ln2}\,(s^2-1)}{W s\ln s\sqrt\pi\;e^{\ln^2s/(4\ln2)}}
 * \f]
 *
 * The chromatographic log-normal of PeakFit, parametrised by mode, FWHM and the ratio of the right to the left
 * half width; s = 1 is a Gaussian with FWHM W.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: mode</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: full width at half maximum</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>s: asymmetry (ratio of the half widths; 1 Gaussian)</td>
 *       <td>(default=0.949)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_lognormal4parameter_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lognormal4parameter_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_lognormal4parameter_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lognormal4parameter_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_lognormal4parameter_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lognormal4parameter_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_lognormal4parameter_area ################ */

/* ################ start peak_lognormal4parameter_amplitude ################ */
/**
 * \defgroup peak_lognormal4parameter_amplitude LogNormal4Parameter Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Log-normal 4-parameter peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) \propto \exp\!\Big(-\frac{\ln2}{\ln^2 s}\,\ln^2\!\Big(\frac{(x-x_c)(s^2-1)}{sW} + 1\Big)\Big),\quad \text{normalised by } \frac{\sqrt{\ln2}\,(s^2-1)}{W s\ln s\sqrt\pi\;e^{\ln^2s/(4\ln2)}}
 * \f]
 *
 * The chromatographic log-normal of PeakFit, parametrised by mode, FWHM and the ratio of the right to the left
 * half width; s = 1 is a Gaussian with FWHM W.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: mode</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: full width at half maximum</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>s: asymmetry (ratio of the half widths; 1 Gaussian)</td>
 *       <td>(default=0.949)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_lognormal4parameter_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lognormal4parameter_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_lognormal4parameter_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lognormal4parameter_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_lognormal4parameter_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lognormal4parameter_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_lognormal4parameter_amplitude ################ */

/* ################ start peak_lorentzian_area ################ */
/**
 * \defgroup peak_lorentzian_area Lorentzian Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Lorentzian (Cauchy) peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{\pi W}\,\frac{1}{1+((x-x_c)/W)^2}
 * \f]
 *
 * Mean and variance do not exist.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: half width at half maximum</td>
 *       <td>(default=0.775)</td>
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
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_lorentzian_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lorentzian_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_lorentzian_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lorentzian_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_lorentzian_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lorentzian_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_lorentzian_area ################ */

/* ################ start peak_lorentzian_amplitude ################ */
/**
 * \defgroup peak_lorentzian_amplitude Lorentzian Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Lorentzian (Cauchy) peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{1}{\pi W}\,\frac{1}{1+((x-x_c)/W)^2}
 * \f]
 *
 * Mean and variance do not exist.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: half width at half maximum</td>
 *       <td>(default=0.775)</td>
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
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_lorentzian_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lorentzian_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_lorentzian_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lorentzian_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_lorentzian_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_lorentzian_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_lorentzian_amplitude ################ */

/* ################ start peak_maxwell_area ################ */
/**
 * \defgroup peak_maxwell_area Maxwell Area
 * \ingroup ff_peak_area_a_m
 *
 * \brief Maxwell peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \sqrt{\frac2\pi}\,\frac{(x-x_0)^2}{W^3}e^{-(x-x_0)^2/2W^2},\quad x > x_0,\qquad x_m = x_0 + \sqrt2W
 * \f]
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b x0</td>
 *       <td>x0: lower end of the support</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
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
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_maxwell_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_maxwell_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_maxwell_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_maxwell_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_maxwell_area
 *
 * \sa sasfit_peak.h, ff_peak_area_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_maxwell_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_maxwell_area ################ */

/* ################ start peak_maxwell_amplitude ################ */
/**
 * \defgroup peak_maxwell_amplitude Maxwell Amplitude
 * \ingroup ff_peak_amplitudes_a_m
 *
 * \brief Maxwell peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \sqrt{\frac2\pi}\,\frac{(x-x_0)^2}{W^3}e^{-(x-x_0)^2/2W^2},\quad x > x_0,\qquad x_m = x_0 + \sqrt2W
 * \f]
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b x0</td>
 *       <td>x0: lower end of the support</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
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
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_maxwell_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_maxwell_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_maxwell_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_maxwell_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_maxwell_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_a_m
 */
sasfit_peak_DLLEXP scalar sasfit_peak_maxwell_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_maxwell_amplitude ################ */

/* ################ start peak_pearsonIV_area ################ */
/**
 * \defgroup peak_pearsonIV_area PearsonIV Area
 * \ingroup ff_peak_area_n_z
 *
 * \brief Pearson IV peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = k\,(1+z^2)^{-m}e^{-\nu\arctan z},\quad z = \frac{x-x_c}{W} - \frac{\nu}{2m},\quad k = \frac{|\Gamma(m+i\nu/2)/\Gamma(m)|^2}{W\,B(m-\frac12,\frac12)}
 * \f]
 *
 * nu = 0 is the Pearson VII / Student-t shape; moments of order < 2m - 1 exist.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: mode</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape1</td>
 *       <td>m: shape 1 (tail exponent, > 1/2)</td>
 *       <td>(default=2.4)</td>
 *       <td>(0.5;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape2</td>
 *       <td>nu: shape 2 (skewness)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_pearsonIV_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pearsonIV_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pearsonIV_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pearsonIV_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pearsonIV_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pearsonIV_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_pearsonIV_area ################ */

/* ################ start peak_pearsonIV_amplitude ################ */
/**
 * \defgroup peak_pearsonIV_amplitude PearsonIV Amplitude
 * \ingroup ff_peak_amplitudes_n_z
 *
 * \brief Pearson IV peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = k\,(1+z^2)^{-m}e^{-\nu\arctan z},\quad z = \frac{x-x_c}{W} - \frac{\nu}{2m},\quad k = \frac{|\Gamma(m+i\nu/2)/\Gamma(m)|^2}{W\,B(m-\frac12,\frac12)}
 * \f]
 *
 * nu = 0 is the Pearson VII / Student-t shape; moments of order < 2m - 1 exist.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: mode</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape1</td>
 *       <td>m: shape 1 (tail exponent, > 1/2)</td>
 *       <td>(default=2.4)</td>
 *       <td>(0.5;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape2</td>
 *       <td>nu: shape 2 (skewness)</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_pearsonIV_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pearsonIV_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pearsonIV_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pearsonIV_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pearsonIV_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pearsonIV_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_pearsonIV_amplitude ################ */

/* ################ start peak_pearsonVII_area ################ */
/**
 * \defgroup peak_pearsonVII_area PearsonVII Area
 * \ingroup ff_peak_area_n_z
 *
 * \brief Pearson VII peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{2\,\Gamma(m)\sqrt{2^{1/m}-1}}{\sqrt\pi\,\Gamma(m-\frac12)\,W}\Big(1 + 4z^2(2^{1/m}-1)\Big)^{-m},\quad z = \frac{x-x_c}{W}
 * \f]
 *
 * A Student t distribution with 2m - 1 degrees of freedom, parametrised by its FWHM.
 *
 * History: 2026-11-24 (patch 15a_peaks): the area version was off by a factor 2.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: full width at half maximum</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>m: shape (1 Lorentzian, inf Gaussian)</td>
 *       <td>(default=3.35)</td>
 *       <td>(0.5;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_pearsonVII_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pearsonVII_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pearsonVII_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pearsonVII_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pearsonVII_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pearsonVII_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_pearsonVII_area ################ */

/* ################ start peak_pearsonVII_amplitude ################ */
/**
 * \defgroup peak_pearsonVII_amplitude PearsonVII Amplitude
 * \ingroup ff_peak_amplitudes_n_z
 *
 * \brief Pearson VII peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{2\,\Gamma(m)\sqrt{2^{1/m}-1}}{\sqrt\pi\,\Gamma(m-\frac12)\,W}\Big(1 + 4z^2(2^{1/m}-1)\Big)^{-m},\quad z = \frac{x-x_c}{W}
 * \f]
 *
 * A Student t distribution with 2m - 1 degrees of freedom, parametrised by its FWHM.
 *
 * History: 2026-11-24 (patch 15a_peaks): the area version was off by a factor 2.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: full width at half maximum</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>m: shape (1 Lorentzian, inf Gaussian)</td>
 *       <td>(default=3.35)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_pearsonVII_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pearsonVII_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pearsonVII_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pearsonVII_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pearsonVII_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pearsonVII_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_pearsonVII_amplitude ################ */

/* ################ start peak_powerlognormal_area ################ */
/**
 * \defgroup peak_powerlognormal_area power LogNormal Area
 * \ingroup ff_peak_area_n_z
 *
 * \brief Power log-normal peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{p}{z\,\sigma s}\,\varphi\!\Big(\frac{\ln z}{s}\Big)\,\Phi\!\Big(-\frac{\ln z}{s}\Big)^{p-1},\quad z = \frac{x-X_0}{\sigma} > 0
 * \f]
 *
 * p = 1 is the log-normal. Only the area version exists.
 * Only the area version exists.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b location</td>
 *       <td>X0: lower end of the support</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>sigma: scale</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>s: shape of the log-normal</td>
 *       <td>(default=0.9)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b p</td>
 *       <td>p: power</td>
 *       <td>(default=1.1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_powerlognormal_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_powerlognormal_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_powerlognormal_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_powerlognormal_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_powerlognormal_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_powerlognormal_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_powerlognormal_area ################ */

/* ################ start peak_powernormal_area ################ */
/**
 * \defgroup peak_powernormal_area power Normal Area
 * \ingroup ff_peak_area_n_z
 *
 * \brief Power normal peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{p}{\sigma}\,\varphi(z)\,\Phi(-z)^{p-1},\quad z = \frac{x-X_0}{\sigma}
 * \f]
 *
 * p = 1 is a Gaussian; Phi the normal cumulative. Only the area version exists.
 * Only the area version exists.
 *
 * \note Default (Size) Distribution: \ref Delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>area above the background</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b location</td>
 *       <td>X0: location</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>sigma: scale</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>p: power</td>
 *       <td>(default=1.1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_powernormal_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_powernormal_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_powernormal_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_powernormal_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_powernormal_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_powernormal_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_powernormal_area ################ */

/* ################ start peak_pulse_area ################ */
/**
 * \defgroup peak_pulse_area Pulse Area
 * \ingroup ff_peak_area_n_z
 *
 * \brief Pulse peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac2W\,e^{-z}(1-e^{-z}),\quad z = \frac{x-x_c}{W} \ge 0,\qquad x_m = x_c + W\ln2
 * \f]
 *
 * Rise and decay with the same time constant; cumulative (1 - e^(-z))^2.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: start of the pulse</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width</td>
 *       <td>(default=0.775)</td>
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
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_pulse_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pulse_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pulse_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_pulse_area ################ */

/* ################ start peak_pulse_amplitude ################ */
/**
 * \defgroup peak_pulse_amplitude Pulse Amplitude
 * \ingroup ff_peak_amplitudes_n_z
 *
 * \brief Pulse peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac2W\,e^{-z}(1-e^{-z}),\quad z = \frac{x-x_c}{W} \ge 0,\qquad x_m = x_c + W\ln2
 * \f]
 *
 * Rise and decay with the same time constant; cumulative (1 - e^(-z))^2.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: start of the pulse</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width</td>
 *       <td>(default=0.775)</td>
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
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_pulse_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pulse_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pulse_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_pulse_amplitude ################ */

/* ################ start peak_pulse_with_2nd_width_area ################ */
/**
 * \defgroup peak_pulse_with_2nd_width_area Pulse with 2nd width term Area
 * \ingroup ff_peak_area_n_z
 *
 * \brief Pulse peak with second width, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{w_1+w_2}{w_2^2}\,e^{-y/w_2}\big(1-e^{-y/w_1}\big),\quad y = x - x_c \ge 0,\qquad x_m = x_c + w_1\ln\frac{w_1+w_2}{w_1}
 * \f]
 *
 * History: 2026-11-24 (patch 15a_peaks): the background was read from p[4].
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: start of the pulse</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width1</td>
 *       <td>w1: rise width</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b width2</td>
 *       <td>w2: decay width</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_pulse_with_2nd_width_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_with_2nd_width_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pulse_with_2nd_width_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_with_2nd_width_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pulse_with_2nd_width_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_with_2nd_width_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_pulse_with_2nd_width_area ################ */

/* ################ start peak_pulse_with_2nd_width_amplitude ################ */
/**
 * \defgroup peak_pulse_with_2nd_width_amplitude Pulse with 2nd width term Amplitude
 * \ingroup ff_peak_amplitudes_n_z
 *
 * \brief Pulse peak with second width, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{w_1+w_2}{w_2^2}\,e^{-y/w_2}\big(1-e^{-y/w_1}\big),\quad y = x - x_c \ge 0,\qquad x_m = x_c + w_1\ln\frac{w_1+w_2}{w_1}
 * \f]
 *
 * History: 2026-11-24 (patch 15a_peaks): the background was read from p[4].
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: start of the pulse</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width1</td>
 *       <td>w1: rise width</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b width2</td>
 *       <td>w2: decay width</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_pulse_with_2nd_width_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_with_2nd_width_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pulse_with_2nd_width_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_with_2nd_width_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pulse_with_2nd_width_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_with_2nd_width_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_pulse_with_2nd_width_amplitude ################ */

/* ################ start peak_pulse_with_power_term_area ################ */
/**
 * \defgroup peak_pulse_with_power_term_area Pulse with power term Area
 * \ingroup ff_peak_area_n_z
 *
 * \brief Pulse peak with power term, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{s+1}{W}\,e^{-z}(1-e^{-z})^s,\quad z = \frac{x-x_c}{W} \ge 0,\qquad x_m = x_c + W\ln(s+1)
 * \f]
 *
 * Cumulative (1 - e^(-z))^(s+1); s = 1 is the pulse peak.
 *
 * History: 2026-11-24 (patch 15a_peaks): the background was read from p[4].
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: start of the pulse</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>s: power of the rising term</td>
 *       <td>(default=1.22)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_pulse_with_power_term_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_with_power_term_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pulse_with_power_term_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_with_power_term_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pulse_with_power_term_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_with_power_term_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_pulse_with_power_term_area ################ */

/* ################ start peak_pulse_with_power_term_amplitude ################ */
/**
 * \defgroup peak_pulse_with_power_term_amplitude Pulse with power term Amplitude
 * \ingroup ff_peak_amplitudes_n_z
 *
 * \brief Pulse peak with power term, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{s+1}{W}\,e^{-z}(1-e^{-z})^s,\quad z = \frac{x-x_c}{W} \ge 0,\qquad x_m = x_c + W\ln(s+1)
 * \f]
 *
 * Cumulative (1 - e^(-z))^(s+1); s = 1 is the pulse peak.
 *
 * History: 2026-11-24 (patch 15a_peaks): the background was read from p[4].
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: start of the pulse</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shaper</td>
 *       <td>s: power of the rising term</td>
 *       <td>(default=1.22)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_pulse_with_power_term_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_with_power_term_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pulse_with_power_term_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_with_power_term_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_pulse_with_power_term_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_pulse_with_power_term_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_pulse_with_power_term_amplitude ################ */

/* ################ start peak_student_t_area ################ */
/**
 * \defgroup peak_student_t_area Student-t Area
 * \ingroup ff_peak_area_n_z
 *
 * \brief Student t peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\Gamma\big(\frac{\nu+1}2\big)}{W\sqrt{\pi\nu}\,\Gamma\big(\frac\nu2\big)}\Big(1 + \frac{(x-x_c)^2}{\nu W^2}\Big)^{-(\nu+1)/2}
 * \f]
 *
 * History: 2026-11-24 (patch 15a_peaks): the background was read from p[4].
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: scale</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>nu: degrees of freedom (1 Lorentzian, inf Gaussian)</td>
 *       <td>(default=2.24)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_student_t_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_student_t_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_student_t_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_student_t_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_student_t_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_student_t_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_student_t_area ################ */

/* ################ start peak_student_t_amplitude ################ */
/**
 * \defgroup peak_student_t_amplitude Student-t Amplitude
 * \ingroup ff_peak_amplitudes_n_z
 *
 * \brief Student t peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\Gamma\big(\frac{\nu+1}2\big)}{W\sqrt{\pi\nu}\,\Gamma\big(\frac\nu2\big)}\Big(1 + \frac{(x-x_c)^2}{\nu W^2}\Big)^{-(\nu+1)/2}
 * \f]
 *
 * History: 2026-11-24 (patch 15a_peaks): the background was read from p[4].
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: scale</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>nu: degrees of freedom (1 Lorentzian, inf Gaussian)</td>
 *       <td>(default=2.24)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_student_t_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_student_t_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_student_t_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_student_t_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_student_t_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_student_t_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_student_t_amplitude ################ */

/* ################ start peak_voigt_area ################ */
/**
 * \defgroup peak_voigt_area Voigt Area
 * \ingroup ff_peak_area_n_z
 *
 * \brief Voigt peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\mathrm{Re}\,w(z)}{s\sqrt{2\pi}},\quad z = \frac{x-\mu+i\gamma}{s\sqrt2},\quad s = \frac{\sigma}{2\sqrt{2\ln2}}\ \text{(area version)},\quad s = \sigma\ \text{(amplitude version)}
 * \f]
 *
 * Convolution of a Gaussian and a Lorentzian; w the Faddeeva function.
 * sigma has a different meaning in the two versions of the C code (FWHM in the area, standard deviation in the
 * amplitude version); kept as in SASfit, listed as an open question.
 *
 * History: 2026-11-24 (patch 15a_peaks): the area version was off by a factor pi.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>mu: centre</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma</td>
 *       <td>sigma: Gaussian width (area version: FWHM; amplitude version: standard deviation)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b gamma</td>
 *       <td>gamma: half width at half maximum of the Lorentzian part</td>
 *       <td>(default=0.75)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_voigt_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_voigt_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_voigt_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_voigt_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_voigt_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_voigt_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_voigt_area ################ */

/* ################ start peak_voigt_amplitude ################ */
/**
 * \defgroup peak_voigt_amplitude Voigt Amplitude
 * \ingroup ff_peak_amplitudes_n_z
 *
 * \brief Voigt peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\mathrm{Re}\,w(z)}{s\sqrt{2\pi}},\quad z = \frac{x-\mu+i\gamma}{s\sqrt2},\quad s = \frac{\sigma}{2\sqrt{2\ln2}}\ \text{(area version)},\quad s = \sigma\ \text{(amplitude version)}
 * \f]
 *
 * Convolution of a Gaussian and a Lorentzian; w the Faddeeva function.
 * sigma has a different meaning in the two versions of the C code (FWHM in the area, standard deviation in the
 * amplitude version); kept as in SASfit, listed as an open question.
 *
 * History: 2026-11-24 (patch 15a_peaks): the area version was off by a factor pi.
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>mu: centre</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma</td>
 *       <td>sigma: Gaussian width (area version: FWHM; amplitude version: standard deviation)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b gamma</td>
 *       <td>gamma: half width at half maximum of the Lorentzian part</td>
 *       <td>(default=0.75)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_voigt_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_voigt_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_voigt_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_voigt_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_voigt_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_voigt_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_voigt_amplitude ################ */

/* ################ start peak_weibull_area ################ */
/**
 * \defgroup peak_weibull_area Weibull Area
 * \ingroup ff_peak_area_n_z
 *
 * \brief Weibull peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac sW\,z^{s-1}e^{-z^s},\quad z = \frac{x-x_c}{W} + \Big(\frac{s-1}{s}\Big)^{1/s} \ge 0,\qquad x_m = x_c
 * \f]
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: mode</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>s: shape (> 1 for a maximum)</td>
 *       <td>(default=3.1)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_weibull_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_weibull_area(scalar q, sasfit_param * p);

/**
 * \ingroup peak_weibull_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_weibull_area_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_weibull_area
 *
 * \sa sasfit_peak.h, ff_peak_area_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_weibull_area_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_weibull_area ################ */

/* ################ start peak_weibull_amplitude ################ */
/**
 * \defgroup peak_weibull_amplitude Weibull Amplitude
 * \ingroup ff_peak_amplitudes_n_z
 *
 * \brief Weibull peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac sW\,z^{s-1}e^{-z^s},\quad z = \frac{x-x_c}{W} + \Big(\frac{s-1}{s}\Big)^{1/s} \ge 0,\qquad x_m = x_c
 * \f]
 *
 * \note Default (Size) Distribution: \ref Delta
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
 *       <td>x_c: mode</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b width</td>
 *       <td>W: width (scale)</td>
 *       <td>(default=0.775)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b shape</td>
 *       <td>s: shape (> 1 for a maximum)</td>
 *       <td>(default=3.1)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b backgr</td>
 *       <td>background y0</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup peak_weibull_amplitudes
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_weibull_amplitude(scalar q, sasfit_param * p);

/**
 * \ingroup peak_weibull_amplitudes
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_weibull_amplitude_f(scalar q, sasfit_param * p);

/**
 * \ingroup peak_weibull_amplitude
 *
 * \sa sasfit_peak.h, ff_peak_amplitudes_n_z
 */
sasfit_peak_DLLEXP scalar sasfit_peak_weibull_amplitude_v(scalar q, sasfit_param * p, int dist);
/* ################ stop peak_weibull_amplitude ################ */

#endif // this file

