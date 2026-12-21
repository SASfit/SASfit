/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_KAPPA_GENERALIZED_DISTRIBUTION_H
#define SASFIT_PLUGIN_KAPPA_GENERALIZED_DISTRIBUTION_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_kappa_generalized_distribution.h
 * Public available functions and descriptions of the kappa_generalized_distribution plugin.
 */

/**
 * \def sasfit_kappa_generalized_distribution_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_kappa_generalized_distribution_EXPORTS)
	#ifdef sasfit_kappa_generalized_distribution_DLLEXP
	#undef sasfit_kappa_generalized_distribution_DLLEXP
	#endif
	#define sasfit_kappa_generalized_distribution_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_kappa_generalized_distribution_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_kappa_generalized_distribution_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_kappa_generalized_gamma_distribution__area_ ################ */
/**
 * \defgroup ff_kappa_generalized_gamma_distribution__area_ kappa-generalized gamma distribution (area)
 * \ingroup ff_peak_area_generalized
 *
 * \brief kappa-generalized gamma peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{N_\kappa}{\sigma}\,z^{\alpha\nu-1}\exp_\kappa(-\beta z^\alpha),\quad z = \frac{x-\xi}{\sigma} > 0,\qquad \exp_\kappa(t) = \big(\sqrt{1+\kappa^2t^2}+\kappa t\big)^{1/\kappa}
 * \f]
 *
 * Kaniadakis' kappa-deformed generalized gamma; power-law tail z^(-alpha/kappa) for kappa > 0. N_kappa contains
 * Gamma(1/2kappa +/- nu/2); this function has no background parameter.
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
 *       <td>xi: lower end of the support</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b kappa</td>
 *       <td>kappa: deformation (0: generalized gamma)</td>
 *       <td>(default=0.3)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: exponent</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: rate</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>nu: shape</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_kappa_generalized_gamma_distribution__area_
 *
 * \sa sasfit_kappa_generalized_distribution.h, ff_peak_area_generalized
 */
sasfit_kappa_generalized_distribution_DLLEXP scalar sasfit_ff_kappa_generalized_gamma_distribution__area_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_kappa_generalized_gamma_distribution__area_
 *
 * \sa sasfit_kappa_generalized_distribution.h, ff_peak_area_generalized
 */
sasfit_kappa_generalized_distribution_DLLEXP scalar sasfit_ff_kappa_generalized_gamma_distribution__area__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_kappa_generalized_gamma_distribution__area_
 *
 * \sa sasfit_kappa_generalized_distribution.h, ff_peak_area_generalized
 */
sasfit_kappa_generalized_distribution_DLLEXP scalar sasfit_ff_kappa_generalized_gamma_distribution__area__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_kappa_generalized_gamma_distribution__area_ ################ */

/* ################ start ff_kappa_generalized_gamma_distribution__ampl_ ################ */
/**
 * \defgroup ff_kappa_generalized_gamma_distribution__ampl_ kappa-generalized gamma distribution (ampl)
 * \ingroup ff_peak_amplitudes_generalized
 *
 * \brief kappa-generalized gamma peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   p(x) = \frac{N_\kappa}{\sigma}\,z^{\alpha\nu-1}\exp_\kappa(-\beta z^\alpha),\quad z = \frac{x-\xi}{\sigma} > 0,\qquad \exp_\kappa(t) = \big(\sqrt{1+\kappa^2t^2}+\kappa t\big)^{1/\kappa}
 * \f]
 *
 * Kaniadakis' kappa-deformed generalized gamma; power-law tail z^(-alpha/kappa) for kappa > 0. N_kappa contains
 * Gamma(1/2kappa +/- nu/2); this function has no background parameter.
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
 *       <td>\b sigma</td>
 *       <td>sigma: scale</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>xi: lower end of the support</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b kappa</td>
 *       <td>kappa: deformation (0: generalized gamma)</td>
 *       <td>(default=0.3)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: exponent</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: rate</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>nu: shape</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_kappa_generalized_gamma_distribution__ampl_
 *
 * \sa sasfit_kappa_generalized_distribution.h, ff_peak_amplitudes_generalized
 */
sasfit_kappa_generalized_distribution_DLLEXP scalar sasfit_ff_kappa_generalized_gamma_distribution__ampl_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_kappa_generalized_gamma_distribution__ampl_
 *
 * \sa sasfit_kappa_generalized_distribution.h, ff_peak_amplitudes_generalized
 */
sasfit_kappa_generalized_distribution_DLLEXP scalar sasfit_ff_kappa_generalized_gamma_distribution__ampl__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_kappa_generalized_gamma_distribution__ampl_
 *
 * \sa sasfit_kappa_generalized_distribution.h, ff_peak_amplitudes_generalized
 */
sasfit_kappa_generalized_distribution_DLLEXP scalar sasfit_ff_kappa_generalized_gamma_distribution__ampl__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_kappa_generalized_gamma_distribution__ampl_ ################ */

/* ################ start ff_kappa_logistic_distribution__area_ ################ */
/**
 * \defgroup ff_kappa_logistic_distribution__area_ kappa-logistic distribution (area)
 * \ingroup ff_peak_area_generalized
 *
 * \brief kappa-logistic peak, area version: f(x) = y0 + A p(x) with the normalised shape p (A = area above the background y0)
 *
 * Area version: f(x) = y0 + A p(x), where p(x) is normalised (int p(x) dx = 1), so that A is the peak area above
 * the background y0.
 *
 * Normalised shape:
 * \f[
 *   F(x) = \frac{1-\exp_\kappa(-\beta z^\alpha)}{1+(\lambda-1)\exp_\kappa(-\beta z^\alpha)},\quad z = \frac{x-\xi}{\sigma} > 0,\qquad p = F'
 * \f]
 *
 * Closed cumulative and quantile. No background parameter. The maximum of the amplitude version is found by a
 * scan of ln z and a golden-section search.
 *
 * History: 2026-11-24 (patch 15a): the amplitude version was normalised by the density at the mode of the
 * kappa-generalized gamma distribution (a wrong point).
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
 *       <td>xi: lower end of the support</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b kappa</td>
 *       <td>kappa: deformation</td>
 *       <td>(default=0.3)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: exponent</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: rate</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>lambda: logistic parameter (1: kappa-Weibull)</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_kappa_logistic_distribution__area_
 *
 * \sa sasfit_kappa_generalized_distribution.h, ff_peak_area_generalized
 */
sasfit_kappa_generalized_distribution_DLLEXP scalar sasfit_ff_kappa_logistic_distribution__area_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_kappa_logistic_distribution__area_
 *
 * \sa sasfit_kappa_generalized_distribution.h, ff_peak_area_generalized
 */
sasfit_kappa_generalized_distribution_DLLEXP scalar sasfit_ff_kappa_logistic_distribution__area__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_kappa_logistic_distribution__area_
 *
 * \sa sasfit_kappa_generalized_distribution.h, ff_peak_area_generalized
 */
sasfit_kappa_generalized_distribution_DLLEXP scalar sasfit_ff_kappa_logistic_distribution__area__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_kappa_logistic_distribution__area_ ################ */

/* ################ start ff_kappa_logistic_distribution__ampl_ ################ */
/**
 * \defgroup ff_kappa_logistic_distribution__ampl_ kappa-logistic distribution (ampl)
 * \ingroup ff_peak_amplitudes_generalized
 *
 * \brief kappa-logistic peak, amplitude version: f(x) = y0 + A p(x)/p(x_mode) (A = height of the maximum above the background y0)
 *
 * Amplitude version: f(x) = y0 + A p(x)/p(x_m), x_m = position of the maximum (mode), so that A is the peak
 * height above the background y0.
 *
 * Normalised shape:
 * \f[
 *   F(x) = \frac{1-\exp_\kappa(-\beta z^\alpha)}{1+(\lambda-1)\exp_\kappa(-\beta z^\alpha)},\quad z = \frac{x-\xi}{\sigma} > 0,\qquad p = F'
 * \f]
 *
 * Closed cumulative and quantile. No background parameter. The maximum of the amplitude version is found by a
 * scan of ln z and a golden-section search.
 *
 * History: 2026-11-24 (patch 15a): the amplitude version was normalised by the density at the mode of the
 * kappa-generalized gamma distribution (a wrong point).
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
 *       <td>\b sigma</td>
 *       <td>sigma: scale</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>xi: lower end of the support</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b kappa</td>
 *       <td>kappa: deformation</td>
 *       <td>(default=0.3)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: exponent</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b beta</td>
 *       <td>beta: rate</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>lambda: logistic parameter (1: kappa-Weibull)</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_kappa_logistic_distribution__ampl_
 *
 * \sa sasfit_kappa_generalized_distribution.h, ff_peak_amplitudes_generalized
 */
sasfit_kappa_generalized_distribution_DLLEXP scalar sasfit_ff_kappa_logistic_distribution__ampl_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_kappa_logistic_distribution__ampl_
 *
 * \sa sasfit_kappa_generalized_distribution.h, ff_peak_amplitudes_generalized
 */
sasfit_kappa_generalized_distribution_DLLEXP scalar sasfit_ff_kappa_logistic_distribution__ampl__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_kappa_logistic_distribution__ampl_
 *
 * \sa sasfit_kappa_generalized_distribution.h, ff_peak_amplitudes_generalized
 */
sasfit_kappa_generalized_distribution_DLLEXP scalar sasfit_ff_kappa_logistic_distribution__ampl__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_kappa_logistic_distribution__ampl_ ################ */


#endif // this file

