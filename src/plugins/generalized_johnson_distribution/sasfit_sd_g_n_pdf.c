/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_sd_stats.h>
#include <sasfit_error_ff.h>

// define shortcuts for local parameters/variables
#define N	param->p[0]
#define L	param->p[1]
#define U	param->p[2]
#define XI	param->p[3]
#define LAMBDA	param->p[4]
#define DELTA	param->p[5]
#define GAMMA	param->p[6]

scalar sasfit_sd_g_n_pdf(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE PROBABILITY DISTRIBUTION FUNCTION
     */
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((x < 0.0), param, "x(%lg) < 0",x);
	SASFIT_CHECK_COND1((L < 0.0), param, "l(%lg) < 0",L); // modify condition to your needs
	SASFIT_CHECK_COND1((U < 0.0), param, "u(%lg) < 0",U); // modify condition to your needs

	// insert your code here

	if (x<=L || x>=U) return 0;
	return N/(DELTA*exp(gsl_pow_2(-(DELTA*GAMMA) + asinh((x - XI)/LAMBDA))/(2.*gsl_pow_2(DELTA)))*
     LAMBDA*sqrt(2*M_PI)*sqrt(1 + gsl_pow_2(x - XI)/gsl_pow_2(LAMBDA)));
}

scalar sasfit_sd_g_n_pdf_f(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE CUMMULITATIVE DISTRIBUTION FUNCTION
     */
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return N*(1 + gsl_sf_erf((-(DELTA*GAMMA) + asinh((x - XI)/LAMBDA))/(sqrt(2)*DELTA)))/2.;
}


typedef struct { double lb, ub, xi, lam, d, g, a; sasfit_sdst_tr G; } gjohnson_g_n_pdf_ctx;

static double gjohnson_g_n_pdf_w(double x, void *v) { gjohnson_g_n_pdf_ctx *c = (gjohnson_g_n_pdf_ctx *) v; return (asinh((x - c->xi) / c->lam) - c->d * c->g) / c->d; }
static double gjohnson_g_n_pdf_dw(double x, void *v) { gjohnson_g_n_pdf_ctx *c = (gjohnson_g_n_pdf_ctx *) v; return 1.0 / (c->d * hypot(x - c->xi, c->lam)); }
static double gjohnson_g_n_pdf_t(double w, void *v) { gjohnson_g_n_pdf_ctx *c = (gjohnson_g_n_pdf_ctx *) v; return c->xi + c->lam * sinh(c->d * (c->g + w)); }

scalar sasfit_sd_g_n_pdf_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h): quantile, quantile density,
     *   N p(x), N F(x), mode, mean, variance, median, Bowley skewness, Moors kurtosis of the distribution
     *   without the clipping to (l, u)
     */
    gjohnson_g_n_pdf_ctx c;
    sasfit_sdst_tr tr;
    sasfit_sdst_dist d;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	c.lb = L;
	c.ub = U;
	c.xi = XI;
	c.lam = LAMBDA;
	c.d = DELTA;
	c.g = GAMMA;
	c.a = asinh(DELTA * GAMMA);
	c.G.base = SASFIT_SDST_NORMAL;
	tr.base = SASFIT_SDST_NORMAL;
	tr.w = &gjohnson_g_n_pdf_w;
	tr.dw = &gjohnson_g_n_pdf_dw;
	tr.t = &gjohnson_g_n_pdf_t;
	tr.c = &c;
	sasfit_sdst_dist_tr(&d, &tr, GSL_NEGINF, GSL_POSINF, GSL_POSINF);
	/* closed forms (normal W: M(t) = exp(t^2/2)) */
	d.has_mean = d.has_var = 1;
	d.mean = c.xi + c.lam * sinh(c.d * c.g) * exp(0.5 * c.d * c.d);
	d.var = c.lam * c.lam * (0.5 * (cosh(2 * c.d * c.g) * exp(2 * c.d * c.d) - 1) - gsl_pow_2(sinh(c.d * c.g)) * exp(c.d * c.d));
	return sasfit_sdst_stat(&d, u, dist, N);
}

