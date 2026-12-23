/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>
#include <string.h>

// 2026-12-23: this function was an empty template returning 0 (with the parameter checks of another function). It is
// now the density of the matching _area_ function (A = 1, y0 = 0) scaled to the height A at its maximum, plus y0, as
// in the Python port (pysasfit.studio.ports.distributions).

// maximum of the density (A = 1, y0 = 0 in sub): scan of mean +- 10 standard deviations, then golden section
static scalar gh_neg(scalar x, sasfit_param *sub)
{
	return -sasfit_ff_generalized_hyperbolic__area_(x, sub);
}

static scalar gh_mode(sasfit_param *sub)
{
	scalar lam = sub->p[1], al = sub->p[2], be = sub->p[3], de = sub->p[4], mu = sub->p[5];
	scalar ga, z, k0, k1, k2, mean, var, sd, x, v, best = GSL_POSINF, lo, a, b, c, d, fc, fd;
	scalar g = (sqrt(5.0)-1.0)/2.0;
	int i, k = 0, n = 600;
	ga = sqrt(al*al - be*be);
	z = de*ga;
	k0 = gsl_sf_bessel_Knu(fabs(lam), z);
	k1 = gsl_sf_bessel_Knu(fabs(lam+1.0), z);
	k2 = gsl_sf_bessel_Knu(fabs(lam+2.0), z);
	mean = mu + de*be/ga*k1/k0;
	var = de/ga*k1/k0 + be*be*de*de/(ga*ga)*(k2/k0 - k1*k1/(k0*k0));
	sd = (var > 0 && gsl_finite(var)) ? sqrt(var) : de + 1.0/ga;
	if (!gsl_finite(mean)) mean = mu;
	lo = mean - 10.0*sd;
	for (i = 0; i <= n; i++) {
		x = lo + 20.0*sd*i/n;
		v = gh_neg(x, sub);
		if (v < best) { best = v; k = i; }
	}
	a = lo + 20.0*sd*GSL_MAX(k-1, 0)/n;
	b = lo + 20.0*sd*GSL_MIN(k+1, n)/n;
	c = b - g*(b-a); d = a + g*(b-a); fc = gh_neg(c, sub); fd = gh_neg(d, sub);
	for (i = 0; i < 200 && b-a > 1e-14*(fabs(a)+fabs(b)+sd); i++) {
		if (fc < fd) { b = d; d = c; fd = fc; c = b - g*(b-a); fc = gh_neg(c, sub); }
		else { a = c; c = d; fc = fd; d = a + g*(b-a); fd = gh_neg(d, sub); }
	}
	return 0.5*(a+b);
}

scalar sasfit_ff_generalized_hyperbolic__ampl_(scalar x, sasfit_param * param)
{
	sasfit_param sub;
	scalar mode, peak, f;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	SASFIT_CHECK_COND2(gsl_pow_2(param->p[2]) <= gsl_pow_2(param->p[3]), param, "alpha^2(%lg) <= beta^2(%lg)",
	                   gsl_pow_2(param->p[2]), gsl_pow_2(param->p[3]));
	SASFIT_CHECK_COND1((param->p[4] <= 0.0), param, "delta(%lg) <= 0", param->p[4]);
	SASFIT_CHECK_COND1((param->p[2] <= 0.0), param, "alpha(%lg) <= 0", param->p[2]);
	sasfit_init_param(&sub);
	memcpy(sub.p, param->p, sizeof(sub.p));
	sub.p[0] = 1.0;		// A
	sub.p[6] = 0.0;	// y0
	mode = gh_mode(&sub);
	peak = sasfit_ff_generalized_hyperbolic__area_(mode, &sub);
	f = sasfit_ff_generalized_hyperbolic__area_(x, &sub);
	if (sub.errStatus) {
		sasfit_param_set_err(param, "%s", sub.errStr);
		return 0.0;
	}
	SASFIT_CHECK_COND1(!(peak > 0) || !gsl_finite(peak), param, "maximum of the density not finite (%lg)", peak);
	return param->p[0]*f/peak + param->p[6];
}

scalar sasfit_ff_generalized_hyperbolic__ampl__f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_generalized_hyperbolic__ampl__v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}
