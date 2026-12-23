/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>
#include <stdlib.h>
#include <string.h>
#include <gsl/gsl_integration.h>

// define shortcuts for local parameters/variables

scalar sasfit_ff_guwelop_profile(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((x < 0.0), param, "x(%lg) < 0",x);
	SASFIT_CHECK_COND1((LAMBDA < 0.0), param, "lambda(%lg) < 0",LAMBDA); // modify condition to your needs
	SASFIT_CHECK_COND1((ALPHA < 0.0), param, "alpha(%lg) < 0",ALPHA); // modify condition to your needs
	SASFIT_CHECK_COND1((BETA < 0.0), param, "beta(%lg) < 0",BETA); // modify condition to your needs
	SASFIT_CHECK_COND1((GAMMA < 0.0), param, "gamma(%lg) < 0",GAMMA); // modify condition to your needs

	// insert your code here
	if (x>BU) return 0;
	return guwelop_eta(x, param);	// 2026-12-23: was N (1 - N F)
}

scalar sasfit_ff_guwelop_profile_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_guwelop_profile_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

// 2026-12-23: the cumulative distribution F of N = 1. sasfit_sd_p_guwelop_f gives N F since 2026-11-24 (as the size
// distributions), and the guwelop form factors and this profile computed N (1 - N F) since then (wrong for N != 1).
static scalar guwelop_F(scalar x, sasfit_param *param)
{
	sasfit_param sub;
	sasfit_init_param(&sub);
	memcpy(sub.p, param->p, sizeof(sub.p));
	sub.p[0] = 1.0;
	return sasfit_sd_p_guwelop_v(x, &sub, DISTRIBUTION_CUMULATIVE);
}

scalar guwelop_eta(scalar x, sasfit_param *param)
{
	return N*(1.0 - guwelop_F(x, param));
}

static int guwelop_cmp(const void *a, const void *b)
{
	scalar u = *(const scalar *) a, v = *(const scalar *) b;
	return (u > v) - (u < v);
}

// 2026-12-23: int_0^xend eta(x) K(qx) dx with xend = min(bu, Q(1 - 1e-14)) by Gauss-Legendre panels between the
// quantiles of F (graded towards 0, nodes resolving the oscillations of the kernel), as the Python port (guwelop.py).
// Before, sasfit_integrate up to Q(1 - nriq) lost relative accuracy for q lambda > 15 (1e-8 ... 1e-4).
scalar guwelop_fourier(scalar q, sasfit_param *param, int kernel)
{
	static const double yq[19] = {1e-12, 1e-8, 1e-5, 1e-3, 0.01, 0.05, 0.1, 0.2, 0.35, 0.5, 0.65, 0.8, 0.9, 0.95,
	                              0.99, 0.999, 1-1e-5, 1-1e-8, 1-1e-11};
	scalar edges[64], xend, x, w, a, b, k, s = 0;
	int ne = 0, i, j, n;
	gsl_integration_glfixed_table *t;

	xend = GSL_MIN(BU, sasfit_sd_p_guwelop_v(1.0-1e-14, param, DISTRIBUTION_QUANTILE));
	if (!gsl_finite(xend) || xend <= 0) return 0.0;
	edges[ne++] = 0.0;
	edges[ne++] = xend;
	for (i = 1; i <= 40; i++) edges[ne++] = xend*pow(2.0, -i);
	for (i = 0; i < 19; i++) {
		x = sasfit_sd_p_guwelop_v(yq[i], param, DISTRIBUTION_QUANTILE);
		if (gsl_finite(x) && x > 0 && x < xend) edges[ne++] = x;
	}
	qsort(edges, ne, sizeof(scalar), guwelop_cmp);
	for (i = 0; i+1 < ne; i++) {
		a = edges[i];
		b = edges[i+1];
		if (!(b > a)) continue;	// equal edges
		n = GSL_MIN(2000, 24 + (int) ceil(3.0*q*(b-a)/M_PI));
		t = gsl_integration_glfixed_table_alloc(n);
		for (j = 0; j < n; j++) {
			gsl_integration_glfixed_point(a, b, j, &x, &w, t);
			switch (kernel) {
			case 3: k = 4.0*M_PI*x*x*gsl_sf_bessel_j0(q*x); break;
			case 2: k = 2.0*M_PI*x*gsl_sf_bessel_J0(q*x); break;
			default: k = 2.0*cos(q*x);
			}
			s += w*guwelop_eta(x, param)*k;
		}
		gsl_integration_glfixed_table_free(t);
	}
	return s;
}
