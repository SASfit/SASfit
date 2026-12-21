/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>
#include <math.h>

// define shortcuts for local parameters/variables
// 2026-12-19: the unused parameters bl, bu and alpha (p[1] ... p[3]) were removed; the McDonald-Xu GB(a, b, c, p, q)
// has five parameters (plus the amplitude N here), its support follows from a, b, c
#define N	param->p[0]
#define A	param->p[1]
#define B	fabs(param->p[2])
#define C	(1.0/(1.0+exp(-param->p[3])))
#define P	fabs(param->p[4])
#define Q	fabs(param->p[5])
// reference: https://doi.org/10.1016/0304-4076(94)01612-4

scalar sasfit_sd_gb(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE PROBABILITY DISTRIBUTION FUNCTION
     */
    gsl_sf_result Bpq;
    int ierr;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((x < 0.0), param, "x(%lg) < 0",x);
	SASFIT_CHECK_COND1((A == 0.0), param, "a(%lg) == 0",A); // modify condition to your needs
	SASFIT_CHECK_COND1((B == 0.0), param, "b(%lg) == 0",B); // modify condition to your needs
	SASFIT_CHECK_COND1((P == 0.0), param, "p(%lg) == 0",P); // modify condition to your needs
	SASFIT_CHECK_COND1((Q == 0.0), param, "q(%lg) == 0",Q); // modify condition to your needs

	// insert your code here
	if (x<=0) return 0.0;
	// if (pow(x,A)>= pow(B,A)/(1-C)) {
    if ((1.-(1.-C)*pow(x/B,A)) < 0.0) {
        sasfit_out("radius too large: %lg, %lg, %lg\n",x, pow(x,A),pow(B,A)/(1-C));
            return 0.0;
	}
	gsl_set_error_handler_off();
	ierr = gsl_sf_beta_e(P,Q,&Bpq);
	if (ierr) {
        sasfit_err("%s B(%lg,%lg)+-%lg\n", gsl_strerror (ierr),P,Q,Bpq.err);
        return 0;
	}
	return N*fabs(A)*pow(x,A*P-1)*pow(1.-(1.-C)*pow(x/B,A),Q-1)/(pow(B,A*P)*Bpq.val*pow(1+C*pow(x/B,A),P+Q));
}

scalar sasfit_sd_gb_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


typedef struct { double a, b, c; } gb_ctx;
static double gb_w(double x, void *v) { gb_ctx *c = (gb_ctx *) v; double t = pow(x / c->b, c->a); return t / (1 + c->c * t); }
static double gb_dw(double x, void *v) { gb_ctx *c = (gb_ctx *) v; double t = pow(x / c->b, c->a); return c->a * t / (x * gsl_pow_2(1 + c->c * t)); }
static double gb_t(double y, void *v) { gb_ctx *c = (gb_ctx *) v; return c->b * pow(y / (1 - c->c * y), 1.0 / c->a); }

scalar sasfit_sd_gb_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h): quantile, quantile density,
     *   N p(x), N F(x), mode, mean, variance, median, Bowley skewness, Moors kurtosis.
     *   McDonald-Xu GB: Y = t/(1+c t) ~ Beta(p, q), t = (x/b)^a; support (0, b (1-c)^(-1/a)) for a > 0,
     *   (b (1-c)^(-1/a), inf) for a < 0 (before 2026-12-12 a template returning 0).
     */
    gb_ctx c;
    sasfit_sdst_tr tr;
    sasfit_sdst_dist d;
    double xe;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	c.a = A;
	c.b = B;
	c.c = C;
	xe = B * pow(1 - C, -1.0 / A);
	tr.base = SASFIT_SDST_BETA;
	tr.a = P;
	tr.b = Q;
	tr.w = &gb_w;
	tr.dw = &gb_dw;
	tr.t = &gb_t;
	tr.c = &c;
	sasfit_sdst_dist_tr(&d, &tr, A > 0 ? 0.0 : xe, A > 0 ? xe : GSL_POSINF, A > 0 ? GSL_POSINF : fabs(A) * P);
	return sasfit_sdst_stat(&d, u, dist, N);
}

