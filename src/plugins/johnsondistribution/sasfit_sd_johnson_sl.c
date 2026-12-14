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
#define DELTA	param->p[5]
#define GAMMA	param->p[6]

scalar mean_sd_johnson_sl(scalar x, sasfit_param * param) {
    return exp((1 - 2*DELTA*GAMMA)/(2.*gsl_pow_int(DELTA,2)))*LAMBDA + XI;
}

scalar median_sd_johnson_sl(scalar x, sasfit_param * param) {
    return LAMBDA/exp(GAMMA/DELTA) + XI;
}

scalar variance_sd_johnson_sl(scalar x, sasfit_param * param) {
    return exp((1 - 2*DELTA*GAMMA)/gsl_pow_int(DELTA,2))*(-1 + exp(1/gsl_pow_int(DELTA,2)))*
   gsl_pow_int(LAMBDA,2);
}

scalar kurtosis_sd_johnson_sl(scalar x, sasfit_param * param) {
    return -3 + exp(2/gsl_pow_int(DELTA,2))*(3 +
      exp(1/gsl_pow_int(DELTA,2))*(2 + exp(1/gsl_pow_int(DELTA,2))));
}

scalar skewness_sd_johnson_sl(scalar x, sasfit_param * param) {
    return sqrt(-1 + exp(1/gsl_pow_int(DELTA,2)))*(2 + exp(1/gsl_pow_int(DELTA,2)));
}


scalar sasfit_sd_johnson_sl(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE PROBABILITY DISTRIBUTION FUNCTION
     */
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((x < 0.0), param, "x(%lg) < 0",x);
	SASFIT_CHECK_COND1((N < 0.0), param, "N(%lg) < 0",N); // modify condition to your needs
	SASFIT_CHECK_COND1((L < 0.0), param, "l(%lg) < 0",L); // modify condition to your needs
	SASFIT_CHECK_COND1((U < 0.0), param, "u(%lg) < 0",U); // modify condition to your needs
	SASFIT_CHECK_COND1((LAMBDA == 0.0), param, "lambda(%lg) == 0",LAMBDA); // modify condition to your needs

	// insert your code here

	if (x<=L || x>=U) return 0;
	if (x<=XI) return 0.0;
	return N*exp(-0.5*gsl_pow_2(GAMMA+log((x-XI)/LAMBDA)/DELTA))/(DELTA*sqrt(2*M_PI)*(x-XI));
}

scalar sasfit_sd_johnson_sl_f(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE CUMMULITATIVE DISTRIBUTION FUNCTION
     */
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	if (x<=XI) return 0.0;
	if (x<=LAMBDA+XI) return N*0.5*gsl_sf_erfc(-((GAMMA + log((x - XI)/LAMBDA)/DELTA)/sqrt(2)));
	return N*0.5*(1 + gsl_sf_erf((GAMMA + log((x - XI)/LAMBDA)/DELTA)/sqrt(2)));
}


typedef struct { double xi, lam, d, g; } johnson_sl_ctx;
static double johnson_sl_w(double x, void *v) { johnson_sl_ctx *c = (johnson_sl_ctx *) v; return c->g + log((x - c->xi) / c->lam) / c->d; }
static double johnson_sl_dw(double x, void *v) { johnson_sl_ctx *c = (johnson_sl_ctx *) v; return 1.0 / (c->d * (x - c->xi)); }
static double johnson_sl_t(double w, void *v) { johnson_sl_ctx *c = (johnson_sl_ctx *) v; return c->xi + c->lam * exp(c->d * (w - c->g)); }

scalar sasfit_sd_johnson_sl_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h): quantile, quantile density,
     *   N p(x), N F(x), mode, mean, variance, median, Bowley skewness, Moors kurtosis of the unclipped
     *   distribution. Before 2026-12-12 this returned the quantile divided by N for every dist
     *   (and the S_U/S_N/S_L quantiles were wrong).
     */
    johnson_sl_ctx c;
    sasfit_sdst_tr tr;
    sasfit_sdst_dist d;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	c.xi = XI;
	c.lam = LAMBDA;
	c.d = param->p[5];
	c.g = GAMMA;
	tr.base = SASFIT_SDST_NORMAL;
	tr.w = &johnson_sl_w;
	tr.dw = &johnson_sl_dw;
	tr.t = &johnson_sl_t;
	tr.c = &c;
	sasfit_sdst_dist_tr(&d, &tr, XI, GSL_POSINF, GSL_POSINF);
	d.has_mean = d.has_var = 1;   /* closed forms */
	d.mean = c.xi + c.lam * exp(-c.d * c.g + 0.5 * c.d * c.d);
	d.var = c.lam * c.lam * exp(-2.0 * c.d * c.g + c.d * c.d) * expm1(c.d * c.d);
	return sasfit_sdst_stat(&d, u, dist, N);
}

