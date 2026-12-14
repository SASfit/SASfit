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

scalar sasfit_sd_g_l_pdf(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE PROBABILITY DISTRIBUTION FUNCTION
     */
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((x< 0.0), param, "x(%lg) < 0",x);
	SASFIT_CHECK_COND1((L < 0.0), param, "l(%lg) < 0",L); // modify condition to your needs
	SASFIT_CHECK_COND1((U < 0.0), param, "u(%lg) < 0",U); // modify condition to your needs

	// insert your code here
	if (x<=L || x>=U) return 0;
	return N*gsl_pow_2(1.0/cosh((GAMMA - asinh((x - XI)/LAMBDA)/DELTA)/2.))/
   (4.*DELTA*LAMBDA*sqrt(1 + gsl_pow_2(x - XI)/gsl_pow_2(LAMBDA)));
}

scalar sasfit_sd_g_l_pdf_f(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE CUMMULITATIVE DISTRIBUTION FUNCTION
     */
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return N*exp((-(DELTA*GAMMA) + asinh((x - XI)/LAMBDA))/DELTA)/
   (1 + exp((-(DELTA*GAMMA) + asinh((x - XI)/LAMBDA))/DELTA));
}


typedef struct { double lb, ub, xi, lam, d, g, a; sasfit_sdst_tr G; } gjohnson_g_l_pdf_ctx;

static double gjohnson_g_l_pdf_w(double x, void *v) { gjohnson_g_l_pdf_ctx *c = (gjohnson_g_l_pdf_ctx *) v; return (asinh((x - c->xi) / c->lam) - c->d * c->g) / c->d; }
static double gjohnson_g_l_pdf_dw(double x, void *v) { gjohnson_g_l_pdf_ctx *c = (gjohnson_g_l_pdf_ctx *) v; return 1.0 / (c->d * hypot(x - c->xi, c->lam)); }
static double gjohnson_g_l_pdf_t(double w, void *v) { gjohnson_g_l_pdf_ctx *c = (gjohnson_g_l_pdf_ctx *) v; return c->xi + c->lam * sinh(c->d * (c->g + w)); }

scalar sasfit_sd_g_l_pdf_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h): quantile, quantile density,
     *   N p(x), N F(x), mode, mean, variance, median, Bowley skewness, Moors kurtosis of the distribution
     *   without the clipping to (l, u)
     */
    gjohnson_g_l_pdf_ctx c;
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
	tr.w = &gjohnson_g_l_pdf_w;
	tr.dw = &gjohnson_g_l_pdf_dw;
	tr.t = &gjohnson_g_l_pdf_t;
	tr.c = &c;
	sasfit_sdst_dist_tr(&d, &tr, GSL_NEGINF, GSL_POSINF, 1.0 / c.d);
	/* closed forms (logistic W: M(t) = pi t/sin(pi t), |t| < 1); the quadrature converges badly for delta -> 1 */
	if (fabs(c.d) < 1) {
		d.has_mean = 1;
		d.mean = c.xi + c.lam * sinh(c.d * c.g) * M_PI * c.d / sin(M_PI * c.d);
	}
	if (fabs(c.d) < 0.5) {
		d.has_var = 1;
		d.var = c.lam * c.lam * (0.5 * (cosh(2 * c.d * c.g) * 2 * M_PI * c.d / sin(2 * M_PI * c.d) - 1)
		        - gsl_pow_2(sinh(c.d * c.g) * M_PI * c.d / sin(M_PI * c.d)));
	}
	return sasfit_sdst_stat(&d, u, dist, N);
}

