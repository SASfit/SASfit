/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

// define shortcuts for local parameters/variables
#define N	param->p[0]
#define A	param->p[1]
#define B	fabs(param->p[2])
#define K	param->p[3]
#define P	fabs(param->p[4])
#define Q	fabs(param->p[5])

scalar sasfit_sd_wgb1(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE PROBABILITY DISTRIBUTION FUNCTION
     */
    int ierr;
    gsl_sf_result Bpq;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((B == 0.0), param, "b(%lg) == 0",B); // modify condition to your needs
	SASFIT_CHECK_COND1((P+K/A <= 0.0), param, "ap+k<=0, k(%lg)",K); // modify condition to your needs
	SASFIT_CHECK_COND1((P == 0.0), param, "p(%lg) == 0",P); // modify condition to your needs
	SASFIT_CHECK_COND1((Q == 0.0), param, "q(%lg) == 0",Q); // modify condition to your needs

	// insert your code here
	if (x<=0) return 0.0;
	if (x>=B) return 0.0;
	gsl_set_error_handler_off();
	ierr = gsl_sf_beta_e(P+K/A,Q,&Bpq);
	if (ierr) {
        sasfit_err("%s B(%lf,%lf)+-%lf\n", gsl_strerror (ierr),P,Q,Bpq.err);
        return 0;
	}
	return N*fabs(A)*pow(x,A*P+K-1)*pow(1-pow(x/B,A),Q-1)/(pow(B,A*P+K)*Bpq.val);
}

scalar sasfit_sd_wgb1_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


typedef struct { double a, b, c; } wgb1_ctx;
static double wgb1_w(double x, void *v) { wgb1_ctx *c = (wgb1_ctx *) v; return pow(x / c->b, c->a); }
static double wgb1_dw(double x, void *v) { wgb1_ctx *c = (wgb1_ctx *) v; return c->a * pow(x / c->b, c->a) / x; }
static double wgb1_t(double w, void *v) { wgb1_ctx *c = (wgb1_ctx *) v; return c->b * pow(w, 1.0 / c->a); }
/* E[X^k] = b^k B(p'+k/a, q'-k/a)/B(p', q') (BetaPrime) or b^k B(p'+k/a, q)/B(p', q) (Beta) */
static double wgb1_moment(int k, void *v)
{
	sasfit_sdst_tr *tr = (sasfit_sdst_tr *) v;
	wgb1_ctx *c = (wgb1_ctx *) tr->c;
	double qk = (tr->base == SASFIT_SDST_BETAPRIME) ? tr->b - k / c->a : tr->b;
	return pow(c->b, k) * exp(gsl_sf_lnbeta(tr->a + k / c->a, qk) - gsl_sf_lnbeta(tr->a, tr->b));
}

scalar sasfit_sd_wgb1_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h): quantile, quantile density,
     *   N p(x), N F(x), mode, mean, variance, median, Bowley skewness, Moors kurtosis.
     *   (x/b)^a ~ Beta(p+k/a, q) on 0 < x < b (before 2026-12-12 a template returning 0).
     */
    wgb1_ctx c;
    sasfit_sdst_tr tr;
    sasfit_sdst_dist d;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	c.a = A;
	c.b = B;
	tr.base = SASFIT_SDST_BETA;
	tr.a = P + K / A;
	tr.b = Q;
	tr.w = &wgb1_w;
	tr.dw = &wgb1_dw;
	tr.t = &wgb1_t;
	tr.c = &c;
	sasfit_sdst_dist_tr(&d, &tr, 0.0, B, GSL_POSINF);
	d.moment = &wgb1_moment;   /* closed form */
	return sasfit_sdst_stat(&d, u, dist, N);
}

