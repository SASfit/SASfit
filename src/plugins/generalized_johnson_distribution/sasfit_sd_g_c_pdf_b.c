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

scalar sasfit_sd_g_c_pdf_b(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((x < 0.0), param, "x(%lg) < 0",x);
	SASFIT_CHECK_COND1((L < 0.0), param, "l(%lg) < 0",L); // modify condition to your needs
	SASFIT_CHECK_COND1((U < 0.0), param, "u(%lg) < 0",U); // modify condition to your needs

	// insert your code here

	if (x<=L || x>=U) return 0;
	return N*gsl_pow_2(1.0/sin((M_PI*(U - x))/(L - U)))/
   (DELTA*LAMBDA*(-L + U)*(1 + gsl_pow_2(DELTA*GAMMA +
          asinh((XI + 1./tan((M_PI*(U - x))/(L - U)))/LAMBDA))/gsl_pow_2(DELTA))*
     sqrt(1 + gsl_pow_2(XI + 1./tan((M_PI*(U - x))/(L - U)))/gsl_pow_2(LAMBDA)));
}

scalar sasfit_sd_g_c_pdf_b_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


typedef struct { double lb, ub, xi, lam, d, g, a; sasfit_sdst_tr G; } gjohnson_g_c_pdf_b_ctx;

static double gjohnson_g_c_pdf_b_w(double x, void *v)
{
	gjohnson_g_c_pdf_b_ctx *c = (gjohnson_g_c_pdf_b_ctx *) v;
	double y = sasfit_sdst__gppf(&c->G, (x - c->lb) / (c->ub - c->lb), 0);
	return c->g + asinh((c->xi - y) / c->lam) / c->d;
}
static double gjohnson_g_c_pdf_b_dw(double x, void *v)
{
	gjohnson_g_c_pdf_b_ctx *c = (gjohnson_g_c_pdf_b_ctx *) v;
	double y = sasfit_sdst__gppf(&c->G, (x - c->lb) / (c->ub - c->lb), 0);
	return -1.0 / (c->d * hypot(c->xi - y, c->lam) * (c->ub - c->lb) * sasfit_sdst__gpdf(&c->G, y));
}
static double gjohnson_g_c_pdf_b_t(double w, void *v)
{
	gjohnson_g_c_pdf_b_ctx *c = (gjohnson_g_c_pdf_b_ctx *) v;
	return c->lb + (c->ub - c->lb) * sasfit_sdst__gcdf(&c->G, c->xi - c->lam * sinh(c->d * (w - c->g)), 0);
}

scalar sasfit_sd_g_c_pdf_b_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h): quantile, quantile density,
     *   N p(x), N F(x), mode, mean, variance, median, Bowley skewness, Moors kurtosis of the distribution
     *   without the clipping to (l, u)
     */
    gjohnson_g_c_pdf_b_ctx c;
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
	c.G.base = SASFIT_SDST_CAUCHY;
	tr.base = SASFIT_SDST_CAUCHY;
	tr.w = &gjohnson_g_c_pdf_b_w;
	tr.dw = &gjohnson_g_c_pdf_b_dw;
	tr.t = &gjohnson_g_c_pdf_b_t;
	tr.c = &c;
	sasfit_sdst_dist_tr(&d, &tr, L, U, GSL_POSINF);
	return sasfit_sdst_stat(&d, u, dist, N);
}

