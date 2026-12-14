/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

// define shortcuts for local parameters/variables
#define N_1	param->p[0]
#define S_1	fabs(param->p[1])
#define P_1	param->p[2]
#define MU_1	param->p[3]
#define N_2	param->p[4]
#define S_2	fabs(param->p[5])
#define P_2	param->p[6]
#define MU_2	param->p[7]
#define X0	param->p[8]

/* port_reference only: the shim's sasfit_sd_LogNorm ignores the exponent p; this is the SASfit one
   (src/sasfit_sd/sasfit_sd_LogNorm.c) */
static scalar bilognorm_LogNorm(scalar x, sasfit_param * param)
{
	scalar c;
	if (x <= 0.0) return 0.0;
	c = 1.0/sqrt(M_PI*2.0)/fabs(param->p[1])/pow(param->p[3],1.0-param->p[2]) / exp(0.5*pow(param->p[1]*(1.0-param->p[2]),2.0));
	return param->p[0]*c* pow(x,-param->p[2]) * exp(-0.5*pow(log(x/param->p[3])/param->p[1],2.0));
}
#define sasfit_sd_LogNorm bilognorm_LogNorm
scalar sasfit_sd_bilognorm(scalar x, sasfit_param * param)
{
	scalar LNf;
	sasfit_param subParam;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((S_1 == 0.0), param, "s_1(%lg) == 0",S_1); // modify condition to your needs
	SASFIT_CHECK_COND1((S_2 == 0.0), param, "s_2(%lg) == 0",S_2); // modify condition to your needs

	// insert your code here
    if (x<=X0) return 0;

    sasfit_init_param( &subParam );
	subParam.p[0] = N_2;
	subParam.p[1] = S_2;
	subParam.p[2] = P_2;
	subParam.p[3] = MU_2;

	SASFIT_CHECK_SUB_ERR(param, subParam);
	LNf = sasfit_sd_LogNorm(x-X0, &subParam)+ sasfit_sd_LogNorm(x-X0, param);
	return LNf;
}

scalar sasfit_sd_bilognorm_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


/* mixture N_1 LogNorm_1(x - x0) + N_2 LogNorm_2(x - x0), normalised (statistics of the _v function, 2026-12-12) */
typedef struct { double w[2], scale[2], s[2], x0; } biln_ctx;
static double biln_c_pdf(int i, double y, const biln_ctx *c)
{
	if (y <= 0) return 0.0;
	return exp(-0.5 * gsl_pow_2(log(y / c->scale[i]) / c->s[i])) / (sqrt(2 * M_PI) * c->s[i] * y);
}
static double biln_c_cdf(int i, double y, const biln_ctx *c)
{
	if (y <= 0) return 0.0;
	return gsl_cdf_ugaussian_P(log(y / c->scale[i]) / c->s[i]);
}
static double biln_pdf(double x, void *v)
{
	biln_ctx *c = (biln_ctx *) v;
	return c->w[0] * biln_c_pdf(0, x - c->x0, c) + c->w[1] * biln_c_pdf(1, x - c->x0, c);
}
static double biln_cdf(double x, void *v)
{
	biln_ctx *c = (biln_ctx *) v;
	return c->w[0] * biln_c_cdf(0, x - c->x0, c) + c->w[1] * biln_c_cdf(1, x - c->x0, c);
}
typedef struct { biln_ctx *c; double y; } biln_aux;
static double biln_Fy(double t, void *v)
{
	biln_aux *a = (biln_aux *) v;
	return biln_cdf(a->c->x0 + t, a->c) - a->y;
}
static double biln_Q(double y, void *v)
{
	biln_ctx *c = (biln_ctx *) v;
	biln_aux a;
	double q0 = c->scale[0] * exp(c->s[0] * gsl_cdf_ugaussian_Pinv(y));
	double q1 = c->scale[1] * exp(c->s[1] * gsl_cdf_ugaussian_Pinv(y));
	double lo = GSL_MIN(q0, q1), hi = GSL_MAX(q0, q1);
	if (lo == hi) return c->x0 + lo;
	a.c = c;
	a.y = y;
	return c->x0 + sasfit_sdst_zeroin(&biln_Fy, &a, lo, hi, biln_Fy(lo, &a), biln_Fy(hi, &a), 1e-300, 1e-15);
}
static double biln_moment(int k, void *v)
{
	/* E[(x0 + Y)^k] = sum_i w_i sum_j binom(k,j) x0^(k-j) E[Y_i^j], E[Y_i^j] = scale_i^j exp(j^2 s_i^2/2) */
	biln_ctx *c = (biln_ctx *) v;
	double tot = 0.0, b;
	int i, j;
	for (i = 0; i < 2; i++) {
		b = 1.0;
		for (j = 0; j <= k; j++) {
			tot += c->w[i] * b * gsl_pow_int(c->x0, k - j) * gsl_pow_int(c->scale[i], j) * exp(0.5 * j * j * c->s[i] * c->s[i]);
			b = b * (k - j) / (j + 1);
		}
	}
	return tot;
}

scalar sasfit_sd_bilognorm_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h) of the normalised mixture of the
     *   two LogNorm distributions (shifted by x0); PROBABILITY and CUMULATIVE are (N_1 + N_2) p(x), (N_1 + N_2) F(x).
     *   Before 2026-12-12 this function returned 0.
     */
    biln_ctx c;
    sasfit_sdst_dist d;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	c.w[0] = N_1 / (N_1 + N_2);
	c.w[1] = N_2 / (N_1 + N_2);
	c.s[0] = S_1;
	c.s[1] = S_2;
	c.scale[0] = MU_1 * exp((1 - P_1) * S_1 * S_1);
	c.scale[1] = MU_2 * exp((1 - P_2) * S_2 * S_2);
	c.x0 = X0;
	sasfit_sdst_dist_init(&d, &c);
	d.pdf = &biln_pdf;
	d.cdf = &biln_cdf;
	d.quant = &biln_Q;
	d.moment = &biln_moment;
	d.lo = X0;
	return sasfit_sdst_stat(&d, u, dist, N_1 + N_2);
}

