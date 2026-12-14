/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

// define shortcuts for local parameters/variables
#define N	param->p[0]
#define L	GSL_MIN(param->p[1],param->p[2])
#define U	GSL_MAX(param->p[1],param->p[2])
#define XI	param->p[3]
#define LAMBDA	fabs(param->p[4])
#define DELTA	1
#define GAMMA	param->p[6]

scalar mean_sd_johnson_sn(scalar x, sasfit_param * param) {
    return (-(GAMMA*LAMBDA) + DELTA*XI)/DELTA;
}

scalar median_sd_johnson_sn(scalar x, sasfit_param * param) {
    return -((GAMMA*LAMBDA)/DELTA) + XI;
}

scalar variance_sd_johnson_sn(scalar x, sasfit_param * param) {
    return gsl_pow_int(LAMBDA,2)/gsl_pow_int(DELTA,2);
}

scalar kurtosis_sd_johnson_sn(scalar x, sasfit_param * param) {
    return 3;
}

scalar skewness_sd_johnson_sn(scalar x, sasfit_param * param) {
    return 0;
}

scalar sasfit_sd_johnson_sn(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE PROBABILITY DISTRIBUTION FUNCTION
     */
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((L < 0.0), param, "l(%lg) < 0",L); // modify condition to your needs
	SASFIT_CHECK_COND1((U < 0.0), param, "u(%lg) < 0",U); // modify condition to your needs
	SASFIT_CHECK_COND1((LAMBDA == 0.0), param, "lambda(%lg) == 0",LAMBDA); // modify condition to your needs
	SASFIT_CHECK_COND1((DELTA == 0.0), param, "delta(%lg) == 0",DELTA); // modify condition to your needs

	// insert your code here

	if (x<=L || x>=U) return 0;
	return N*exp(-0.5*gsl_pow_2(GAMMA+DELTA*(x-XI)/(LAMBDA)))*DELTA/(LAMBDA*sqrt(2*M_PI));
}

scalar sasfit_sd_johnson_sn_f(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE CUMMULITATIVE DISTRIBUTION FUNCTION
     */
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return N*0.5*gsl_sf_erfc(-(GAMMA+DELTA*(x-XI)/(LAMBDA))/sqrt(2));
}


typedef struct { double xi, lam, d, g; } johnson_sn_ctx;
static double johnson_sn_w(double x, void *v) { johnson_sn_ctx *c = (johnson_sn_ctx *) v; return c->g + (x - c->xi) / c->lam; }
static double johnson_sn_dw(double x, void *v) { johnson_sn_ctx *c = (johnson_sn_ctx *) v; return 1.0 / c->lam; }
static double johnson_sn_t(double w, void *v) { johnson_sn_ctx *c = (johnson_sn_ctx *) v; return c->xi + c->lam * (w - c->g); }

scalar sasfit_sd_johnson_sn_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h): quantile, quantile density,
     *   N p(x), N F(x), mode, mean, variance, median, Bowley skewness, Moors kurtosis of the unclipped
     *   distribution. Before 2026-12-12 this returned the quantile divided by N for every dist
     *   (and the S_U/S_N/S_L quantiles were wrong).
     */
    johnson_sn_ctx c;
    sasfit_sdst_tr tr;
    sasfit_sdst_dist d;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	c.xi = XI;
	c.lam = LAMBDA;
	c.d = 1.0;
	c.g = GAMMA;
	tr.base = SASFIT_SDST_NORMAL;
	tr.w = &johnson_sn_w;
	tr.dw = &johnson_sn_dw;
	tr.t = &johnson_sn_t;
	tr.c = &c;
	sasfit_sdst_dist_tr(&d, &tr, GSL_NEGINF, GSL_POSINF, GSL_POSINF);
	d.has_mean = d.has_var = 1;   /* closed forms */
	d.mean = c.xi - c.lam * c.g;
	d.var = c.lam * c.lam;
	return sasfit_sdst_stat(&d, u, dist, N);
}

