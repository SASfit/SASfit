/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include <string.h>
#include "include/private.h"
#include <sasfit_error_sq.h>

// define shortcuts for local parameters/variables
#define R0	param->p[0]
#define XI	param->p[1]
#define D	param->p[2]
#define ALPHA	param->p[3]
#define Q		param->p[MAXPAR-1]

scalar sq_MassFractExp_mpow_x_a_core(scalar x, sasfit_param * param)
{
	scalar h;

	SASFIT_ASSERT_PTR(param);

	h = exp(-pow(x/XI,ALPHA));

	return D/pow(R0,D)*pow(x,D-1.)* h * gsl_sf_bessel_j0(Q*x);
	return D/pow(R0,D)*pow(x,D-3.)* h * x*x*sin(Q*x)/(Q*x);
}

static scalar mf_exp_f(scalar x, const scalar *c)
{
	return c[0]*exp(-pow(x/c[1], c[2]));	// c = {D/r0^D, xi, alpha}
}

// 2026-12-13: errors of the integration are passed on, q not written into the caller's parameters.
// 2026-12-23: the integral by panels (sasfit_fractal_oscillatory) at all q; C extrapolated the power law (q xi)^-D
// from q xi = 100 before (cut-off corrections ~(q xi)^-alpha were lost).
static scalar mass_fractal_exp_x_a(scalar q, sasfit_param * param)
{
	scalar c[3], xmax, hmax;

	c[0] = D/pow(R0,D); c[1] = XI; c[2] = ALPHA;
	if (q == 0) return 1.0 + c[0]*pow(XI,D)*gsl_sf_gamma(D/ALPHA)/ALPHA;
	xmax = XI*pow(40.0, 1.0/ALPHA);	// exp(-(x/xi)^alpha) < exp(-40) beyond
	hmax = 2.0*XI/GSL_MAX(1.0, ALPHA*pow(40.0, (ALPHA-1.0)/ALPHA));
	return 1.0 + sasfit_fractal_oscillatory(q, mf_exp_f, c, xmax, D-1.0, hmax, ALPHA != round(ALPHA));
}

scalar sasfit_sq_MassFractExp_mpow_x_a(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param);
	return mass_fractal_exp_x_a(q, param);
}

scalar sasfit_sq_mass_fractal__exp__x_a__cut_off_(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((R0 <= 0.0), param, "r0(%lg) <= 0",R0);
	SASFIT_CHECK_COND1((XI <= 0.0), param, "xi(%lg) <= 0",XI);
	SASFIT_CHECK_COND1((D <= 1.0), param, "D(%lg) <= 1",D);
	SASFIT_CHECK_COND1((D > 3.0), param, "D(%lg) > 3",D);
	SASFIT_CHECK_COND1((ALPHA <= 0.0), param, "alpha(%lg) <= 0",ALPHA); // 2026-12-13: alpha = 0 diverges (was < 0)

	return mass_fractal_exp_x_a(q, param);
}

scalar sasfit_sq_mass_fractal__exp__x_a__cut_off__f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_sq_mass_fractal__exp__x_a__cut_off__v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

