/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#ifndef SASFIT_PLUGIN_GENERALIZED_DISTRIBUTIONS_H
#define SASFIT_PLUGIN_GENERALIZED_DISTRIBUTIONS_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_generalized_distributions.h
 * Public available functions and descriptions of the generalized_distributions plugin.
 */

/**
 * \def sasfit_generalized_distributions_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_generalized_distributions_EXPORTS)
	#ifdef sasfit_generalized_distributions_DLLEXP
	#undef sasfit_generalized_distributions_DLLEXP
	#endif
	#define sasfit_generalized_distributions_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_generalized_distributions_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_generalized_distributions_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_generalized_hyperbolic__ampl_ ################ */
/**
 * \defgroup ff_generalized_hyperbolic__ampl_ generalized hyperbolic (Ampl)
 * \ingroup ff_peak_amplitudes_generalized
 *
 * \brief Generalized hyperbolic peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) \propto e^{\beta(x-\mu)}\,\frac{K_{\lambda-1/2}\big(\alpha\sqrt{\delta^2+(x-\mu)^2}\big)}{\big(\sqrt{\delta^2+(x-\mu)^2}/\alpha\big)^{1/2-\lambda}}
 * \f]
 *
 * Barndorff-Nielsen's family; lambda = 1 hyperbolic, lambda = -1/2 normal inverse Gaussian. K the modified
 * Bessel function of the second kind.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>lambda: index</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: tail steepness</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: asymmetry</td>
 *       <td>(default=0.5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>delta: scale</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b mu</td>
 *       <td>mu: location</td>
 *       <td>(default=0.5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b y0</td>
 *       <td>y0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_generalized_hyperbolic__ampl_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_amplitudes_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_hyperbolic__ampl_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_hyperbolic__ampl_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_amplitudes_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_hyperbolic__ampl__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_hyperbolic__ampl_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_amplitudes_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_hyperbolic__ampl__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_generalized_hyperbolic__ampl_ ################ */

/* ################ start ff_generalized_hyperbolic__area_ ################ */
/**
 * \defgroup ff_generalized_hyperbolic__area_ generalized hyperbolic (Area)
 * \ingroup ff_peak_area_generalized
 *
 * \brief Generalized hyperbolic peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) \propto e^{\beta(x-\mu)}\,\frac{K_{\lambda-1/2}\big(\alpha\sqrt{\delta^2+(x-\mu)^2}\big)}{\big(\sqrt{\delta^2+(x-\mu)^2}/\alpha\big)^{1/2-\lambda}}
 * \f]
 *
 * Barndorff-Nielsen's family; lambda = 1 hyperbolic, lambda = -1/2 normal inverse Gaussian. K the modified
 * Bessel function of the second kind.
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
 *       <td>\b lambda</td>
 *       <td>lambda: index</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: tail steepness</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: asymmetry</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>delta: scale</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b mu</td>
 *       <td>mu: location</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b y0</td>
 *       <td>y0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_generalized_hyperbolic__area_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_area_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_hyperbolic__area_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_hyperbolic__area_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_area_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_hyperbolic__area__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_hyperbolic__area_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_area_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_hyperbolic__area__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_generalized_hyperbolic__area_ ################ */

/* ################ start ff_generalized_extreme_value__ampl_ ################ */
/**
 * \defgroup ff_generalized_extreme_value__ampl_ generalized extreme value (Ampl)
 * \ingroup ff_peak_amplitudes_generalized
 *
 * \brief Generalized extreme value peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac1\sigma\,t^{\xi+1}e^{-t},\quad t = \Big(1 + \xi\frac{x-\mu}{\sigma}\Big)^{-1/\xi}\ (\xi \ne 0),\quad t = e^{-(x-\mu)/\sigma}\ (\xi = 0)
 * \f]
 *
 * Mode mu + sigma((1 + xi)^(-xi) - 1)/xi.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma</td>
 *       <td>sigma: scale</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>xi: shape (0 Gumbel, > 0 Fre chet, < 0 Weibull type)</td>
 *       <td>(default=0.1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b mu</td>
 *       <td>mu: location</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b y0</td>
 *       <td>y0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_generalized_extreme_value__ampl_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_amplitudes_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_extreme_value__ampl_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_extreme_value__ampl_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_amplitudes_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_extreme_value__ampl__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_extreme_value__ampl_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_amplitudes_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_extreme_value__ampl__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_generalized_extreme_value__ampl_ ################ */

/* ################ start ff_generalized_extreme_value__area_ ################ */
/**
 * \defgroup ff_generalized_extreme_value__area_ generalized extreme value (Area)
 * \ingroup ff_peak_area_generalized
 *
 * \brief Generalized extreme value peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac1\sigma\,t^{\xi+1}e^{-t},\quad t = \Big(1 + \xi\frac{x-\mu}{\sigma}\Big)^{-1/\xi}\ (\xi \ne 0),\quad t = e^{-(x-\mu)/\sigma}\ (\xi = 0)
 * \f]
 *
 * Mode mu + sigma((1 + xi)^(-xi) - 1)/xi.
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
 *       <td>\b sigma</td>
 *       <td>sigma: scale</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>xi: shape (0 Gumbel, > 0 Fre chet, < 0 Weibull type)</td>
 *       <td>(default=0.1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b mu</td>
 *       <td>mu: location</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b y0</td>
 *       <td>y0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_generalized_extreme_value__area_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_area_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_extreme_value__area_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_extreme_value__area_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_area_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_extreme_value__area__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_extreme_value__area_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_area_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_extreme_value__area__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_generalized_extreme_value__area_ ################ */

/* ################ start ff_exponentiated_generalized_pareto__ampl_ ################ */
/**
 * \defgroup ff_exponentiated_generalized_pareto__ampl_ exponentiated generalized Pareto (Ampl)
 * \ingroup ff_peak_amplitudes_generalized
 *
 * \brief Exponentiated generalized Pareto peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{e^x}{\sigma}\Big(1 + \frac\xi\sigma e^x\Big)^{-1/\xi-1}\quad(\text{the distribution of } \ln X,\ X\ \text{generalized Pareto})
 * \f]
 *
 * Mode ln sigma (xi > -1); xi = 0: p = e^(x - e^(x/sigma))/sigma.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma</td>
 *       <td>sigma: scale</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>xi: shape</td>
 *       <td>(default=0.2)</td>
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
 *       <td>\b y0</td>
 *       <td>y0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_exponentiated_generalized_pareto__ampl_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_amplitudes_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_exponentiated_generalized_pareto__ampl_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_exponentiated_generalized_pareto__ampl_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_amplitudes_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_exponentiated_generalized_pareto__ampl__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_exponentiated_generalized_pareto__ampl_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_amplitudes_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_exponentiated_generalized_pareto__ampl__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_exponentiated_generalized_pareto__ampl_ ################ */

/* ################ start ff_exponentiated_generalized_pareto__area_ ################ */
/**
 * \defgroup ff_exponentiated_generalized_pareto__area_ exponentiated generalized Pareto (Area)
 * \ingroup ff_peak_area_generalized
 *
 * \brief Exponentiated generalized Pareto peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{e^x}{\sigma}\Big(1 + \frac\xi\sigma e^x\Big)^{-1/\xi-1}\quad(\text{the distribution of } \ln X,\ X\ \text{generalized Pareto})
 * \f]
 *
 * Mode ln sigma (xi > -1); xi = 0: p = e^(x - e^(x/sigma))/sigma.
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
 *       <td>\b sigma</td>
 *       <td>sigma: scale</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>xi: shape</td>
 *       <td>(default=0.2)</td>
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
 *       <td>\b y0</td>
 *       <td>y0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_exponentiated_generalized_pareto__area_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_area_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_exponentiated_generalized_pareto__area_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_exponentiated_generalized_pareto__area_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_area_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_exponentiated_generalized_pareto__area__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_exponentiated_generalized_pareto__area_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_area_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_exponentiated_generalized_pareto__area__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_exponentiated_generalized_pareto__area_ ################ */

/* ################ start ff_generalized_normal__ampl_ ################ */
/**
 * \defgroup ff_generalized_normal__ampl_ generalized normal (Ampl)
 * \ingroup ff_peak_amplitudes_generalized
 *
 * \brief Generalized normal (skewed) peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\varphi(y)}{\alpha - \kappa(x-\xi)},\quad y = -\frac1\kappa\ln\!\Big(1 - \frac{\kappa(x-\xi)}{\alpha}\Big)
 * \f]
 *
 * The same shape as the generalized Gaussian 2 peak, with another parameter order.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: scale</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b kappa</td>
 *       <td>kappa: shape (skewness; 0 Gaussian)</td>
 *       <td>(default=0.1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>xi: location (median)</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b y0</td>
 *       <td>y0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_generalized_normal__ampl_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_amplitudes_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_normal__ampl_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_normal__ampl_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_amplitudes_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_normal__ampl__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_normal__ampl_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_amplitudes_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_normal__ampl__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_generalized_normal__ampl_ ################ */

/* ################ start ff_generalized_normal__area_ ################ */
/**
 * \defgroup ff_generalized_normal__area_ generalized normal (Area)
 * \ingroup ff_peak_area_generalized
 *
 * \brief Generalized normal (skewed) peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{\varphi(y)}{\alpha - \kappa(x-\xi)},\quad y = -\frac1\kappa\ln\!\Big(1 - \frac{\kappa(x-\xi)}{\alpha}\Big)
 * \f]
 *
 * The same shape as the generalized Gaussian 2 peak, with another parameter order.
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
 *       <td>alpha: scale</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b kappa</td>
 *       <td>kappa: shape (skewness; 0 Gaussian)</td>
 *       <td>(default=0.1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>xi: location (median)</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b y0</td>
 *       <td>y0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_generalized_normal__area_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_area_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_normal__area_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_normal__area_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_area_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_normal__area__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_normal__area_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_area_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_normal__area__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_generalized_normal__area_ ################ */

/* ################ start ff_generalized_inverse_gaussian__ampl_ ################ */
/**
 * \defgroup ff_generalized_inverse_gaussian__ampl_ generalized inverse Gaussian (Ampl)
 * \ingroup ff_peak_amplitudes_generalized
 *
 * \brief Generalized inverse Gaussian peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{(x/\eta)^{p-1}}{2\eta K_p(\theta)}\exp\!\Big(-\frac\theta2\Big(\frac x\eta + \frac\eta x\Big)\Big),\quad x > 0
 * \f]
 *
 * Mode eta((p - 1) + sqrt((p - 1)^2 + theta^2))/theta.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>height of the maximum above the background</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b theta</td>
 *       <td>theta: concentration</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta</td>
 *       <td>eta: scale</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b p</td>
 *       <td>p: index</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b y0</td>
 *       <td>y0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_generalized_inverse_gaussian__ampl_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_amplitudes_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_inverse_gaussian__ampl_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_inverse_gaussian__ampl_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_amplitudes_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_inverse_gaussian__ampl__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_inverse_gaussian__ampl_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_amplitudes_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_inverse_gaussian__ampl__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_generalized_inverse_gaussian__ampl_ ################ */

/* ################ start ff_generalized_inverse_gaussian__area_ ################ */
/**
 * \defgroup ff_generalized_inverse_gaussian__area_ generalized inverse Gaussian (Area)
 * \ingroup ff_peak_area_generalized
 *
 * \brief Generalized inverse Gaussian peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{(x/\eta)^{p-1}}{2\eta K_p(\theta)}\exp\!\Big(-\frac\theta2\Big(\frac x\eta + \frac\eta x\Big)\Big),\quad x > 0
 * \f]
 *
 * Mode eta((p - 1) + sqrt((p - 1)^2 + theta^2))/theta.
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
 *       <td>\b theta</td>
 *       <td>theta: concentration</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta</td>
 *       <td>eta: scale</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b p</td>
 *       <td>p: index</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b y0</td>
 *       <td>y0: background</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_generalized_inverse_gaussian__area_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_area_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_inverse_gaussian__area_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_inverse_gaussian__area_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_area_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_inverse_gaussian__area__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_inverse_gaussian__area_
 *
 * \sa sasfit_generalized_distributions.h, ff_peak_area_generalized
 */
sasfit_generalized_distributions_DLLEXP scalar sasfit_ff_generalized_inverse_gaussian__area__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_generalized_inverse_gaussian__area_ ################ */

#endif // this file

