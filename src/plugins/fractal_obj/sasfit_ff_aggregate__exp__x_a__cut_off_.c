/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// define shortcuts for local parameters/variables
#define XI		param->p[0]
#define D		param->p[1]
#define I0		param->p[2]
#define ALPHA	param->p[3]

#define Q		param->p[MAXPAR-1]

scalar MassFractExp_mpow_x_a_core(scalar x, sasfit_param *param)
{
		SASFIT_ASSERT_PTR(param);

        return D * pow(x,D-3.0) * exp(-pow(x/XI,ALPHA)) * x*x * sin(Q*x)/(Q*x);
}

static scalar agg_exp_f(scalar x, const scalar *c)
{
	return c[0]*exp(-pow(x/c[1], c[2]));	// c = {D, xi, alpha}
}

// 2026-12-23: the integral by panels (sasfit_fractal_oscillatory) at all q. C extrapolated the power law (q xi)^-D
// from q xi = 100 before (cut-off corrections ~(q xi)^-alpha were lost) and wrote q into p[MAXPAR-1] of the caller.
scalar sasfit_ff_aggregate__exp__x_a__cut_off_(scalar q, sasfit_param * param)
{
	scalar res, norm, xmax, hmax, c[3];

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((XI <= 0.0), param, "xi(%lg) <= 0",XI);
	SASFIT_CHECK_COND1((D >= 3.0), param, "D(%lg) >= 3",D);
	SASFIT_CHECK_COND1((D <= 1.0), param, "D(%lg) <= 1",D);
	SASFIT_CHECK_COND1((ALPHA <= 0.0), param, "alpha(%lg) <= 0",ALPHA);

	c[0] = D; c[1] = XI; c[2] = ALPHA;
	xmax = XI*pow(40.0, 1.0/ALPHA);	// exp(-(x/xi)^alpha) < exp(-40) beyond
	hmax = 2.0*XI/GSL_MAX(1.0, ALPHA*pow(40.0, (ALPHA-1.0)/ALPHA));
	res = sasfit_fractal_oscillatory(q, agg_exp_f, c, xmax, D-1.0, hmax, ALPHA != round(ALPHA));
	norm = pow(XI,D)*exp(gsl_sf_lngamma(D/ALPHA)+log(D/ALPHA));
	return I0*res/norm;
}

scalar sasfit_ff_aggregate__exp__x_a__cut_off__f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_aggregate__exp__x_a__cut_off__v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

