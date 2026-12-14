/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

// define shortcuts for local parameters/variables

scalar sasfit_sd_u_e_gl__(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((N < 0.0), param, "N(%lg) < 0",N); // modify condition to your needs
	SASFIT_CHECK_COND1((LAMBDA3 <= 0.0), param, "lambda3(%lg) <= 0",LAMBDA3); // modify condition to your needs
	SASFIT_CHECK_COND1((LAMBDA4 <= 0.0), param, "lambda4(%lg) <= 0",LAMBDA4); // modify condition to your needs

	// insert your code here
	if (x<0) return 0;
	return N*0.5*THETA*exp(-THETA*x)*(LAMBDA3*pow(1-exp(-THETA*x),LAMBDA3-1)+LAMBDA4*pow(exp(-THETA*x),LAMBDA4-1));
}

scalar sasfit_sd_u_e_gl___f(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	if (x<0) return 0;
	return N*0.5*(1+pow(1-exp(-THETA*x),LAMBDA3)-pow(exp(-THETA*x),LAMBDA4));
}


/* the distribution of sasfit_sd_u_e_gl__ / _f with N = 1 (statistics of _v, 2026-12-12) */
static double u_e_gl___pdf1(double x, void *v) { double r = sasfit_sd_u_e_gl__(x, (sasfit_param *) v); return gsl_finite(r) ? r : 0.0; }
static double u_e_gl___cdf1(double x, void *v) { return sasfit_sd_u_e_gl___f(x, (sasfit_param *) v); }

scalar sasfit_sd_u_e_gl___v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h): quantile (root of F), quantile
     *   density, N p(x), N F(x), mode, mean, variance, median, Bowley skewness, Moors kurtosis.
     *   Before 2026-12-12 this function returned 0.
     */
    sasfit_param par;
    sasfit_sdst_dist d;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	par = *param;
	par.p[0] = 1.0;
	sasfit_sdst_dist_init(&d, &par);
	d.pdf = &u_e_gl___pdf1;
	d.cdf = &u_e_gl___cdf1;
	d.native = DISTRIBUTION_QUANTILE;
	d.mode_from_q = 1;
	d.lo = 0.0;
	d.hi = GSL_POSINF;
	return sasfit_sdst_stat(&d, u, dist, param->p[0]);
}

