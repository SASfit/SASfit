/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SPHERICALSHELLS_PRIVATE_H
#define SPHERICALSHELLS_PRIVATE_H

/*
 * Header file for the implementation of the form factor itself.
 */

// optional, depends on form factor implementation
#include <gsl/gsl_math.h>
#include <gsl/gsl_sf.h>

// mandatory, no adjustments necessary
#include <sasfit_common.h>

// mandatory, no adjustments necessary
#ifdef MAKE_SASFIT_PLUGIN
  // mandatory, no adjustments necessary
  #include <sasfit_plugin.h>

  SASFIT_PLUGIN_INFO_DECL;

#else


#endif

// adjust according to the plugins name
#include "sasfit_sphericalshells.h"

//
// add local defines here:
// #define P0 param->p[0]
//

//
// helpers of the (random) multilamellar vesicles (2026-12-11)
//
#include <gsl/gsl_rng.h>
#include <gsl/gsl_randist.h>
#include <gsl/gsl_cdf.h>
static inline scalar mlv_k(scalar q, scalar r, scalar eta)
{
	scalar x = q*r, phi;
	if (fabs(x) < 0.1) {
		scalar x2 = x*x;
		phi = (1. - (211.*x2)/2860. + (2647.*x2*x2)/2162160.) / (1. + (15.*x2)/572. + (17.*x2*x2)/61776.);
	} else {
		phi = 3.0*(sin(x)-x*cos(x))/(x*x*x);
	}
	return 4.0/3.0*M_PI*r*r*r*eta*phi;
}

// <j0(q s)> of a step of random direction with length s uniform in [0, a] (a > 0): Si(qa)/(qa);
// fixed length a (fixed != 0): j0(qa)
static inline scalar mlv_step(scalar q, scalar a, int fixed)
{
	scalar x = q*fabs(a);
	if (x < 1e-4) return 1.0 - x*x/((fixed) ? 6.0 : 18.0);
	if (fixed) return sin(x)/x;
	return gsl_sf_Si(x)/x;
}

// Gauss-Hermite nodes (24) of a Gauss distribution with mean m and width s (one node for s = 0); returns the number
static const scalar MLV_GH_X[24] = {
	-6.0159255614257399, -5.2593829276680442, -4.6256627564237878, -4.053664402448149,
	-3.5200068130345246, -3.0125461375655647, -2.5238810170114272, -2.0490035736616989,
	-1.5842500109616942, -1.1267608176112451, -0.67417110703721228, -0.22441454747251557,
	0.22441454747251557, 0.67417110703721228, 1.1267608176112451, 1.5842500109616942,
	2.0490035736616989, 2.5238810170114272, 3.0125461375655647, 3.5200068130345246,
	4.053664402448149, 4.6256627564237878, 5.2593829276680442, 6.0159255614257399 };
static const scalar MLV_GH_W[24] = {
	1.6643684964891008e-16, 6.584620243078167e-13, 3.0462542699875555e-10, 4.018971174941438e-08,
	2.1582457049023414e-06, 5.6886916364043922e-05, 0.00082369248268841691, 0.0070483558100726731,
	0.037445470503230736, 0.12773962178455917, 0.28617953534644291, 0.42693116386869934,
	0.42693116386869934, 0.28617953534644291, 0.12773962178455917, 0.037445470503230736,
	0.0070483558100726731, 0.00082369248268841691, 5.6886916364043922e-05, 2.1582457049023414e-06,
	4.018971174941438e-08, 3.0462542699875555e-10, 6.584620243078167e-13, 1.6643684964891008e-16 };

static inline int mlv_gauss_nodes(scalar m, scalar s, scalar *x, scalar *w)
{
	int k;
	if (s == 0.0) {
		x[0] = m; w[0] = 1.0;
		return 1;
	}
	for (k = 0; k < 24; k++) {
		x[k] = m + M_SQRT2*s*MLV_GH_X[k];
		w[k] = MLV_GH_W[k]/M_SQRTPI;
	}
	return 24;
}

#endif // end of file

