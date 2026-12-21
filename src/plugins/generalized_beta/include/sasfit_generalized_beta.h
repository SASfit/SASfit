/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_GENERALIZED_BETA_H
#define SASFIT_PLUGIN_GENERALIZED_BETA_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_generalized_beta.h
 * Public available functions and descriptions of the generalized_beta plugin.
 */

/**
 * \def sasfit_generalized_beta_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_generalized_beta_EXPORTS)
	#ifdef sasfit_generalized_beta_DLLEXP
	#undef sasfit_generalized_beta_DLLEXP
	#endif
	#define sasfit_generalized_beta_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_generalized_beta_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_generalized_beta_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start sd_std_beta ################ */
/**
 * \defgroup sd_std_beta std. beta
 * \ingroup sd_plugins_beta
 *
 * \brief beta distribution function
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td></td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b bl</td>
 *       <td>lower boundary</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b bu</td>
 *       <td>uper boundary</td>
 *       <td>(default=100)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>number/volume/intensity distribution: 0/3/6</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b p</td>
 *       <td></td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b q</td>
 *       <td></td>
 *       <td>(default=5)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sd_std_beta
 *
 * \sa sasfit_generalized_beta.h, sd_plugins_beta
 */
sasfit_generalized_beta_DLLEXP scalar sasfit_sd_std_beta(scalar x, sasfit_param * p);

/**
 * \ingroup sd_std_beta
 *
 * \sa sasfit_generalized_beta.h, sd_plugins_beta
 */
sasfit_generalized_beta_DLLEXP scalar sasfit_sd_std_beta_f(scalar q, sasfit_param * p);

/**
 * \ingroup sd_std_beta
 *
 * \sa sasfit_generalized_beta.h, sd_plugins_beta
 */
sasfit_generalized_beta_DLLEXP scalar sasfit_sd_std_beta_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sd_std_beta ################ */


/* ################ start sd_wgb1 ################ */
/**
 * \defgroup sd_wgb1 WGB1
 * \ingroup sd_plugins_beta
 *
 * \brief \< weighted generalized beta distribution of first kind \>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td></td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b a</td>
 *       <td></td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b b</td>
 *       <td></td>
 *       <td>(default=50)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b k</td>
 *       <td></td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b p</td>
 *       <td></td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b q</td>
 *       <td></td>
 *       <td>(default=3)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sd_wgb1
 *
 * \sa sasfit_generalized_beta.h, sd_plugins_beta
 */
sasfit_generalized_beta_DLLEXP scalar sasfit_sd_wgb1(scalar q, sasfit_param * p);

/**
 * \ingroup sd_wgb1
 *
 * \sa sasfit_generalized_beta.h, sd_plugins_beta
 */
sasfit_generalized_beta_DLLEXP scalar sasfit_sd_wgb1_f(scalar q, sasfit_param * p);

/**
 * \ingroup sd_wgb1
 *
 * \sa sasfit_generalized_beta.h, sd_plugins_beta
 */
sasfit_generalized_beta_DLLEXP scalar sasfit_sd_wgb1_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sd_wgb1 ################ */

/* ################ start sd_wgb2 ################ */
/**
 * \defgroup sd_wgb2 WGB2
 * \ingroup sd_plugins_beta
 *
 * \brief \< weighted generalized beta distribution of second kind \>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td></td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b a</td>
 *       <td></td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b b</td>
 *       <td></td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b k</td>
 *       <td></td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b p</td>
 *       <td></td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b q</td>
 *       <td></td>
 *       <td>(default=3)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sd_wgb2
 *
 * \sa sasfit_generalized_beta.h, sd_plugins_beta
 */
sasfit_generalized_beta_DLLEXP scalar sasfit_sd_wgb2(scalar q, sasfit_param * p);

/**
 * \ingroup sd_wgb2
 *
 * \sa sasfit_generalized_beta.h, sd_plugins_beta
 */
sasfit_generalized_beta_DLLEXP scalar sasfit_sd_wgb2_f(scalar q, sasfit_param * p);

/**
 * \ingroup sd_wgb2
 *
 * \sa sasfit_generalized_beta.h, sd_plugins_beta
 */
sasfit_generalized_beta_DLLEXP scalar sasfit_sd_wgb2_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sd_wgb2 ################ */

/* ################ start sd_gb ################ */
/**
 * \defgroup sd_gb generalized beta
 * \ingroup sd_plugins_beta
 *
 * \brief generalized beta distribution GB(a,b,c,p,q) of McDonald & Xu (1995): f = N |a| x^(ap-1) (1-(1-c)(x/b)^a)^(q-1) / (b^(ap) B(p,q) (1+c (x/b)^a)^(p+q))
 *
 * McDonald, J. B. & Xu, Y. J. (1995). J. Econometrics 66, 133-152 (https://doi.org/10.1016/0304-4076(94)01612-4).
 * Y = t/(1+c t) with t = (x/b)^a is Beta(p,q) distributed; the support is 0 < x < b (1-c)^(-1/a) for a > 0.
 * GB contains GB1 (c = 0) and GB2 (c = 1), and with them the beta, generalized gamma, Burr, Dagum, log-logistic,
 * Weibull, ... distributions as special or limiting cases.
 * 2026-12-19: the unused parameters bl, bu and alpha were removed (parameters before: N, bl, bu, alpha, a, b, c, p, q).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b N</td>
 *       <td>number density (integral of f)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b a</td>
 *       <td>exponent a (a != 0; a < 0: support above b (1-c)^(-1/a))</td>
 *       <td>(default=2)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b b</td>
 *       <td>scale b</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b c</td>
 *       <td>c' with c = 1/(1+exp(-c')) in (0,1); c -> 0: GB1, c -> 1: GB2</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b p</td>
 *       <td>shape p</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b q</td>
 *       <td>shape q</td>
 *       <td>(default=3)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sd_gb
 *
 * \sa sasfit_generalized_beta.h, sd_plugins_beta
 */
sasfit_generalized_beta_DLLEXP scalar sasfit_sd_gb(scalar q, sasfit_param * p);

/**
 * \ingroup sd_gb
 *
 * \sa sasfit_generalized_beta.h, sd_plugins_beta
 */
sasfit_generalized_beta_DLLEXP scalar sasfit_sd_gb_f(scalar q, sasfit_param * p);

/**
 * \ingroup sd_gb
 *
 * \sa sasfit_generalized_beta.h, sd_plugins_beta
 */
sasfit_generalized_beta_DLLEXP scalar sasfit_sd_gb_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sd_gb ################ */


#endif // this file

