/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

// define shortcuts for local parameters/variables
#define N	param->p[0]
#define L	param->p[1]
#define U	param->p[2]
#define XI	param->p[3]
#define LAMBDA	param->p[4]
#define DELTA	param->p[5]
#define GAMMA	param->p[6]

scalar sasfit_sd_g_l_pdf_s(scalar x, sasfit_param * param)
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
	// density of the logistic base (was the Cauchy one, swapped with sd_g_c_pdf_s; the CDF was right) (2026-11-24)
	return -N*(cosh(asinh(DELTA*GAMMA) - asinh(log((-L + x)/XI)/LAMBDA))*
      gsl_pow_2(1.0/cosh(sinh(asinh(DELTA*GAMMA) - asinh(log((-L + x)/XI)/LAMBDA))/(2.*DELTA))))
    /(4.*DELTA*LAMBDA*(L - x)*sqrt(1 + gsl_pow_2(log((-L + x)/XI))/gsl_pow_2(LAMBDA)));
}

scalar sasfit_sd_g_l_pdf_s_f(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE CUMMULITATIVE DISTRIBUTION FUNCTION
     */
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return N/(exp(sinh(asinh(DELTA*GAMMA) - asinh(log((-L + x)/XI)/LAMBDA))/DELTA)*
     (1 + exp(-sinh(asinh(DELTA*GAMMA) - asinh(log((-L + x)/XI)/LAMBDA))/DELTA)));
}


typedef struct { double lb, ub, xi, lam, d, g, a; sasfit_sdst_tr G; } gjohnson_g_l_pdf_s_ctx;

static double gjohnson_g_l_pdf_s_w(double x, void *v)
{
	gjohnson_g_l_pdf_s_ctx *c = (gjohnson_g_l_pdf_s_ctx *) v;
	double ell = log((x - c->lb) / c->xi) / c->lam;
	return -sinh(c->a - asinh(ell)) / c->d;
}
static double gjohnson_g_l_pdf_s_dw(double x, void *v)
{
	gjohnson_g_l_pdf_s_ctx *c = (gjohnson_g_l_pdf_s_ctx *) v;
	double ell = log((x - c->lb) / c->xi) / c->lam;
	return cosh(c->a - asinh(ell)) / (c->d * c->lam * (x - c->lb) * sqrt(1 + ell * ell));
}
static double gjohnson_g_l_pdf_s_t(double w, void *v)
{
	gjohnson_g_l_pdf_s_ctx *c = (gjohnson_g_l_pdf_s_ctx *) v;
	return c->lb + c->xi * exp(c->lam * sinh(c->a + asinh(c->d * w)));
}

scalar sasfit_sd_g_l_pdf_s_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h): quantile, quantile density,
     *   N p(x), N F(x), mode, mean, variance, median, Bowley skewness, Moors kurtosis of the distribution
     *   without the clipping to (l, u)
     */
    gjohnson_g_l_pdf_s_ctx c;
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
	c.G.base = SASFIT_SDST_LOGISTIC;
	tr.base = SASFIT_SDST_LOGISTIC;
	tr.w = &gjohnson_g_l_pdf_s_w;
	tr.dw = &gjohnson_g_l_pdf_s_dw;
	tr.t = &gjohnson_g_l_pdf_s_t;
	tr.c = &c;
	sasfit_sdst_dist_tr(&d, &tr, L, GSL_POSINF, 1.0 / (c.lam * c.d * (c.d * c.g + sqrt(1.0 + c.d * c.d * c.g * c.g))));
	return sasfit_sdst_stat(&d, u, dist, N);
}

