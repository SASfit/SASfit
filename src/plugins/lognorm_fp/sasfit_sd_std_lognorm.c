/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

// define shortcuts for local parameters/variables
#define N	param->p[0]
#define S	param->p[1]
#define P	param->p[2]
#define MU	param->p[3]

scalar sasfit_sd_std_lognorm(scalar x, sasfit_param * param)
{
	scalar c,LNf;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((MU <= 0.0), param, "mu(%lg) <= 0",MU); // modify condition to your needs

	// insert your code here

	if (x <= 0.0) return 0.0;

	c = 1.0/sqrt(M_PI*2.0)/S/pow(MU,1.0-P) / exp(0.5*pow(S*(1.0-P),2.0));
	LNf = N*c* pow(x,-P) * exp(-0.5*pow(log(x/MU)/S,2.0));

	return LNf;
}

scalar sasfit_sd_std_lognorm_f(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	if (x<=0) return 0;
	return N*0.5*gsl_sf_erfc(((1-P)*S*S-log(x/MU))/(sqrt(2)*S));
}


/* lognormal loc + scale exp(s W), W ~ N(0,1) (statistics of the _v function, 2026-12-12) */
typedef struct { double loc, scale, s; } stdln_ln;
static double stdln_ln_w(double x, void *v) { stdln_ln *c = (stdln_ln *) v; return log((x - c->loc) / c->scale) / c->s; }
static double stdln_ln_dw(double x, void *v) { stdln_ln *c = (stdln_ln *) v; return 1.0 / (c->s * (x - c->loc)); }
static double stdln_ln_t(double w, void *v) { stdln_ln *c = (stdln_ln *) v; return c->loc + c->scale * exp(c->s * w); }
static void stdln_ln_dist(sasfit_sdst_dist *d, sasfit_sdst_tr *tr, stdln_ln *c)
{
	tr->base = SASFIT_SDST_NORMAL;
	tr->w = &stdln_ln_w;
	tr->dw = &stdln_ln_dw;
	tr->t = &stdln_ln_t;
	tr->c = c;
	sasfit_sdst_dist_tr(d, tr, c->loc, GSL_POSINF, GSL_POSINF);
	d->has_mean = d->has_var = 1;
	d->mean = c->loc + c->scale * exp(0.5 * c->s * c->s);
	d->var = c->scale * c->scale * exp(c->s * c->s) * expm1(c->s * c->s);
	d->has_mode = 1;
	d->mode = c->loc + c->scale * exp(-c->s * c->s);
}

scalar sasfit_sd_std_lognorm_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h): quantile, quantile density,
     *   N p(x), N F(x), mode, mean, variance, median, Bowley skewness, Moors kurtosis.
     *   N c x^-p exp(-ln^2(x/mu)/(2 s^2)) is a lognormal with scale mu exp((1-p) s^2).
     *   Before 2026-12-12 this returned the quantile divided by N for every dist.
     */
    stdln_ln c;
    sasfit_sdst_tr tr;
    sasfit_sdst_dist d;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	c.loc = 0.0;
	c.s = fabs(S);
	c.scale = MU * exp((1 - P) * S * S);
	stdln_ln_dist(&d, &tr, &c);
	return sasfit_sdst_stat(&d, u, dist, N);
}

