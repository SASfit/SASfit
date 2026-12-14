/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

// define shortcuts for local parameters/variables
#define N	param->p[0]
#define XI	param->p[3]
#define LAMBDA	fabs(param->p[4])
#define DELTA	fabs(param->p[5])
#define GAMMA	param->p[6]

scalar median_sd_johnson_sb(scalar x, sasfit_param * param) {
    return LAMBDA/(1 + exp(GAMMA/DELTA)) + XI;
}

scalar sasfit_sd_johnson_sb(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE PROBABILITY DISTRIBUTION FUNCTION
     */
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((XI < 0.0), param, "xi(%lg) < 0",XI); // modify condition to your needs
	SASFIT_CHECK_COND1((LAMBDA <= 0.0), param, "lambda(%lg) <= 0",LAMBDA); // modify condition to your needs

	// insert your code here

	if (x<=XI) return 0;
	if (x>=LAMBDA+XI) return 0;
	return N*(DELTA*LAMBDA*exp(-gsl_pow_int(GAMMA + DELTA*log((x - XI)/(LAMBDA - x + XI)),2)/2.))/(sqrt(2*M_PI)*(x - XI)*(LAMBDA - x + XI));
}

scalar sasfit_sd_johnson_sb_f(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE CUMMULITATIVE DISTRIBUTION FUNCTION
     */
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	// N F(x) like the other Johnson CDFs, and F = 1 above xi+lambda (was 0) (2026-11-24)
	if (x>=LAMBDA+XI) return N;
	if (XI<x && x< LAMBDA/2+XI) {
            return N*gsl_sf_erfc((-GAMMA + DELTA*log(-1 + LAMBDA/(x - XI)))/sqrt(2))/2.;
	}
	if (LAMBDA/2+XI<=x && x< LAMBDA+XI) {
            return N*(1 + gsl_sf_erf((GAMMA + DELTA*log(-1 + LAMBDA/(LAMBDA - x + XI)))/sqrt(2)))/2.;
	}
    return 0.0;
}


typedef struct { double xi, lam, d, g; } johnson_sb_ctx;
static double johnson_sb_w(double x, void *v) { johnson_sb_ctx *c = (johnson_sb_ctx *) v; return c->g + c->d * log((x - c->xi) / (c->xi + c->lam - x)); }
static double johnson_sb_dw(double x, void *v) { johnson_sb_ctx *c = (johnson_sb_ctx *) v; return c->d * c->lam / ((x - c->xi) * (c->xi + c->lam - x)); }
static double johnson_sb_t(double w, void *v) { johnson_sb_ctx *c = (johnson_sb_ctx *) v; return c->xi + c->lam / (1.0 + exp(-(w - c->g) / c->d)); }

scalar sasfit_sd_johnson_sb_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h): quantile, quantile density,
     *   N p(x), N F(x), mode, mean, variance, median, Bowley skewness, Moors kurtosis of the unclipped
     *   distribution. Before 2026-12-12 this returned the quantile divided by N for every dist
     *   (and the S_U/S_N/S_L quantiles were wrong).
     */
    johnson_sb_ctx c;
    sasfit_sdst_tr tr;
    sasfit_sdst_dist d;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	c.xi = XI;
	c.lam = LAMBDA;
	c.d = fabs(param->p[5]);
	c.g = GAMMA;
	tr.base = SASFIT_SDST_NORMAL;
	tr.w = &johnson_sb_w;
	tr.dw = &johnson_sb_dw;
	tr.t = &johnson_sb_t;
	tr.c = &c;
	sasfit_sdst_dist_tr(&d, &tr, XI, XI + LAMBDA, GSL_POSINF);
	return sasfit_sdst_stat(&d, u, dist, N);
}

