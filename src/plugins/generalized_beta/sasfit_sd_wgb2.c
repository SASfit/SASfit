/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

// define shortcuts for local parameters/variables
#define N	param->p[0]
#define A	fabs(param->p[1])
#define B	fabs(param->p[2])
#define K	param->p[3]
#define P	fabs(param->p[4])
#define Q	fabs(param->p[5])

scalar sasfit_sd_wgb2_mode(sasfit_param * param)
{
    return B*pow((A*P+K-1)/(A*Q-K+1),1/A);
}
scalar sasfit_sd_wgb2_mean(sasfit_param * param)
{
    gsl_sf_result Bpq1,Bpq2;
	gsl_set_error_handler_off();
	gsl_sf_beta_e(P+(K+1)/A,Q-(K+1)/A,&Bpq1);
	gsl_sf_beta_e(P+K/A,Q-K/A,&Bpq2);
    return B*Bpq1.val/Bpq2.val;
}

scalar sasfit_sd_wgb2_variance(sasfit_param * param)
{
    gsl_sf_result Bpq1,Bpq2;
	gsl_set_error_handler_off();
	gsl_sf_beta_e(P+(K+2)/A,Q-(K+2)/A,&Bpq1);
	gsl_sf_beta_e(P+K/A,Q-K/A,&Bpq2);
    return B*B*Bpq1.val/Bpq2.val
             - gsl_pow_2(sasfit_sd_wgb2_mean(param));
}

scalar sasfit_sd_wgb2(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE PROBABILITY DISTRIBUTION FUNCTION
     */
    gsl_sf_result Bpq;
    int ierr;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((A == 0.0), param, "a(%lg) == 0",A); // modify condition to your needs
	SASFIT_CHECK_COND1((B == 0.0), param, "b(%lg) == 0",B); // modify condition to your needs
	SASFIT_CHECK_COND1((K <= -A*P), param, "k <= -ap(%lg)",-A*P); // modify condition to your needs
	SASFIT_CHECK_COND1((K >= A*Q), param, "k >= aq(%lg)",A*Q); // modify condition to your needs
	SASFIT_CHECK_COND1((P == 0.0), param, "p(%lg) == 0",P); // modify condition to your needs
	SASFIT_CHECK_COND1((Q == 0.0), param, "q(%lg) == 0",Q); // modify condition to your needs

	// insert your code here
	if (x<=0) return 0.0;
	gsl_set_error_handler_off();
	ierr = gsl_sf_beta_e(P+K/A,Q-K/A,&Bpq);
	if (ierr) {
        sasfit_err("%s B(%lf,%lf)+-%lf\n", gsl_strerror (ierr),P,Q,Bpq.err);
        return 0;
	}
	return N*fabs(A)*pow(x,A*P+K-1)/(pow(B,A*P+K)*Bpq.val*pow(1+pow(x/B,A),P+Q));
}

scalar sasfit_sd_wgb2_f(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE CUMMULITATIVE DISTRIBUTION FUNCTION
     */
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	gsl_set_error_handler_off();
	if (x<0) return 0;
	// (x/b)^a ~ BetaPrime(p+k/a, q-k/a): F = I_{t/(1+t)}(p+k/a, q-k/a); the beta parameters were swapped in
	// 1 - I_{1/(1+t)}(...), and N F like the other size distributions (2026-11-24)
	return N*gsl_sf_beta_inc(P+K/A,Q-K/A,pow(x/B,A)/(1+pow(x/B,A)));
}


typedef struct { double a, b, c; } wgb2_ctx;
static double wgb2_w(double x, void *v) { wgb2_ctx *c = (wgb2_ctx *) v; return pow(x / c->b, c->a); }
static double wgb2_dw(double x, void *v) { wgb2_ctx *c = (wgb2_ctx *) v; return c->a * pow(x / c->b, c->a) / x; }
static double wgb2_t(double w, void *v) { wgb2_ctx *c = (wgb2_ctx *) v; return c->b * pow(w, 1.0 / c->a); }
/* E[X^k] = b^k B(p'+k/a, q'-k/a)/B(p', q') (BetaPrime) or b^k B(p'+k/a, q)/B(p', q) (Beta) */
static double wgb2_moment(int k, void *v)
{
	sasfit_sdst_tr *tr = (sasfit_sdst_tr *) v;
	wgb2_ctx *c = (wgb2_ctx *) tr->c;
	double qk = (tr->base == SASFIT_SDST_BETAPRIME) ? tr->b - k / c->a : tr->b;
	return pow(c->b, k) * exp(gsl_sf_lnbeta(tr->a + k / c->a, qk) - gsl_sf_lnbeta(tr->a, tr->b));
}

scalar sasfit_sd_wgb2_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h): quantile, quantile density,
     *   N p(x), N F(x), mode, mean, variance, median, Bowley skewness, Moors kurtosis.
     *   (x/b)^a ~ BetaPrime(p+k/a, q-k/a); E[X^m] exists for m < a q - k (before 2026-12-12 a template returning 0).
     */
    wgb2_ctx c;
    sasfit_sdst_tr tr;
    sasfit_sdst_dist d;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	c.a = A;
	c.b = B;
	tr.base = SASFIT_SDST_BETAPRIME;
	tr.a = P + K / A;
	tr.b = Q - K / A;
	tr.w = &wgb2_w;
	tr.dw = &wgb2_dw;
	tr.t = &wgb2_t;
	tr.c = &c;
	sasfit_sdst_dist_tr(&d, &tr, 0.0, GSL_POSINF, A * Q - K);
	d.moment = &wgb2_moment;   /* closed form */
	return sasfit_sdst_stat(&d, u, dist, N);
}

